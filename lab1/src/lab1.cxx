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

#include "Stack.h"

int main() {

  Stack stack;

  stack_init(&stack, 4); // 4 (elementy) to początkowa pojemność bufora
  stack_print_status(&stack);

  stack_push(&stack, 10);
  stack_push(&stack, 20);
  stack_push(&stack, 30);
  stack_push(&stack, 40);

  stack_print_status(&stack);

  printf("Pop: %d\n", stack_pop(&stack));
  printf("Pop: %d\n", stack_pop(&stack));

  stack_push(&stack, 50);
  stack_push(&stack, 60);
  stack_push(&stack, 70);

  stack_print_status(&stack);

  while (!stack_is_empty(&stack)) {
    printf("Pop: %d\n", stack_pop(&stack));
  }

  stack_destroy(&stack);

  return 0;
}

/**
    Proszę zaimplementować stos oparty o ciągły, liniowy bufor.
    Zakładamy, że przechowuje liczby całkowite, a jego pojemność podwaja się
   przy przepełnieniu.

    Oczekiwany output:

        size=0, capacity=4
        size=4, capacity=4
        Pop: 40
        Pop: 30
        size=5, capacity=8
        Pop: 70
        Pop: 60
        Pop: 50
*/
