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

#include <iostream>

#include "EventQueue.hxx"

int main() {

  EventSystem::EventQueue input_queue(init::with_capacity_t, 20);

  /*
   * 0 = ID
   * {400.0f, 300.0f} - pozycja myszki
   * {0.0f, 0.0f} - zmiana pozycji
   * 87 - klawisz W :)
   * 1000 - timestamp w arbitralnych jednostkach
   */
  input_queue.push(EventSystem::Event(
      EventSystem::Event::EventType::KeyPressed, 0,
      EventSystem::Event::InputData({400.0f, 300.0f}, {0.0f, 0.0f}, 87), 1000));

  input_queue.push(EventSystem::Event(
      EventSystem::Event::EventType::MouseMoved, 0,
      EventSystem::Event::InputData({415.0f, 290.0f}, {15.0f, -10.0f}, 0),
      1010));

  input_queue.push(EventSystem::Event(
      EventSystem::Event::EventType::MouseClicked, 0,
      EventSystem::Event::InputData({415.0f, 290.0f}, {0.0f, 0.0f}, 1), 1020));

  std::cout << "Events in queue (3): " << input_queue.total_size() << "\n";
  std::cout << "Events to process (0): " << input_queue.consumer_size() << "\n";

  std::cout << "\n\n-----------------------------------\n\n";

  input_queue.swap();

  std::cout << "Events in queue (3): " << input_queue.total_size() << "\n";
  std::cout << "Events to process (3): " << input_queue.consumer_size() << "\n";

  std::cout << "\n\n-----------------------------------\n\n";

  while (input_queue.consume_next()) {
    ;
  }

  std::cout << "\n\n-----------------------------------\n\n";

  std::cout << "Events in queue (0): " << input_queue.total_size() << "\n";
  std::cout << "Events to process (0): " << input_queue.consumer_size() << "\n";

  std::cout << "\n\n-----------------------------------\n\n";

  input_queue.push(EventSystem::Event(
      EventSystem::Event::EventType::KeyReleased, 1,
      EventSystem::Event::InputData({415.0f, 290.0f}, {0.0f, 0.0f}, 87), 2000));

  input_queue.push(EventSystem::Event(
      EventSystem::Event::EventType::MouseMoved, 1,
      EventSystem::Event::InputData({430.0f, 310.0f}, {15.0f, 20.0f}, 0),
      2010));

  input_queue.push(EventSystem::Event(
      EventSystem::Event::EventType::KeyPressed, 2,
      EventSystem::Event::InputData({100.0f, 200.0f}, {0.0f, 0.0f}, 32), 2020));

  std::cout << "Events in queue (3): " << input_queue.total_size() << "\n";
  std::cout << "Events to process (0): " << input_queue.consumer_size() << "\n";

  std::cout << "\n\n-----------------------------------\n\n";

  input_queue.swap();

  std::cout << "Events in queue (3): " << input_queue.total_size() << "\n";
  std::cout << "Events to process (3): " << input_queue.consumer_size() << "\n";

  std::cout << "\n\n-----------------------------------\n\n";

  while (input_queue.consume_next()) {
    ;
  }

  std::cout << "\n\n-----------------------------------\n\n";

  std::cout << "Events in queue (0): " << input_queue.total_size() << "\n";
  std::cout << "Events to process (0): " << input_queue.consumer_size() << "\n";

  return 0;
}

/*

Przykładowy output:

Events in queue (3): 3
Events to process (0): 0

-----------------------------------

Events in queue (3): 3
Events to process (3): 3

-----------------------------------

Processing event:
  Type: KeyPressed
  Device ID: 0
  Mouse position: (400, 300)
  Mouse delta: (0, 0)
  Key code: 87
  Timestamp: 1000

Processing event:
  Type: MouseMoved
  Device ID: 0
  Mouse position: (415, 290)
  Mouse delta: (15, -10)
  Key code: 0
  Timestamp: 1010

Processing event:
  Type: MouseClicked
  Device ID: 0
  Mouse position: (415, 290)
  Mouse delta: (0, 0)
  Key code: 1
  Timestamp: 1020

-----------------------------------

Events in queue (0): 0
Events to process (0): 0

-----------------------------------

Events in queue (3): 3
Events to process (0): 0

-----------------------------------

Events in queue (3): 3
Events to process (3): 3

-----------------------------------

Processing event:
  Type: KeyReleased
  Device ID: 1
  Mouse position: (415, 290)
  Mouse delta: (0, 0)
  Key code: 87
  Timestamp: 2000

Processing event:
  Type: MouseMoved
  Device ID: 1
  Mouse position: (430, 310)
  Mouse delta: (15, 20)
  Key code: 0
  Timestamp: 2010

Processing event:
  Type: KeyPressed
  Device ID: 2
  Mouse position: (100, 200)
  Mouse delta: (0, 0)
  Key code: 32
  Timestamp: 2020

-----------------------------------

Events in queue (0): 0
Events to process (0): 0

---------------------------------------------------------------
Nie będziemy pisać loggera, bo byłby trzeci ring buffer z rzędu. Wystarczy. :P

Zamiast tego, napiszemy prostą kolejkę która przydaje się przy wielowątkowości,
bo pozwala na jednoczesne procesowanie zdarzeń i przyjmowanie nowych bez
ciągłego blokowania się mutexami. Idea też jest bardzo prosta i w różnej formie
pojawia się bardzo często (np. double / triple buffering w grafice 3D, systemy
eventów, etc.), więc warto ją znać.

Całość będzie oparta o dwa wektory - jeden (tylko) przyjmuje nowe wpisy, a drugi
(tylko) udostępnia przechowywane wpisy do procesowania. Po czym, w momencie
zależnym od implementacji, zamieniają się miejscami (tzw. "double-buffered
queue"). Oczywiście, przy odpowiednim obłożeniu mutexami jednego i drugiego
końca, można pozwolić na dowolną ilość producentów/konsumentów.

W prawdziwej implementacji zabezpieczona musiałaby być też zamiana, ale my
trzymamy się naiwnej wersji opartej o metodę swap wektora [0]. Swap jest dla nas
optymalny, bo działa jak dwustronny move, tzn. wektory wymieniają się metadanymi
i wskaźnikami na dane, ale same dane nie są w żaden sposób kopiowane.

Przyjmijmy, bo czemu nie, że to eventy z obsługi myszki i klawiatury. A więc:

1) Wykluczające się rodzaje - KeyPressed, KeyReleased, MouseMoved, MouseClicked
2) Dodatkowy payload w postaci kodu klawisza (dla klawiatury) i pozycji myszki
oraz delty względem ostatniej pozycji (dla myszki)
3) ID jest logicznym ID, tzn. ID = 0 to główna myszka + główna klawiatura,
ID = 1, to dodatkowa myszka + dodatkowa klawiatura

Procesowanie to ofc tylko wypisanie.

--------------------- array & vector --------------------------

Wprowadzimy też dwa kolejne kontenery - std::array (<array>), które jest
odpowiednikiem bufora na stosie (tzn. int[5] <=> std::array<int, 5>) i
std::vector (<vector>), który opakowuje bufor z dynamicznym rozmiarem w klasę
RAII (new int[N] <=> std::vector<int> + reserve(N)/resize(N)).

Obydwie klasy są szablonami, tzn. samo std::array i std::vector nie jest jeszcze
pełnym typem i zawsze musi się pojawić ze specjalizacją. W przypadku array jest
to przechowywany typ i rozmiar, tzn. std::array<Typ, N>. W przypadku std::vector
mamy tylko typ, więc std::vector<Typ>. Podobnie jak z std::string, przyjmujemy
array i vector przez referencję lub stałą referencję (chyba, że potrzebujemy
przenoszenia, ale do tego wrócimy jak będzie na wykładzie [1]):

    void f (std::vector<int> const&)
    void f (std::vector<int>&)
    void f (std::array<int, 5> const&)
    void f (std::array<int, 5>&)

Obydwa mogą być indeksowane przez operator [indeks] albo metodę at(indeks):

    std::cout << vec[5] << ", " << vec.at(5);

at rzuca wyjątek, jeśli indeks jest poza zakresem (kosztem overheadu), a []
zachowuje się jak przy zwykłych tablicach, tzn. dowiemy się albo z dziwnych
bugów albo losowych segfaultów.

Obydwie klasy mają też skrót na pierwszy i ostatni element przez front() i
back(). Obydwie metody są UB jeśli size == 0. Przydaje się głównie dostęp do
ostatnio dodanego elementu, szczególnie jeśli był konstruowany w miejscu, np.

    kotki.emplace_back(CZARNY, 3);
    kotki.back().miau();

Obydwie mają metodę size(), która zwraca rozmiar (w ilości elementów), i
empty(), która zwraca "size() == 0". Wektor ma też capacity(), które zwraca
wielkość bufora (w ilości elementów).

W przypadku array wszystkie elementy są tworzone od razu, dokładnie tak jak dla
zwykłych tablic, tzn.:

    std::array<int, 5> arr; // default initialization, nieokreślone wartości
    std::array<int, 5> arr{}; // value initialization, same zera
    std::array<int, 5> arr{1, 2, 3, 4, 5}; // aggregate initialization

Jeżeli klasa ma explicite zdefiniowany konstruktor bezargumentowy, to default i
value initialization są tożsame i go wołają, więc rozróżnienie jest istotne
głównie dla typów prostych i struktur POD.

W przypadku wektora, zazwyczaj tworzymy go pustym i dopiero dodajemy elementy.
Są dwie drogi - jeżeli dodajemy obiekt, który już istnieje:

    A a(1,2,3);
    std::vector<A> vec_a;
    vec_a.push_back(a);

Jeżeli obiekt nie istnieje, tylko tworzymy go bezpośrednio w wektorze (czyli
wołamy jego konstruktor):

    std::vector<A> vec_a;
    vec_a.emplace_back(1,2,3);

Ta druga wersja pozwala (na 100%) uniknąć tworzenia tymczasowych obiektów.

W przypadku wektorów, bardzo istotnym jest unikanie niepotrzebnych realokacji
bufora przez zarezerwowanie odpowiedniej ilości miejsca za wczasu.
Służy do tego metoda reserve(), tzn. po wywołaniu:

    vec.reserve(100);

Mamy pewność, że wektor ma pojemność na przynajmniej 100 elementów.
W innym wypadku, musielibyśmy przejść przez wiele realokacji bufora. Na
przykład (zakładając że rośnie x2):

    1 -> 2 -> 4 -> 8 -> 16 -> 32 -> 64 -> 128

Właściwie domyślnym zachowaniem powinno być pisanie:

    std::vector<int> vec;
    vec.reserve(N);

etc. albo z dokładnym rozmiarem, albo rozsądnym górnym limitem.

vec.clear() niszczy wszystkie elementy i ustawia size na 0.

Pętle (pomijając użycie indeksów):

a) przez iteratory (dla wektora równoważne z pętlą po indeksach; iterator jest
wskaźnikiem na element, tj. T*):

    for (auto it = vec.begin(); it != vec.end(); ++it) {
        std::cout << *it << "\n";
    }

b) przez iteratory schowane za synctactic sugar:

    for (auto& v : vec) {
        std::cout << v << "\n";
    }

    for (auto const& v : vec) {
        std::cout << v << "\n";
    }


    Uwaga!

    for (auto v : vec) {
        std::cout << v << "\n";
    }

    robi lokalną kopię każdego elementu.
    Jeżeli w vec nie ma typu prostego, trzeba użyć referencji.




---------------------------------------------------------------

[0] Swap wektora nie jest operacją atomową, tzn. zamiana adresów buforów nie
jest widoczna z różnych wątków jako pojedyncza operacja. Gdybyśmy rzeczywiście
chcieli użyć takiej kolejki w wielowątkowym kodzie, musielibyśmy też samą
zamianę zabezpieczyć mutexami. Albo - jeszcze lepiej - napisać podmianę tablic
ręcznie, używając tzw. atomic pointer swap, tzn. std::atomic<Event*> i exchange.


[1] Albo w dowolnej wersji:

    template <typename T>
    void f (std::vector<T>&);

    template <typename T, std::size_t size>
    void f (std::array<T, size>&);

I z ograniczeniami (sprawdzanymi w czasie kompilacji):

#include <type_traits>

template <typename T, std::size_t size>
void f (std::array<T, size>&) {

    static_assert (size, "Size can't be zero.");
    static_assert (std::is_arithmetic_v<T>, "f is valid only for arithmetic
    types.");
    static_assert (std::is_same_v<T, float>, "f is valid only for float type");
}

Albo oba na raz (z dostępem do przechowywanego typu):

template <typename Container>
void f (Container&) {

    using T = typename Container::value_type;
}

Podobnie:

template <std::size_t capacity>
class RingBuffer {

    static_assert (is_positive_power_of_2(capacity), "...");

...

private:

    std::array<std::byte, capacity> m_buffer;
}

RingBuffer<7> buffer; // błąd kompilacji

Pod warunkiem, że is_positive_power_of_2 jest constexpr.

Lore pomniejsze:

1) Implementacje STL są generalnie bardzo kiepskie pod względem czytelności,
wydajności (szczególnie mapy) i nazewnictwa. Myślę, że w przyszłym semestrze
zrobimy projekt z alokatorem dynamicznych buforów + własnym kontenerem. :)

2) Da się wektorom zmienić alokator, ale musi używać interfejsu STL albo mieć
wrapper. Na tym etapie polecam raczej punkt 1.

3) shrink_to_fit jest praktycznie uniwersalnie no-opem; nie wiem nawet czy nie
jest po prostu ignorowane przez kompilator. Przynajmniej przy domyślnych
alokatorach. Nie ma sensu się nim przejmować.

4) Warto się oswoić z iteratorami. W przypadku wektora są właściwie równoważne
zwykłemu indeksowaniu, tzn. iteratory są wskaźnikami na element i mamy:

    arr[i] <=> *(arr + i) <=> *(arr.begin() + i)

Mówimy wtedy o tzw. random access iterator - czyli działa w dwie strony, można
dodawać i odejmować integery i dostać się do każdego elementu w O(1). Wektor i
array implementują też odwrócone iteratory, tzn. pozwalające przejść po nich od
końca.

W przypadku kontenerów, które nie są ciągłe (np. mapa oparta o drzewo) będziemy
mieć odpowiednio "niższą" klasę iteratora i czasem może być jedynym sposobem
poruszania się po całym kontenerze w jakiś uporządkowany sposób. W przyszłym
semestrze też sobie zaimplementujemy jakiś bardziej niestandardowy iterator.

5) O iteratory są też oparte dodawanie i usuwanie elementów ze środka wektora.
Nie będziemy całości omawiać, bo wszystko jest w dokumentacji. :P

6) resize() ma przeciążenie, które przyjmuje wartość i pozwala na użycie nawet
jeśli przechowywany typ nie ma konstruktora bezargumentowego.

7) std::vector<bool> jest całkowicie nieintuicyjną specjalizacją.
Nie przechowuje wektora elementów typu bool, tylko jest uogólnieniem maski
bitowej (takiej jaką pisaliśmy na enumie) i jest efektywnie tablicą integerów,
które zwracają wartości logiczne przez proxy, sprawdzając odpowiednie bity.

8) Czas dodawania elementów (warto sobie zapamiętać na rozmowy kwalifikacyjne)
jest tzw. amortyzowanym O(1). Tzn. dodawanie pojedynczego elementu może nie być
O(1), jeżeli musimy akurat przenieść się do nowego bufora, ale będzie O(1) po
uśrednieniu na N operacji, bo mamy koszt O(N) co N dodanych elementów.

9) Kontenery są klasami, które implementują kopiowanie i przenoszenie, więc
jeśli umieszczamy je wewnątrz naszej klasy/struktury, wystarczą nam te domyślnie
generowane przez kompilator.
 */
