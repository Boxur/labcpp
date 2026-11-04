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
#include <iostream>

#include "Scheduler.h"

int main() {

#ifdef __cplusplus
  std::cout << "Jesteśmy w C++!\n\n";
#else
  printf("Jesteśmy w C!\n\n");
#endif

  printf("FIFO\n");

  // Strategia przydzielania czasu, minimalny kwant czasu przydzielony zadaniu w
  // jednym ticku symulacji, flagi
  Scheduler::SchedulerConfig config_fifo{
      Scheduler::SCHED_STRAT_FIFO, 2,
      Scheduler::SCHED_FLAG_VERBOSE | Scheduler::SCHED_FLAG_STOP_ON_COMPLETION};

  Scheduler::Scheduler scheduler_fifo = Scheduler::create(&config_fifo);

  // ID (zawsze będzie unikalne), priorytet, początkowy stan, czas procesora
  // potrzebny do pełnego wykonania
  Scheduler::SchedulerTask tasks[] = {
      {10, Scheduler::PRIORITY_HIGH, Scheduler::TASK_READY, 4},
      {11, Scheduler::PRIORITY_NORMAL, Scheduler::TASK_READY, 5},
      {12, Scheduler::PRIORITY_LOW, Scheduler::TASK_READY, 1}};

  Scheduler::SchedulerTask single_task = {13, Scheduler::PRIORITY_HIGH,
                                          Scheduler::TASK_READY, 400};

  if (Scheduler::SCHED_STATUS_OK != Scheduler::add(&scheduler_fifo, tasks, 3)) {

    assert(false && "Adding tasks failed.");
    return -1;
  }

  if (Scheduler::SCHED_STATUS_OK !=
      Scheduler::add(&scheduler_fifo, single_task)) {

    assert(false && "Adding task failed.");
    return -1;
  }

  // ilość kroków symulacji (łącznie 6 kroków, w którym każdy przydziela 2
  // cykle na zadanie)
  Scheduler::run(&scheduler_fifo, 6);
  Scheduler::run(&scheduler_fifo); // jeden dodatkowy krok

  printf("\n\n\nRR\n");

  Scheduler::SchedulerConfig config_rr{
      Scheduler::SCHED_STRAT_RR, 2,
      Scheduler::SCHED_FLAG_VERBOSE | Scheduler::SCHED_FLAG_STOP_ON_COMPLETION};

  Scheduler::Scheduler scheduler_rr = Scheduler::create(&config_rr);

  if (Scheduler::SCHED_STATUS_OK != Scheduler::add(&scheduler_rr, tasks, 3)) {

    assert(false && "Adding tasks failed.");
    return -1;
  }

  if (Scheduler::SCHED_STATUS_OK !=
      Scheduler::add(&scheduler_rr, single_task)) {

    assert(false && "Adding task failed.");
    return -1;
  }

  Scheduler::run(&scheduler_rr, 6);
  Scheduler::run(&scheduler_rr);

  return 0;
}

/*
 * Przykładowy output:
 *
 * FIFO

 --- Scheduler status ---
 Task 10: RUNNING, remaining ticks: 2
 Task 11: READY, remaining ticks: 5
 Task 12: READY, remaining ticks: 1
 Task 13: READY, remaining ticks: 400
 ------------------------

 --- Scheduler status ---
 Task 10: FINISHED, remaining ticks: 0
 Task 11: READY, remaining ticks: 5
 Task 12: READY, remaining ticks: 1
 Task 13: READY, remaining ticks: 400
 ------------------------

 --- Scheduler status ---
 Task 10: FINISHED, remaining ticks: 0
 Task 11: RUNNING, remaining ticks: 3
 Task 12: READY, remaining ticks: 1
 Task 13: READY, remaining ticks: 400
 ------------------------

 --- Scheduler status ---
 Task 10: FINISHED, remaining ticks: 0
 Task 11: RUNNING, remaining ticks: 1
 Task 12: READY, remaining ticks: 1
 Task 13: READY, remaining ticks: 400
 ------------------------

 --- Scheduler status ---
 Task 10: FINISHED, remaining ticks: 0
 Task 11: FINISHED, remaining ticks: 0
 Task 12: READY, remaining ticks: 1
 Task 13: READY, remaining ticks: 400
 ------------------------

 --- Scheduler status ---
 Task 10: FINISHED, remaining ticks: 0
 Task 11: FINISHED, remaining ticks: 0
 Task 12: FINISHED, remaining ticks: 0
 Task 13: READY, remaining ticks: 400
 ------------------------

 --- Scheduler status ---
 Task 10: FINISHED, remaining ticks: 0
 Task 11: FINISHED, remaining ticks: 0
 Task 12: FINISHED, remaining ticks: 0
 Task 13: RUNNING, remaining ticks: 398
 ------------------------



 RR

 --- Scheduler status ---
 Task 10: READY, remaining ticks: 2
 Task 11: READY, remaining ticks: 5
 Task 12: READY, remaining ticks: 1
 Task 13: READY, remaining ticks: 400
 ------------------------

 --- Scheduler status ---
 Task 10: READY, remaining ticks: 2
 Task 11: READY, remaining ticks: 3
 Task 12: READY, remaining ticks: 1
 Task 13: READY, remaining ticks: 400
 ------------------------

 --- Scheduler status ---
 Task 10: READY, remaining ticks: 2
 Task 11: READY, remaining ticks: 3
 Task 12: FINISHED, remaining ticks: 0
 Task 13: READY, remaining ticks: 400
 ------------------------

 --- Scheduler status ---
 Task 10: READY, remaining ticks: 2
 Task 11: READY, remaining ticks: 3
 Task 12: FINISHED, remaining ticks: 0
 Task 13: READY, remaining ticks: 398
 ------------------------

 --- Scheduler status ---
 Task 10: FINISHED, remaining ticks: 0
 Task 11: READY, remaining ticks: 3
 Task 12: FINISHED, remaining ticks: 0
 Task 13: READY, remaining ticks: 398
 ------------------------

 --- Scheduler status ---
 Task 10: FINISHED, remaining ticks: 0
 Task 11: READY, remaining ticks: 1
 Task 12: FINISHED, remaining ticks: 0
 Task 13: READY, remaining ticks: 398
 ------------------------

 --- Scheduler status ---
 Task 10: FINISHED, remaining ticks: 0
 Task 11: READY, remaining ticks: 1
 Task 12: FINISHED, remaining ticks: 0
 Task 13: READY, remaining ticks: 396
 ------------------------
 *
 */

/**
Uwaga: tym razem bez CMake'a, żeby nie tracić czasu na ustawianie.

Skoro extern C, to napiszemy bibliotekę kompatybilną z C i C++ jednocześnie.
A przy okazji przypomnimy (mam nadzieję, ale... :)) enumeracje.

Musimy więc mieć nagłówek, który można załączyć w obu językach (C musi widzieć
tylko to, co rozumie, a C++ może wszystko). Zbudujemy też dynamicznie linkowaną
bibliotekę, którą połączymy z dwoma mainami.

Mamy więc:

// -x c wymusza kompilacje jako C (mamy rozszerzenie .cxx)
gcc -x c main.c Scheduler.cxx -o main_c
g++ main.cxx Scheduler.cxx -o main_cxx

i jako biblioteka:

g++ -fPIC -shared Scheduler.cxx -o libscheduler.so

gcc main.c -L. -lscheduler -lstdc++ -Wl,-rpath,'$ORIGIN' -o main_c_linked
g++ main.cxx -L. -lscheduler -Wl,-rpath,'$ORIGIN' -o main_cxx_linked

Tu dodatkowa informacja - kompilatory definiują makro __cplusplus, jeżeli
kompilują kod w C++, wiec możemy łatwo wykryć w którym języku jesteśmy.
Przypominam też, że pisząc małe wrappery zdefiniowane w całości w nagłówku,
musimy je oznaczyć jako inline, żeby nie łamać ODR.

Program będzie symulacją prostego schedulera, który pozwala na rejestrowanie
zadań, a następnie wykonuje je używając jednej z dwóch strategii -- First In
First Out (FIFO) lub tzw. Round Robin (RR).
W pierwszym wypadku, scheduler wykonuje zadania w kolejności dodania, kończąc
każde w pełni zanim przejdzie do kolejnego. W drugim, poświęca ustaloną ilość
czasu na zadanie i od razu przechodzi do kolejnego, a do obecnego wraca dopiero
po zrobieniu pętli po wszystkich innych - czyli przydziela czas procesora
równomiernie wszystkim zadaniom, bez względu na priorytet czy wymagania.


Przyjmiemy, że scheduler ma ograniczoną (i stałą) pojemność 32 zadań. Jeżeli
jest pełny, dodanie nowego zadania się nie uda. Założymy też, że jeżeli
próbujemy dodać wiele zadań na raz, musimy dodać wszystkie na raz (a więc jeżeli
się nie zmieszczą, nie dodajemy żadnego).
Zauważmy, że mamy efektywnie ring buffer, ale bez nadpisywania aktywnych zadań.
Jedną z możliwych implementacji jest śledzenie początku i końca, tzn. pierwszego
i ostatniego zajętego miejsca (i najlepiej też ilości zajętych miejsc).
Dodatkowo, ponieważ 32 jest potęgą 2, możemy skorzystać z bardziej optymalnego
zawijania:

    a % 2^N <=> a & (2^N - 1)

Innymi słowy, możemy policzyć a % 32 jako a & 31.

Załóżmy, że zadanie będzie reprezentowane przez (być może coś więcej):

    a) etap wykonywania - ready, running, finished
    b) priorytet - low, normal, high
    c) unikalne ID
    d) czas procesora potrzebny do jego pełnego wykonania (mierzony w "tickach")

Natomiast scheduler będzie konfigurowany przez:

    a) wybrany algorytm (fifo, rr)
    b) ilość czasu reprezentowaną przez jeden tick symulacji
    c) dodatkowe flagi konfiguracyjne

Załóżmy sobie, że flagi będą dwie - verbose, uruchamiające wypisywanie
informacji w każdym kroku symulacji, i stop on completion, która zatrzymuje
symulacje gdy wszystkie zadania zostały wykonane. Obydwie flagi mogą być aktywne
(lub nieaktywne) jednocześnie.

Przypominam :), że takie flagi możemy reprezentować jako (nie)aktywne bity
liczby całkowitej. Korzystając z enuma, możemy im też nadać nazwy. Na przykład:

enum {

    NONE = 0,
    A = 1u << 0, // 0000 0001
    B = 1u << 1, // 0000 0010
    C = 1u << 2, // 0000 0100
    itd.

} Enum;

Wtedy:

maska = A | B = 0000 0011
maska & A -> true
maska & B -> true
maska & C -> false


W końcu, przyjmijmy, że różnicą w interfejsie między C a C++ będzie po prostu
obsłużenie scheduler_add_task i scheduler_add_tasks jedną, przeciążoną wersją.
A funkcja run domyślnie wykona 1 krok.

*/
