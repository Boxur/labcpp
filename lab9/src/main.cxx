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

#include "GPUDevice.hxx"
#include "GPUTexture.hxx"

int main() {

  ::gpu::GPUDevice gpu0;

  std::cout << "\n\n---------------------------------\n\n";
  std::cout << "Number of textures (0): " << gpu0.texture_count() << "\n";
  std::cout << "\n\n---------------------------------\n\n";

  {
    ::gpu::GPUTexture texture(gpu0);
    std::cout << "Number of textures (1): " << gpu0.texture_count() << "\n";
    std::cout << "Texture allocated (true): " << gpu0.is_allocated(texture)
              << "\n";
  }

  // tekstura zwolniona przez destruktor
  std::cout << "Number of textures (0): " << gpu0.texture_count() << "\n";

  std::cout << "\n\n---------------------------------\n\n";

  {
    ::gpu::GPUTexture tex0(gpu0);
    ::gpu::GPUTexture tex1(gpu0);
    ::gpu::GPUTexture tex2(gpu0);
    ::gpu::GPUTexture tex3(gpu0);
    ::gpu::GPUTexture tex4(gpu0);

    std::cout << "Number of textures (5): " << gpu0.texture_count() << "\n";
    std::cout << "Texture allocated (true): " << gpu0.is_allocated(tex0)
              << "\n";
    std::cout << "Texture allocated (true): " << gpu0.is_allocated(tex1)
              << "\n";
    std::cout << "Texture allocated (true): " << gpu0.is_allocated(tex2)
              << "\n";
    std::cout << "Texture allocated (true): " << gpu0.is_allocated(tex3)
              << "\n";
    std::cout << "Texture allocated (true): " << gpu0.is_allocated(tex4)
              << "\n";

    std::cout << "\nEarly release:\n\n";

    tex2.release_early(); // Uwaga na double free
    std::cout << "Number of textures (4): " << gpu0.texture_count() << "\n";
    std::cout << "Texture allocated (false): " << gpu0.is_allocated(tex2)
              << "\n";
  }

  std::cout << "Number of textures (0): " << gpu0.texture_count() << "\n";

  std::cout << "\n\n---------------------------------\n\n";

  {
    ::gpu::GPUTexture tex0(gpu0);
    ::gpu::GPUTexture tex1(std::move(tex0));

    std::cout << "Number of textures (1): " << gpu0.texture_count() << "\n";
  }

  std::cout << "Number of textures (0): " << gpu0.texture_count() << "\n";

  std::cout << "\n\n---------------------------------\n\n";

  // Opcjonalnie :)

  {
    ::gpu::GPUTexture tex0(gpu0);
    ::gpu::GPUTexture tex1(gpu0);

    std::cout << "Same ID (false): " << (tex0 == tex1) << "\n";

    tex1 = std::move(tex0);

    std::cout << "Same ID (false): " << (tex0 == tex1) << "\n";
    std::cout << "Number of textures (1): " << gpu0.texture_count() << "\n";
  }
  std::cout << "Number of textures (0): " << gpu0.texture_count() << "\n";

  std::cout << "\n\n---------------------------------\n\n";

  // Nie powinno działać:

  /*
    {
      ::gpu::TextureID id(5);
    }

    {
      ::gpu::GPUDevice gpu1;
      ::gpu::GPUDevice gpu2(gpu1);
    }

    {
      ::gpu::GPUDevice gpu1;
      ::gpu::GPUDevice gpu2(std::move(gpu1));
    }

    {
      ::gpu::GPUDevice gpu1;
      ::gpu::GPUDevice gpu2;
      gpu2 = gpu1;
    }

    {
      ::gpu::GPUDevice gpu1;
      ::gpu::GPUDevice gpu2;
      gpu2 = std::move(gpu1);
    }

    {
      ::gpu::GPUTexture tex0(gpu0);
      ::gpu::GPUTexture tex1(tex0);
    }

    {
      ::gpu::GPUTexture tex0(gpu0);
      ::gpu::GPUTexture tex1(gpu0);
      tex1 = tex0;
    }
  */

  return 0;
}

/*

--------------------------------------------
---------------------------------

Number of textures (0): 0


---------------------------------

Allocating texture: 1

Number of textures (1): 1
Texture allocated (true): 1

Releasing texture: 1

Number of textures (0): 0


---------------------------------

Allocating texture: 2
Allocating texture: 3
Allocating texture: 4
Allocating texture: 5
Allocating texture: 6

Number of textures (5): 5

Texture allocated (true): 1
Texture allocated (true): 1
Texture allocated (true): 1
Texture allocated (true): 1
Texture allocated (true): 1

Early release:

Releasing texture: 4

Number of textures (4): 4
Texture allocated (false): 0

Releasing texture: 6
Releasing texture: 5
Releasing texture: 3
Releasing texture: 2

Number of textures (0): 0


---------------------------------

Allocating texture: 7

Number of textures (1): 1

Releasing texture: 7

Number of textures (0): 0


---------------------------------
---------------------------------------------


Uwaga: Proszę mieć dokończone zadanie, bo mam pomysł na follow up.

Uwaga 2: Nie wkładam do maina testowania operatora kopiującego/przenoszącego, bo
nie wiem czy był. Jeśli ktoś chce spróbować, wyjaśnię na samym dole [2].

Uwaga 3: Przypominam o default i delete. Rozwiązanie może być header only.
Przypominam też o forward declaration.

Uwaga 4: Przypominam o dokładnym czytaniu. Main jest krótki, bo nie wszystko da
się explicite testować (przy tak dalece posuniętej enkapsulacji - uroki OOP :P).


Żeby nie odtwarzać biblioteki standardowej, zróbmy coś, gdzie ani kontenery, ani
smart pointery nie rozwiązują problemu i trzeba napisać copy/move ręcznie. A
przy okazji kolejny trick ze strukturami/klasami.

Zasymulujemy sobie interakcję z GPU, na którym chcemy alokować jakieś zasoby
(przyjmiemy, że tekstury). Taka interakcja zazwyczaj odbywa się przez unikalne
identyfikatory, tzn. mówimy sterownikowi co chcemy i dostajemy integer, którego
używamy później do odnoszenia się do obiektu żyjącego w VRAMie.

Będziemy chcieli zbudować po naszej stronie zestaw wrapperów, które po pierwsze
wprowadzą jasną własność nad zasobami, a po drugie uniemożliwią błędy związane z
przekazaniem błędnego integera (tzn. wprowadzą explicite typ reprezentujący ID).
Sprawimy też, że ID będzie mogło być tworzone tylko obiekt reprezentujący GPU.

Zatem:

1) W C++ nie jesteśmy w stanie utworzyć aliasu na typ prosty, który zachowywałby
się jak oddzielny, unikalny typ [0]. Klasycznym rozwiązaniem jest zapakowanie
takiego typu w strukturę/klasę z konstruktorem oznaczonym jako explicit.
Tzn.

struct TextureID {

    int id;
    explicit TextureID(int value) : id (value){}
};

Jeżeli dodatkowo oznaczymy konstruktory przyjmujące TextureID jako explicit, to
eliminujemy całkowicie możliwość użycia innego typu, który byłby w ukryty sposób
konwertowany na int.

Możemy też zdefiniować operator porównania (musi być w części public):

bool operator==(TextureID const& other_id) const {
    return id == other_id.id;
}

Wtedy możemy porównywać bezpośrednio instancje:

TextureID a(5);
TextureID b(10);
return a == b;

Wy musicie się pobawić trochę bardziej, żeby ID mogło przydzielać tylko
GPUDevice (podpowiedź: prywatny konstruktor). :)


2) GPUDevice implementuje interfejs pojedynczego GPU.
Na nasze potrzeby będzie to alokacja i zwalnianie tekstur oraz generowanie im
unikalnych ID (kolejnych liczb całkowitych). Zakładamy, że każde urządzenie ma
własne ID (tzn. nie są globalnie unikalne).

Przyjmujemy, źe ID są przechowywane w tablicy, a alokacja/dealokacja to dodanie
lub usunięcie i wypisanie komunikatu. Można do usunięcia użyć <algorithm> [1].

Przyjmujemy też, że publiczny interfejs pozwala tylko na sprawdzenie ilości
tekstur oraz czy dana tekstura jest zaalokowana i nic więcej.

Dodatkowo:
- nie da się utworzyć kopii GPUDevice (nie ma to sensu, biorąc pod uwagę
zaalokowane zasoby, itd.)
- nie da się urządzenia też przenieść (chcemy mieć stabilny wskaźnik w zasobach)

Można założyć, że GPUDevice żyje dłużej niż wszystkie instancje GPUTexture.

3) GPUTexture reprezentuje (unikalnego) właściciela tekstury.
W czasie konstrukcji przyjmuje GPUDevice, na którym alokuje teksturę.
A przy destrukcji tekstura powinna być automatycznie zwalniana (i.e. RAII).

Dodatkowo:
- nie da się utworzyć kopii (moglibyśmy alokować nową teksturę w konstruktorze
kopiującym, ale do czegoś takiego lepiej mieć oddzielną funkcję dla czytelności)
- ale da się przenosić (tekstura to już coś co może podróżować po programie :))

------------------------------------------------------------
[0] Oczywiście w cywilizowanych językach można, np. Odin:

TextureID :: distinct int

[1] Można by użyć remove_if + erase, ale wiemy, że ID są unikalne, więc musimy
sprawdzać tylko do pierwszego pasującego wpisu. Stąd najbardziej wydajną wersją
jest użycie find, przeniesienie ostatniego elementu w miejsce znalezionego (nie
zależy nam na kolejności) i pop_back.

[2] Oprócz konstruktora przenoszącego i kopiującego, C++ ma też odpowiadające im
operatory (tj. operator przypisania kopiującego/przenoszącego a z ang. copy/move
assignment operator). Różnica jest tylko taka, że konstruktory są wywoływane
przy tworzeniu obiektu, a operatory jeśli już istniał. Uwaga - nie ma to nic
wspólnego z pojawieniem się "=".

    A a;
    A b = a; // ciągle konstruktor kopiujący

    A a;
    A b;

    b = a; // operator kopiujący, bo b już istnieje

Implementacja operatorów jest analogiczna, z dwoma haczykami:

a) Obiekt do którego kopiujemy/przenosimy może już mieć przypisane własne
zasoby, więc musi je najpierw zwolnić.

b) Konwencja (chociaż nie wymagana) jest taka, że oba operatory zwracają
referencję do obiektu, tzn.

Klasa& operator=(Klasa const&) {
...
return *this;
}

Klasa& operator=(Klasa&&) {
...
return *this;
}

Dzięki temu działają przypisania łańcuchowe, tzn. a = b = c = d.

 */
