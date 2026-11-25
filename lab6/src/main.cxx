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

#include "TicketSystem.hxx"

int main() {

  // Standard = 100% ceny bazowej, reduced = 50%, VIP = 200%.
  TicketSystem::Ticket t1("Festival", "Harry Mason", 200.0,    // cena bazowa
                          TicketSystem::TicketType::STANDARD); // enum

  TicketSystem::Ticket t2("Theatre", "James Sunderland", 100.0,
                          TicketSystem::TicketType::REDUCED);

  TicketSystem::Ticket t3("Gala", "Heather Mason", 500.0,
                          TicketSystem::TicketType::VIP);

  /*----------------------------------------------------------------- */

  std::cout << "\nPrzed obniżkami:\n";

  t1.print();
  t2.print();
  t3.print();

  /*----------------------------------------------------------------- */

  t1.applyDiscount(TicketSystem::discount_type::percentage_t, 10.0);
  t2.applyDiscount(TicketSystem::discount_type::fixed_t, 20.0);
  t3.applyDiscount(TicketSystem::discount_type::percentage_t, 15.0);

  std::cout << "\nPo obniżkach:\n";

  t1.print();
  t2.print();
  t3.print();

  /*----------------------------------------------------------------- */

  t1.use();
  t2.cancel();

  t1.cancel(); // Nie powinno się udać (był wykorzystany)
  t2.use();    // Nie powinno się udać (był anulowany)

  t3.use();
  t3.use(); // Nie powinno się udać (ponowne użycie)

  // Final state
  std::cout << "\nKońcowy stan\n";

  t1.print();
  t2.print();
  t3.print();

  return 0;
}

/*

Przykładowy output:

Przed obniżkami:
-----------------------------
Event:  Festival
Owner:  Harry Mason
Type:   Standard
Price:  200
Status: Active
-----------------------------
-----------------------------
Event:  Theatre
Owner:  James Sunderland
Type:   Reduced
Price:  50
Status: Active
-----------------------------
-----------------------------
Event:  Gala
Owner:  Heather Mason
Type:   VIP
Price:  1000
Status: Active
-----------------------------

Po obniżkach:
-----------------------------
Event:  Festival
Owner:  Harry Mason
Type:   Standard
Price:  180
Status: Active
-----------------------------
-----------------------------
Event:  Theatre
Owner:  James Sunderland
Type:   Reduced
Price:  30
Status: Active
-----------------------------
-----------------------------
Event:  Gala
Owner:  Heather Mason
Type:   VIP
Price:  850
Status: Active
-----------------------------

Końcowy stan
-----------------------------
Event:  Festival
Owner:  Harry Mason
Type:   Standard
Price:  180
Status: Used
-----------------------------
-----------------------------
Event:  Theatre
Owner:  James Sunderland
Type:   Reduced
Price:  30
Status: Cancelled
-----------------------------
-----------------------------
Event:  Gala
Owner:  Heather Mason
Type:   VIP
Price:  850
Status: Used
-----------------------------


---------------------------------------------------------------
Wykorzystajmy wstęp do klas do nauczenia się przydatnego tricku, pozwalającego
na rozróżnianie metod (i funkcji) o identycznych nazwach i parametrach. Przydaje
się w szczególności przy konstruktorach [0], bo nie mamy wtedy możliwości zmiany
nazwy (i musielibyśmy się bawić w dość nieeleganckie statyczne fabryki), ale też
do tworzenia interfejsów bez przyrostków w nazwach metod.

Jedną opcją byłby oczywiście enum (i czasem może być lepszym wyborem), ale wtedy
mamy dodatkową złożoność, bo musimy sprawdzać jego wartość wewnątrz, zadbać o
to, żeby wszystkie możliwości były pokryte, a sam użytkownik musi się wczytywać
w dokumentację, żeby je znać.

Nota bene, w C++ - jeżeli mówimy o klasycznych wyliczeniach a nie zabawach w
maski bitowe - używamy raczej enum class, które tworzy przestrzeń nazw, tzn.

enum class A {
    B, C, D;
}
A::B, A::C, A::D

Z kolei, jeśli potrzebujemy konwersji na literał, to warto zapamiętać formułkę:

constexpr std::string_view to_string(A a) {
    switch (a) {
        case A::B: return "B";
        case A::C: return "C";
        case A::D: return "D";
        default: return "Unknown";
    }
}

std::string_view to wrapper na const char*, który nie przejmuje własności nad
buforem (a więc, jak sama nazwa wskazuje, jest widokiem :)).



Wracająć - jest też, mniej oczywista, alternatywa - tzw. tagi, czyli puste
struktury (które i tak zajmują 1 bajt, bo muszą być adresowalne).
Na przykład:

    struct TenArgumentToNazwaPliku{};
    struct TenArgumentToAdresURL{};

Możemy wtedy zapisać:

    Klasa (TenArgumentToNazwaPliku, std::string const& s);
    Klasa (TenArgumentToAdresURL, std::string const& s);

W takiej wersji, użycie jest jeszcze trochę nieporęczne, tzn.:

    Klasa k (TenArgumentToNazwaPliku{}, "blabla.txt");

ale możemy je poprawić (ta wersja od C++17):

    inline constexpr TenArgumentToNazwaPliku to_nazwa_pliku_t{};
    inline constexpr TenArgumentToAdresURL to_adres_url_t{};

wtedy:

    Klasa k (to_nazwa_pliku_t, "blabla.txt");
    Klasa k (to_adres_url_t, "www.blablabla.com");

Drugą nowością jaką wprowadzimy, na wypadek gdyby pojawiał nam się w zadaniach
tekst, jest std::string (<string>). Kilka informacji dla świadomości będzie w
przypisach [1 :)], ale dla nas istotne jest tylko, że to klasa przechowująca
tablicę charów, która domyślnie konstruuje się jako pusta (""), a całe
zarządzanie pamięcią jest automatyczne.

Na razie przyjmiemy też, że klasy zawsze będą przyjmować string jako stałą
referencję, czyli "std::string const&" (wyjaśnienie, na później, niżej).

Przyjmiemy też, że sam bilet jest klasą, a nie zwykłą strukturą procesowaną
przez system biletowy, jak wyglądałoby bardziej profesjonalne rozwiązanie. :)

--------------------------------------------------------------------------------
[0] Szczególnie przy szablonach - np. gdybyśmy chcieli napisać kontener, gdzie
elementy mogą być inicjalizowane przez przekazanie argumentów do ich
konstruktorów albo przez podanie wartości elementów. Na zasadzie:

    K k(3, 5) -> {5, 5, 5}
    K k(1, 2, 3) -> {1, 2, 3}

Obie sygnatury byłyby identyczne, tzn.

    template <typename... Args>
    K(Args&&... args)

[1] C++owy string to nic innego jak {size + capacity + char*} opakowane w klasę
RAII (od Resource Aquisition Is Initialization), co oznacza po prostu alokację
bufora przy tworzeniu (w konstruktorze) i jego zwolnienie przy destrukcji (w
destruktorze), gdy program wyjdzie z zakresu, w którym istnieje instancja.
Innymi słowy, to w zasadzie to samo, co w C, ale cała dynamiczna alokacja,
powiększanie bufora w razie potrzeby, itd. jest automatyczne.

Lore, które wypada znać:

1) String jest specjalizacją szablonu basic_string dla char. Gdybyśmy
potrzebowali czegoś ponad ASCII (np. unicode), trzeba użyć std::wstring.
W-string od wchar, od wide char.

2) Praktycznie wszystkie kompilatory używają tzw. SSO (Small String
Optimization), implementując string nie jako (w przybliżeniu):

struct string {
    std::size_t size, capacity;
    char* data;
}

ale jako unię powyższego i

struct string {
    std::size_t size;
    char data[25];
}

a więc dla małych stringów (25 wyżej jest bardzo umowne, zależy od kompilatora),
kompilatory unikają dynamicznej alokacji przez umieszczenie bufora na stosie.
Dopiero gdy przekroczony zostanie ten graniczny rozmiar, przenosi się na stertę.

3) Wybiegam trochę przed wykład, ale chciałbym wyjaśnić przekazywanie jako
argument, żebyśmy się uczyli porządnie od samego początku. :)

Pierwszy ważny motyw do zapamiętania - zasadniczo typy proste (int, char, enumy,
etc.) przekazujemy przez wartość, ale struktury/klasy przez referencje (pomijam
tu oczywiście case, gdy musimy zmodyfikować wartość z wewnątrz). A więc:

    void f (int a, float b)

ale:

    void f (Klasa& a, Struktura const& b)

Wynika to z tego, że przekazanie przez wartość wiąże się z wykonaniem kopii.

W przypadku typów prostych nie jest to problemem, bo wszystkie mieszczą się w
całości w rejestrze procesora, do którego i tak muszą być wczytane, żeby można
było ich użyć. W takim wypadku "kopia" jest naturalną konsekwencją wczytania do
rejestru, który jest udostępniany jako input z poziomu funkcji. Co więcej,
gdybyśmy użyli wskaźnika/referencji, tylko dołożylibyśmy procesorowi pracy z
wczytaniem adresu zamiast wartości i późniejszą dereferencją.

Obiekty, które nie mieszczą się w pojedynczym rejestrze, przekazujemy przez
wskaźnik/referencję, bo koszt kopiowania całości zaczyna przeważać nad
manipulacją wskaźnikiem. W C++ domyślnym sposobem jest zazwyczaj referencja,
która na poziomie kompilatora i tak jest zaimplementowana jako przekazanie
wskaźnika. Jednocześnie ma wygodniejszą semantykę (bez * i ->) oraz daje nam
pewność, że obiekt zawsze istnieje (dla referencji nie ma odpowiednika nullptr,
od utworzenia zawsze wskazuje na ten sam obiekt).

W takim wypadku, ponieważ funkcja może modyfikowac argument, ważne jest też
stosowanie const. Przy czym (czytamy od prawej do lewej):

a) A& a - referencja do instancji A, którą można zmodyfikować (np. a.pole = 5).
Referencja z definicji jest stała, tzn. zawsze wskazuje na instancję a.

Ale uwaga:

void f (A& a) {

    A a2;
    a = a2;
}

jest poprawnym kodem, tylko nie sprawia, że a zaczyna wskazywać na a2, ale
wykonuje kopię a2 i zapisuje ją w a (ściślej, używa operatora przypisania
kopiującego/przenoszącego).

b) A const& a - referencja do stałej instancji A, tzn. nie można zmienić samej
instancji. Ponownie, referencja z definicji jest stała.

c) A const & const a - niepoprawny zapis, który się nie skompiluje (prawy const
wynika już z definicji referencji).

Zwracam uwagę, że w tym względzie referencja różni się od wskaźnika, dla którego
oba zapisy są poprawne i oznaczają różne rzeczy:

A const* a - nie mogę zmodyfikować pamięci, ale mogę zmienić na jaką wskazuję.
A const * const a - nie mogę ani zmodyfikować pamięci, ani wskazać na inną.


4) Dla kompletności, skacząc gdzieś w drugą połowę semestru. :)
Nie zawsze chcemy przyjmować struktury/klasy przez referencję, bo referencja
blokuje przenoszenie. Chcemy to zrobić tylko, jeśli podglądamy/modyfikujemy
obiekt, który ma pozostać w poprawnym stanie poza funkcją. Na nasze obecne
potrzeby, przyjmiemy takie założenie, żeby wyrobić sobie nawyk przyjmowania
klas/struktur przez referencję.

Gdybyśmy chcieli poprawnie obsłużyć każdą możliwość, tzn. kopiować do klasy
stringi przekazane jako stałe obiekty, a przenosić te tymczasowe, musielibyśmy
użyć tzw. perfect forwarding:

    template <typename T>
    Klasa (T&& name) : m_name (std::forward<T>(name)) {}
 */
