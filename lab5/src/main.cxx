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

#include "MessageBuffer.hxx"

void print_message(const char *data, std::size_t length) {

  std::cout << "Printout " << "(" << length << " bytes):\n";

  for (size_t i = 0; i < length; i++)
    std::cout << data[i];

  std::cout << "\n";
}

int main() {

  MessageBuffer::Buffer message_buffer{};

  if (!MessageBuffer::init(&message_buffer, 18)) {

    assert(false && "Initialization failed.");
    return 1;
  }

  /* ------------------------------------------- */

  std::size_t message_length{};
  std::size_t next_size{};

  /* ------------------------------------------- */

  std::cout << "Push 1: \n";
  std::cout << MessageBuffer::push(&message_buffer, "ABCDEFGHIJ", 10) << "\n\n";

  std::cout << "Push 2: \n";
  std::cout << MessageBuffer::push(&message_buffer, "1234", 4) << "\n\n";

  /* ------------------------------------------- */

  std::cout << "Pop 1: \n";

  char output_test1[32];

  if (MessageBuffer::pop(&message_buffer, output_test1, sizeof(output_test1),
                         &message_length)) {

    print_message(output_test1, message_length);

  } else {

    std::cerr << "Output buffer too small.\n";
  }

  /* ------------------------------------------- */

  std::cout << "\n\nPop 2: \n";

  char output_test2[3];

  if (MessageBuffer::pop(&message_buffer, output_test2, sizeof(output_test2),
                         &message_length)) {

    print_message(output_test2, message_length);

  } else {

    std::cerr << "Output buffer too small.\n";
  }

  /* ------------------------------------------- */

  std::cout << "\nPush 3: \n";

  if (MessageBuffer::peek_size(&message_buffer, &next_size)) {
    std::cout << "Next message size: " << next_size << "\n";
  }

  const char *msg3 = "012345678901234567891";
  std::cout << MessageBuffer::push(&message_buffer, msg3, 21) << "\n";

  if (MessageBuffer::peek_size(&message_buffer, &next_size)) {
    std::cout << "Next message size: " << next_size << "\n";
  }

  /* ------------------------------------------- */

  std::cout << "\n\nPop 3: \n";

  if (MessageBuffer::peek_size(&message_buffer, &next_size)) {
    std::cout << "Next message size: " << next_size << "\n";
  }

  auto *output_test3 = new char[next_size];

  if (MessageBuffer::pop(&message_buffer, output_test3, next_size,
                         &message_length)) {

    assert(next_size == message_length);
    print_message(output_test3, message_length);

  } else {

    std::cerr << "Output buffer too small.\n";
  }

  /* ------------------------------------------- */

  delete[] output_test3;

  MessageBuffer::destroy(&message_buffer);
  MessageBuffer::destroy(&message_buffer);
  MessageBuffer::destroy(&message_buffer);

  return 0;
}
/*
Output:

Push 1:
1

Push 2:
1

Pop 1:
Printout (10 bytes):
ABCDEFGHIJ


Pop 2:
Output buffer too small.


Push 3:
Next message size: 4
1
Next message size: 21


Pop 3:
Next message size: 21
Printout (21 bytes):
012345678901234567891

-----------------------------

Założenia:

1) Bufor powinien operować na surowych bajtach i przechowywać rozmiar
wiadomości razem z nią. Zakładamy, że rozmiar to size_t (i.e. 8 bajtów [0]).
Inaczej nie gwarantuję, że poprawne rozwiązanie będzie się pokrywać z outputem.
:)

2) Zawijanie powinno używać maski bitowej, a nie zwykłego modulo [1].

3) Nowe wiadomości nadpisują poprzednie, nawet jeśli tamte nigdy nie zostały
wypisane. Bufor działa jako FIFO.

------------------------------------------------------------------

[0] Oczywiście w normalnych warunkach dobralibyśmy typ tak, żeby header nie był
podobnego rozmiaru co 90% wiadomości.

[1] Zaokrąglanie w górę do potęgi 2 (przy dowolnej ilości bitów).
Warunki:
    a) unsigned
    b) value != 0
    c) bits <=> ilość bitów jaką zajmuje typ

    --value;
    for ( std::size_t shift = 1; shift < bits; shift <<= 1 ) {
        value |= value >> shift;
    }
    return value + 1;

PS. Nie trzeba się tej pętli bać. Jeżeli wszystko jest znane w czasie
kompilacji, gcc z -O3 robi unroll. Na przykład, dla uint32, wyprodukuje:

--value;
value |= value >> 1;
value |= value >> 2;
value |= value >> 4;
value |= value >> 8;
value |= value >> 16;
return value + 1;

Początkowe -1 jest tylko po to, żeby liczba już będąca potęgą 2ki wróciła do tej
samej wartości (inaczej mielibyśmy np. 2->4). Reszta ustawia wszystkie bity po
prawej od odpowiadającego 2^N na 1, tzn. kończymy z czymś w rodzaju:

0000 0000 0011 1111 + 1 = 0000 0000 0100 0000
 */
