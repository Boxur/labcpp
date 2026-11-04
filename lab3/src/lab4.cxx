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

#include <cassert>
#include <cstdint>
#include <iostream>

#include "ProcessManager.hxx"

int main() {

  std::cout << "\n\n----------------------------------------\n\n";

  ProcessManager::print_report();

  std::cout << "\n\n----------------------------------------\n\n";

  ProcessManager::initialize(3); // 3 <- początkowa pojemność

  std::cout << "After init:\n\n";
  std::cout << "Process count: " << ProcessManager::process_count()
            << "\nTotal memory usage: " << ProcessManager::total_memory_usage()
            << "\n\n";

  ProcessManager::print_report();

  std::cout << "\n\n----------------------------------------\n\n";
  // ---------------------------------------------------

  // (PID procesu, całkowity rozmiar)
  bool status = true;
  status &= ProcessManager::register_process(10, 4096);
  status &= ProcessManager::register_process(20, 12288);
  status &= ProcessManager::register_process(30, 8192);

  std::cout << "After process registration:\n\n";
  std::cout << "Status: " << status << "\n";
  std::cout << "Process count: " << ProcessManager::process_count()
            << "\nTotal memory usage: " << ProcessManager::total_memory_usage()
            << "\n\n";

  ProcessManager::print_report();

  std::cout << "\n\n----------------------------------------\n\n";
  // ---------------------------------------------------

  auto *entry_10 = ProcessManager::get_entry(10); // <- PID
  auto *entry_20 = ProcessManager::get_entry(20); // <- PID
  auto *entry_30 = ProcessManager::get_entry(30); // <- PID

  std::cout << "Retrieving process handles:\n\n";
  std::cout << "Status: " << (entry_10 != nullptr) << ", "
            << (entry_20 != nullptr) << ", " << (entry_30 != nullptr) << "\n\n";

  assert(entry_10 && entry_20 && entry_30);

  std::cout << "Entry 10: " << entry_10->pid << ", "
            << entry_10->mapped_byte_count << "\n";
  std::cout << "Entry 20: " << entry_20->pid << ", "
            << entry_20->mapped_byte_count << "\n";
  std::cout << "Entry 30: " << entry_30->pid << ", "
            << entry_30->mapped_byte_count << "\n";

  std::cout << "\n\n----------------------------------------\n\n";
  // ---------------------------------------------------

  status = ProcessManager::register_process(20, 0);

  std::cout << "Existing PID:\n\n";
  std::cout << "Status: " << status << "\n";
  std::cout << "Process count: " << ProcessManager::process_count()
            << "\nTotal memory usage: " << ProcessManager::total_memory_usage()
            << "\n\n";

  ProcessManager::print_report();

  std::cout << "\n\n----------------------------------------\n\n";
  // ---------------------------------------------------

  status = ProcessManager::register_process(40, 4096);

  std::cout << "Going over capacity:\n\n";
  std::cout << "Status: " << status << "\n";
  std::cout << "Process count: " << ProcessManager::process_count()
            << "\nTotal memory usage: " << ProcessManager::total_memory_usage()
            << "\n\n";

  ProcessManager::print_report();

  std::cout << "\n\n----------------------------------------\n\n";
  // ---------------------------------------------------

  auto *second_slot = ProcessManager::get_entry(20);
  assert(second_slot);

  const auto second_slot_address =
      reinterpret_cast<std::uintptr_t>(second_slot);

  std::cout << "Removing entry:\n\n";
  std::cout << "Entry exists: " << (second_slot != nullptr) << "\n";

  ProcessManager::unregister_process(20);
  auto *removed_entry = ProcessManager::get_entry(20);
  assert(!removed_entry);

  std::cout << "Entry removed: " << (removed_entry == nullptr) << "\n\n";

  std::cout << "Process count: " << ProcessManager::process_count()
            << "\nTotal memory usage: " << ProcessManager::total_memory_usage()
            << "\n";

  std::cout << "\n\n----------------------------------------\n\n";
  // ---------------------------------------------------

  std::cout << "Adding entry after removal:\n\n";

  status = ProcessManager::register_process(50, 4096);
  std::cout << "Status: " << status << "\n\n";

  auto *new_entry = ProcessManager::get_entry(50);
  assert(new_entry);

  const auto new_entry_address = reinterpret_cast<std::uintptr_t>(new_entry);

  std::cout << "Entry added: " << (new_entry != nullptr) << "\n\n";

  std::cout << "Same slot? " << second_slot_address << ", " << new_entry_address
            << ", " << (second_slot_address == new_entry_address) << "\n";

  std::cout << "New entry: " << new_entry->pid << ", "
            << new_entry->mapped_byte_count << "\n";

  std::cout << "Process count: " << ProcessManager::process_count()
            << "\nTotal memory usage: " << ProcessManager::total_memory_usage()
            << "\n\n";

  ProcessManager::print_report();

  std::cout << "\n\n----------------------------------------\n\n";
  // ---------------------------------------------------

  std::cout << "Shutdown\n\n";
  // :)
  ProcessManager::shutdown();
  ProcessManager::shutdown();
  ProcessManager::shutdown();

  std::cout << "Process count: " << ProcessManager::process_count()
            << "\nTotal memory usage: " << ProcessManager::total_memory_usage()
            << "\n\n";

  ProcessManager::print_report();

  std::cout << "\n\n----------------------------------------\n\n";
  return 0;
}

/**
---------------------------------------------------------------------------------

Uwaga: piszemy już w C++, ale jeszcze bez klas.
Zadanie musi być rozwiązane przy użyciu luźnych funkcji, static i extern.
Zwracam też uwagę, że istotnym jest czy słowa te pojawią się w nagłówku czy
pliku implementacyjnym.

Przypisy są dydaktyczne, na później. :)
---------------------------------------------------------------------------------

Napiszemy prosty manager śledzący alokacje z różnych procesów (różnych PID).
Dla uproszczenia, ograniczymy się do całkowitego zużycia pamięci [0].

Jako, że piszemy proceduralnie a nie mam pojęcia kiedy pojawi się to na
wykładzie, umieśćmy naszą implementację w dedykowanej przestrzeni nazw.
Tzn. całą zawartość nagłówka (bez dyrektyw include) musimy otoczyć

#include ....
#include ....

namespace ProcessManager {

    // implementacja
}

A do wszystkiego co jest wewnątrz (np. z poziomu pliku z implementacją lub jak
wyżej, w mainie), odnosimy się przez ProcessManager::CośWŚrodku. [1]


Nie wiem też co się pojawiło na wykładzie o new, więc nie wymagam obsługi błędów
alokacji, ale jeśli ktoś chce to można. Żeby new zachowywało się w tym względzie
jak malloc (tzn. zwracało nullptr w razie błędu), można napisać:

    ... = new (std::nothrow) ...

po załączeniu nagłówka <new>.
Alternatywą jest przechwycenie wyjątku.


std::size_t jest w <cstddef>.

-------------------------------------

Specyfikacja jest następująca:

1) Wpisy są przechowywane w jednowymiarowym buforze, który zaczyna z pojemnością
przekazaną przy inicjalizacji i rozrasta się w miarę potrzeb.

2) Detale implementacji powinny być ukryte, tzn. jednostka translacyjna funkcji
main nie powinna mieć dostępu, na przykład, do tablicy wpisów rejestru. [2]

3) Każde PID może pojawić się w rejestrze tylko raz. Sprawdzenie nie musi być
optymalne, może to być zwykły liniowy search. [3]

4) Bufor może mieć dziury po usunięciu wpisów (tzn. dany "slot" może być wolny
lub zajęty). Nowe wpisy są dodawane w pierwszym wolnym miejscu. Ponownie, nie
musi być optymalnie (to dla chętnych, niżej :)).

5) Manager powinien cache'ować jak najwięcej statystyk. Na przykład, nie ma
potrzeby, żeby każde wywołanie process_count() wykonywało pętlę ze zliczaniem.

6) Dokumentacja powinna uwzględniać warunki inwalidacji zwracanych wskaźników.


------------------------------

Przykładowy output. Oczywiście, nie musi być 1-1 - ważne żeby sens był
zachowany:

----------------------------------------

ProcessManager is not initialized.


----------------------------------------

After init:

Process count: 0
Total memory usage: 0

Process report:


----------------------------------------

After process registration:

Status: 1
Process count: 3
Total memory usage: 24576

Process report:
PID: 10, memory: 4096
PID: 20, memory: 12288
PID: 30, memory: 8192


----------------------------------------

Retrieving process handles:

Status: 1, 1, 1

Entry 10: 10, 4096
Entry 20: 20, 12288
Entry 30: 30, 8192


----------------------------------------

Existing PID:

Status: 0
Process count: 3
Total memory usage: 24576

Process report:
PID: 10, memory: 4096
PID: 20, memory: 12288
PID: 30, memory: 8192


----------------------------------------

Going over capacity:

Status: 1
Process count: 4
Total memory usage: 28672

Process report:
PID: 10, memory: 4096
PID: 20, memory: 12288
PID: 30, memory: 8192
PID: 40, memory: 4096


----------------------------------------

Removing entry:

Entry exists: 1
Entry removed: 1

Process count: 3
Total memory usage: 16384


----------------------------------------

Adding entry after removal:

Status: 1

Entry added: 1

Same slot? 107521034261656, 107521034261656, 1
New entry: 50, 4096
Process count: 4
Total memory usage: 20480

Process report:
PID: 10, memory: 4096
PID: 50, memory: 4096
PID: 30, memory: 8192
PID: 40, memory: 4096


----------------------------------------

Shutdown

Process count: 0
Total memory usage: 0

ProcessManager is not initialized.


----------------------------------------



- - - - - - - - - - - - - - -

Dla chętnych:

Jak ktoś się będzie bardzo nudził (i wysłał wcześniej w pełni działające
rozwiązanie! :)), proszę spróbować zoptymalizować znajdowanie wolnego miejsca
dla kolejnego wpisu na jeden z dwóch sposobów:

a) używając listy do ich śledzenia,
b) używając maski bitowej, tzn. uint64_t[N] z odpowiednio dużym N, gdzie wartość
pojedynczego bitu określa czy miejsce jest zajęte.

W obydwu przypadkach mamy efektywnie tzw. pool allocator. Przy czym w wersji (a)
operowalibyśmy raczej na surowej pamięci (w C++ std::byte) i używali tzw.
intrusive free-list, czyli umieszczali nody z adresem bezpośrednio w miejscu
elementów (przez placement new), a nie jako osobną strukturę.

W wersji (b) mogą się przydać wbudowane instrukcje zliczające aktywne bity, tzn.
https://gcc.gnu.org/onlinedocs/gcc/Bit-Operation-Builtins.html

    __builtin_ctzll(~x) // uwaga - UB jeśli x == 1

ustawianie n-tego bitu na 1:

    x |= (1u << n)

i zerowanie:

    x &= ~(1u << n)

albo przestawienie

    x ^= (1u << n)

Można też, dla uproszczenia, założyć, że maksymalny rozmiar rejestru to 64
wpisy. Wtedy wystarczy nam tylko jeden, 64-bitowy integer.

-------------------------------------------------------------------------------------

[0] Tak naprawdę wszystko poza całkowitą ilością zarezerwowanej wirtualnej
pamięci byłoby mocno nietrywialne. Adres alokacji w wirtualnej przestrzeni ma
sens tylko w obrębie pojedynczego procesu, a rzeczywista pamięć jest mapowana
dynamicznie dopiero gdy program "dotknie" strony i same fizyczne adresy stron
będą rozrzucone po całym RAM, więc musielibyśmy śledzić każdą osobno.

[1] Ten mechanizm to próba naprawienia problemu z przekrywaniem nazw i
przedrostkami w C. Cywilizowane języki rozwiazują to przez moduły.
A mniej złośliwie, współczesne (Odin, Rust, itd.), bo jak C++ wprowadzał
przestrzenie nazw, to lepsze rozwiązanie wcale nie było oczywiste. :)

[2] Takie ukrywanie implementacji jest problematyczne, jeśli chce się pisać
testy. Ja zazwyczaj używam trochę innego idiomu (od C++17, inline variable):

namespace JakisManager {

// "prywatna" implementacja
namespace internal { // niektórzy używają detail zamiast internal

    inline typ zmienna;
}

// "publiczny" interfejs
void f() {
    std::cout << internal::zmienna << "\n";
}
}

w nagłówku. Przy czym, to oczywiście nie to samo, bo przy statycznej zmiennej w
.cpp mamy ją rzeczywiście niedostępną z innej JT i ze statycznym czasem życia, a
tu mamy efektywnie zmienną globalną, dzieloną przez wszystkie JT (inline), które
załączą nagłówek. W praktyce główną wadą jest to, że taka globalna zmienna może
triggerować rekompilacje dodatkowych plików, jeżeli używamy make/cmake/itd. Ale
w zamian mamy bezpośredni dostęp do środka, jeżeli potrzebujemy tego do testów.
Zwracam uwagę, że w C++ wcale nie trzeba pisać obiektowo. (:

Za to inline variable praktycznie eliminuje potrzebę używania extern, poza
szczególnymi przypadkami jak interakcja z C, albo jeśli z jakiegoś powodu chcemy
mieć definicję w jednej konkretnej JT (a więc w .cpp). Efekt jest identyczny,
tzn. wszystkie wystąpienia takiej zmiennej odnoszą się do tego samego adresu i
nie łamiemy ODR definiując zmienną w nagłówku.

Zwracam też za wczasu uwagę, ze inline w C i C++ to dwie zupełnie różne rzeczy.
Dla funkcji służy głównie do nie łamania ODR, tzn. każda luźna funkcja z
definicją w nagłówku powinna być oznaczona jako inline (metody są by default).
Ma za to niewielki wpływ na to, czy funkcja będzie inlineowana przez kompilator,
czy nie. Jeżeli chcemy mieć ~pewność, trzeba użyć wbudowanych tagów, np.

    inline __attribute__((always_inline))

i flagi -O3.

Swoja drogą, jeśli chodzi o ukrywanie implementacji w plikach .cpp, C++ od 11 ma
też bardziej idiomatyczne rozwiązanie niż pisanie przy każdej zmiennej static.
Tzw. anonimowe przestrzenie nazw, które są w pewnym sensie uogólnieniem, bo
można tam włożyć rzeczy, przy których normalnie nie można napisać static. Na
przykład:

namespace {

    using u32 = std::uint32_t;

    u32 i = 0;

    void f() {
        ++i;
    }

    struct A {};
}

Wszystko w środku ma internal linkage, tzn. każda JT dostaje własną kopię (jeśli
mówimy o nagłówku) i/lub jest widoczne tylko dla kodu w danej JT, więc linker
nie połączy nam deklaracji w jednym pliku z losową, "prywatną" definicją w innym
(jeżeli mówimy o użyciu takiej przestrzeni w pliku .cpp).

Tylko z testowaniem jest wtedy problem, chyba że robimy to przez jakieś proxy
(np. efekt wywołania funkcji z interfejsu), a nie bezpośredni dostęp.

[3] W praktyce, przy potencjalnie dużej ilości wpisów użylibyśmy raczej czegoś z
hashowaniem, np. std::unordered_set. Z drugiej strony (ponieważ PID są prostymi
integerami), jeżeli kompilator poprawnie autowektoryzuje operacje i wygeneruje
instrukcje SIMD zamiast skalarnych sprawdzeń, to takie proste, liniowe
sprawdzenie będzie szybsze niż hashowanie do całkiem sporego N.

Problemem są głównie dziury w tablicy i inne pola struktury wpisu, które trzeba
by maskować (i pewnie zablokują optymalizacje), więc trzeba by trzymać PID w
osobnej tablicy.
*/
