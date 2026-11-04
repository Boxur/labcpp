/*
- nie korzystamy z internetu, notatek, kodu sąsiada, etc.
- można korzystać z intellisense i dokumentacji C++ (np. cppreference), ale nie
z automatycznej generacji (copilot, itd.)
- nie można w żaden sposób modyfikować maina (chyba, że jest to jasno oznaczone
moim komentarzem)

- CMake musi mieć flagi generujące warningi, tzn. minimum -Wall -Wextra
(opcjonalnie -Wpedantic)
- na upela wrzucamy archiwum z plikami źródłowymi oraz CMakeLists.txt, bez
katalogu build
    * poprawnym rozwiązaniem jest takie, gdzie mogę wejść do rozpakowanego
katalogu i zrobić:
        - mkdir build
        - cd build
        - cmake ..
        - make
    * w prostych programach proszę się trzymać podziału na include i src,
    * jeśli pojawi nam się większy projekt, podział na podkatalogi z użyciem
include_directory w CMake jest jak najbardziej ok

- tar -czvf nazwa.tar.gz zad/ :)
- przypominam o istnieniu valgrinda
*/

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "Arena.h"

void helper_print(Arena *arena) {

  printf("-------------\n");
  printf("offset: %td\ncapacity: %td\n",
         (uintptr_t)(arena->current - arena->start),
         (uintptr_t)(arena->end - arena->start));

  printf("\nAs byte: ");
  for (unsigned char *ptr = arena->start; ptr < arena->current; ++ptr) {
    printf("%X ", *ptr);
  }

  printf("\n\nAs char: ");
  for (unsigned char *ptr = arena->start; ptr < arena->current; ++ptr) {
    printf("%c ", *ptr);
  }

  printf("\n\nAs int32_t: ");
  for (int32_t *ptr = (int32_t *)arena->start; ptr < (int32_t *)arena->current;
       ++ptr) {
    printf("%d ", *ptr);
  }
  printf("\n-------------\n\n");
}

/* ------------------------------------------------------------------------ */

int main() {

  Arena arena;

  arena_init(&arena, 128);

  printf("\n\nOczekujemy: offset: 0, capacity: 4096 (na 99.9999%% :)).\n\n");
  helper_print(&arena);

  /* ------------------------------------------------------------------------ */

  char *hw = (char *)arena_alloc(&arena, 12 * sizeof(char), _Alignof(char));
  assert((uintptr_t)hw == (uintptr_t)arena.start);

  printf("\n\nOczekujemy: offset: 12 i wyzerowanej pamięci (wirtualne strony "
         "są automatycznie zerowane).\n\n");
  helper_print(&arena);

  /* ------------------------------------------------------------------------ */

  strcpy(hw, "Hello World");

  printf("\n\nOczekujemy pamięci wypełnionej hello worldem.\n\n");
  helper_print(&arena);

  /* ------------------------------------------------------------------------ */

  void *invalid_alignment = arena_alloc(&arena, 10, 5);
  assert(invalid_alignment == NULL);

  printf("\n\nOczekujemy braku zmian (niepoprawna alokacja).\n\n");
  helper_print(&arena);

  /* ------------------------------------------------------------------------ */

  void *arena_overflow = arena_alloc(&arena, 2 * 1024 * 1024, 1);
  assert(arena_overflow == NULL);

  printf("\n\nOczekujemy braku zmian (niepoprawna alokacja).\n\n");
  helper_print(&arena);

  /* ------------------------------------------------------------------------ */

  int32_t *data = (int32_t *)arena_alloc(&arena, 16 * sizeof(int32_t), 64);
  assert((uintptr_t)data == (uintptr_t)arena.start + 64);
  assert((uintptr_t)data % 64 == 0); // Alignment

  printf("\n\nOczekujemy: offset: 64 + 16 * 4 = 128 i zer.\n\n");
  helper_print(&arena);

  /* ------------------------------------------------------------------------ */

  for (size_t i = 0; i < 16; ++i) {
    data[i] = i;
  }

  printf("\n\nOczekujemy zer tam, gdzie wypada alignment, a później tablicy "
         "wypełnionej liczbami.\n\n");
  helper_print(&arena);

  /* ------------------------------------------------------------------------ */

  arena_reset(&arena);

  // Reset nie zeruje poprzedniej zawartości.
  assert(0 == strcmp((char *)arena.start, "Hello World"));

  printf("\n\nOczekujemy offsetu 0.\n\n");
  helper_print(&arena);

  /* ------------------------------------------------------------------------ */

  char *gw = (char *)arena_alloc(&arena, 15 * sizeof(char), _Alignof(char));
  assert((uintptr_t)gw == (uintptr_t)arena.start);

  strcpy(gw, "Jednak goodbye");

  printf("\n\nOczekujemy offsetu 15 i nowego tekstu.\n\n");
  helper_print(&arena);

  /* ------------------------------------------------------------------------ */

  arena_destroy(&arena);
  return 0;
}

/**

    Uwaga, potrzebne includy:

        #include <sys/mman.h> // mmap
        #include <unistd.h> // sysconf ( _SC_PAGE_SIZE )


   Wykorzystajmy ten krótki moment między męczeniem malloca i męczeniem new,
   żeby zobaczyć, że ani jedno ani drugie nie jest do niczego potrzebne [1,2].
   Poza bezpowrotnym traceniem wydajności, jak ktoś lubi. :)

   Zamiast tego, przy starcie programu zaalokujemy sobie odpowiednio duży
   blok pamięci i będziemy ją rozdzielać ręcznie. Zrobimy to w jednej z
   najprostszych i najbardziej przydatnych wersji, czyli tzw. arenę [3].

   Arena, przy alokacji, zachowuje się dokładnie tak jak stos, tzn. kolejne
   alokacje są dokładane "na górę" i przesuwają wskaźnik śledzący koniec zajętej
   przestrzeni (często mówi się bump pointer / bump allocator). A "zwolnienie"
   całej pamięci to po prostu przesunięcie go z powrotem na początek. Obydwie te
   operacje są całkowicie trywialne i nie wymagają poszukiwania wolnego miejsca
   albo bookkeepingu opartego o listę wolnych fragmentów (jak w mallocu).

   Musimy tylko ręcznie uwzględnić rozmiary i alignment adresów. Malloc to
   ukrywa, bo wszystkie alokacje są wyrównywane do stałej max_align_t, która
   pokrywa wymagania wszystkich prostych typów. My możemy dopuścić dowolny, co
   pozwala np. łatwiej pisać algorytmy używające SIMD.

   Samą arenę też moglibyśmy utworzyć korzystając z malloca, ale możemy to
   zrobić lepiej - możemy poprosić OS o przydzielenie od razu całej (lub kilku)
   wirtualnej strony, która zostanie zmapowana na fizyczną pamięć przy pierwszej
   interakcji. Jest tu mały haczyk, bo zmapowany blok musi być wielokrotnością
   rozmiaru strony (albo zostanie zaokrąglony przez mmap), więc jeśli chcemy
   znać rzeczywisty rozmiar i poprawnie blok zwolnić, musimy samemu zaokrąglić.
   Rozmiar strony nie jest stały i może się różnić między procesami, więc musimy
   go sprawdzić. Możemy to zrobić przez sysconf ( _SC_PAGE_SIZE ), które w razie
   problemów zwraca -1, a w innym wypadku wspomniany rozmiar.

   Rozmiar strony jest zawsze potęgą 2, więc możemy zaokrąglić dowolną liczbę
   całkowitą do jego wielokrotności, używając operacji na bitach [4]:

        alignment_minus_one = alignment - 1;
        return ( value + alignment_minus_one ) & ~alignment_minus_one;

   Z kolei robiąc mmap, musimy oznaczyć naszą pamięć jako niezwiązaną z żadnym
   fizycznym plikiem i prywatną dla procesu, tzn. MAP_PRIVATE | MAP_ANONYMOUS,
   oraz umożliwić zapis i odczyt, ustawiając PROT_READ | PROT_WRITE:

           void* pages = mmap ( NULL, rounded_capacity, PROT_READ | PROT_WRITE,
           MAP_PRIVATE | MAP_ANONYMOUS, -1, 0 ),

   gdzie NULL mówi, że OS ma przydzielić blok w dowolnym miejscu, -1 byłoby
   plikiem (file descriptorem), gdyby mapa nie była anonimowa, a 0 byłoby użyte
   jako offset, gdybyśmy podali coś innego niż NULL. mmap zwraca wartość
   MAP_FAILED w przypadku błędu, albo zwykły adres w pamięci (jak malloc).

   Cały ten obszar od "pages" do "pages + rounded_capacity" będzie naszą areną.
   Możemy go na koniec zwolnić przez:

            munmap ( arena.start, arena.end - arena.start )

   (albo zostawić to OS po zakończeniu programu, co jest szybsze, ale trzymajmy
   się zasady, że zwalniamy co wzieliśmy :); narzędzia około valgrindowe często
   nie lubią takiego zdawania się na OS i generują false positives)

   Tym samym trickiem z bitami możemy przesunąć adres do kolejnej wielokrotności
   alignmentu, musimy tylko potraktować go jak liczbę całkowitą i być pewnym, że
   sam alignment jest potęgą 2ki. To czy jest, możemy sprawdzić [5]:

            ( value != 0 && ( value & ( value - 1 ) ) == 0 )


    Zauważcie, że jeśli strona ma 4KiB i kolejne strony są ułożone obok siebie,
    zaczynająć od adresu 0 w wirtualnej przestrzeni programu, to adres początku
    każdej strony musi być podzielny przez 4096 (a więc też 2, 4, 8, 16, 32, 64,
    128, 256, 512, 1024 i 2048). Dlatego możemy dokładnie przewidzieć gdzie
    wylądują alokacje, znając ich rozmiar i alignment.


    ** Zadanie dla chętnych - proszę dopisać tzw. zatruwanie pamięci (memory
    poisoning), czyli wypełnienie jej łatwo widocznymi wzorami, np. 0xCD dla
    świeżej pamięci przydzielonej strony, 0x5A dla alignmentu i 0xCC dla
    alokacji. Będzie je fajnie widać przy wypisywaniu i w debuggerze. :)

    Najlepiej, żeby nie działo się to zawsze, a tylko jeśli jest to build
    debugowy (czyli nie jest zdefiniowane NDEBUG) i jest aktywna jakas dodatkowa
    flaga, np. POISON_MEMORY. Czyli:

        #if !defined( NDEBUG ) && defined( POISON_MEMORY )

    i kompilacja z -DPOISON_MEMORY (bo domyślnie buildy w GCC są już debugowe).

-----------------------------------------------------------------------------------

   [1] Sytuacja się trochę komplikuje, jeśli potrzebujemy odpowiednika realloc,
   ale też da się to zrobić (tylko nie areną, może kiedyś Wam pokażę :)).

   [2] New mimo wszystko jest, bo C++ ma bardziej rozbudowane śledzenie czasu
   życia. Sama implementacja areny w C++ jest bardzo podobna, ale trzeba użyć
   tzw. placement new, żeby go zacząć. Podaje się wtedy adres pod którym tworzy
   się obiekt, np. musielibyśmy zrobić:

   for (std::size_t i = 0; i < 64; ++i) {
     new (&data[i]) float;
   }

   gdzie kompilator nawet nie wyemituje tego kodu, ale formalnie zacznie żywot.

   Podobnie komplikuje się zwalnianie, jeśli chcemy dopuścić typy z
   nietrywialnymi destruktorami i np. śledzić je automatycznie.

   [3] Jest jeden szybszy/prostszy w użyciu alokator. Możemy do kawałka
   fizycznej pamięci (o rozmiarze N) zmapować dwa razy większą wirtualną
   przestrzeń adresów (tzn. 2*N bajtów wirtualnych stron, oczywiście wszystko
   odpowiednio zaokrąglone). Mamy wtedy zwykły ring buffer (czyli nadpisujemy
   stare alokacje i nie przejmujemy się zwalnianiem/resetem), a OS załatwia za
   nas zawijanie automatycznie, bo z punktu widzenia programu każda alokacja
   mniejsza lub równa niż N bajtów mieści się w 2*N przestrzeni adresów,
   niezależnie od tego gdzie ją zaczniemy.

   A z punktu widzenia OS, jeśli wejdziemy na N+1 "wirtualny" bajt, wracamy do
   początku bloku fizycznej pamięci RAM. Musimy tylko po każdej alokacji zrobić
   current = current % N, żeby zostać w zakresie 0-2N wirtualnej przestrzeni.
   Przy czym, dzięki temu, że N jest potęgą 2ki, możemy zrobić "current & (N -
   1)" (tylko current musi być offsetem, a nie adresem).

   Ten alokator często nazywa się scratch / scratch space / scratchpad. Jest
   bardzo popularny w programowaniu systemowym, gamedevie i okolicach. Tylko
   postawienie go jest trochę karkołomne, bo trzeba użyć mmapa trzy razy i
   wirtualnego pliku w RAM jako rączki. :)

   [4] To działa na zasadzie maskowania bitów. Jeśli alignment jest potęgą 2ki,
   np. 2^3 = 8, to (ograniczając się do jednego bajta):

       alignment_minus_one = alignment - 1;

        8   = 0000 1000
        7   = 0000 0111
        ~7  = 1111 1000

    a ponieważ maskujemy bity "z prawej", musimy całą zaokrąglaną wartość
    przenieść do zakresu większego od niej samej. To znaczy, jeśli wyobrazimy
    sobie wielokrotności 8ki - 0---8---16---24---32---40---, to jeśli weźmiemy
    za value 7, musimy je przenieść do zakresu 8---16. Z kolei 20 do 24---32,
    itd. Dlatego robimy "value + alignment_minus_one". I w całości:

       ( value + alignment_minus_one ) & ~alignment_minus_one;

    Na przykład, biorąc value = 7 i alignment = 8, mamy:

        7 + 7   = 0000 1110
        ~7      = 1111 1000
        14 & ~7 = 0000 1000 = 8

    a biorąc coś większego, np. value = 10:

        10 + 7  = 0001 0001
        ~7      = 1111 1000
        17 & ~7 = 0001 0000 = 16 = 2 * 8

    Z kolei, gdybyśmy nie przesunęli wartości i nie zaprzeczali, to robiąc:

        value & (N - 1)

    obliczamy resztę z dzielenia (modulo).
    Na przykład, 7 % 8 = 7 & 7 = 7, albo:

        17  = 0001 0001
        7   = 0000 0111

        17 % 8 = 0000 0001 = 1

    Tylko N musi być potęgą 2ki. Dlatego często bufory w różnych ring bufferach
    i liniowych hash mapach zaokrągla się do potęgi 2. :)

    [5] Sprawdzenie czy coś jest potęgą 2ki działa na tej samej zasadzie, tzn.
    korzysta z tego, że potęgi 2ki mają zawsze tylko jeden bit aktywny.

        ( value != 0 && ( value & ( value - 1 ) ) == 0 )

    Pierwsza część tylko wyklucza 0 jako potęgę 2ki (bo nie jest dla nas
    użyteczne), a istotnym jest:

        value & ( value - 1 ) == 0

    Dla potęgi 2ki mamy:

        8   = 0000 1000
        7   = 0000 0111

    czyli biorąc and zawsze dostaniemy 0.

    W każdym innym wypadku, jakieś dodatkowe bity pozostaną aktywne, np.

        6   = 0000 0110
        5   = 0000 0101
*/
