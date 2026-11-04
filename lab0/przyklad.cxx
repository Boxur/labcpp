/*
Najważniejsze informacje:
- nie korzystamy z internetu, notatek, kodu sąsiada, etc.
- można korzystać z intellisense i dokumentacji C++ (np. cppreference), ale nie
z automatycznej generacji (copilot, itd.)
- nie można w żaden sposób modyfikować maina (chyba, że jest to jasno oznaczone
moim komentarzem)
- w razie wątpliwości z zadaniem, proszę pytać! czasem popełniam błędy :)

- Od pewnych zajęć zaczniemy się przestawiać na używanie CMake (dobrze sobie za
wczasu ogarnąć podstawy)
- CMake musi mieć flagi generujące warningi, tzn. minimum -Wall -Wextra
(opcjonalnie -Wpedantic)
- można sobie przygotować standardowy (za wyjątkiem jednych zajęć poświęconych
pisaniu prostego CMakeLists od zera)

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

- przypominam o istnieniu valgrinda; to że OS ma wirtualną pamięć nie zwalnia ze
zwalniania :)
- wycieki mają duży wpływ na ocenę
- komentarze muszą pojawić się przy każdej strukturze/klasie oraz przy każdej
funkcji/metodzie (brak jednego to -0.5)
- nie trzeba pisać oczywistości (np. że coś jest funkcją)

- przez kilka pierwszych zajęć nie używamy kontenerów STL (np. vector); w pewnym
momencie je wprowadzimy, niezależnie od wykładu
- będę się czepiać const correctness i poprawnego przekazywania argumentów przez
referencję i wartość
- będę się też czepiać konsekwencji w przyjętej konwencji, np. snake_case vs.
CamelCase (jest dowolna, ale musi być stosowana konsekwentnie i tak, żeby dało
się odróżnić różne "kategorie" obiektów, np. NazwaKlasy, ale nazwaFunkcji i
m_prywatnePoleKlasy, ale publicznePoleStruktury)

- proszę czytać feedback i ewentualne maile grupowe!
- naprawianie problemów, docieranie stylu, itd. odbywa się głównie przez
feedback
- po dwukrotnym zignorowaniu tych samych uwag, zaczynam obcinać punkty za styl

- proszę nie prosić o nieoceniane zajęcia; są opcją awaryjną, gdyby większości
grupy nie poszło :)
*/

#include "HelloWorld.hxx"

int main() { greet(); }

/**
    Opis i wskazówki.

    Oczekiwany output:
        Hello World!

    (nie musi być 1-do-1, jeżeli sens jest zachowany, "Hello" też byłoby ok)
*/
