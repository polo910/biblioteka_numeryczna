# Biblioteka numeryczna

Biblioteka w C++ z podstawowymi metodami numerycznymi, napisana w ramach studiów.

## Co potrafi

- interpolacja (Lagrange, Newton)
- układy równań liniowych (eliminacja Gaussa, dekompozycja LU)
- całkowanie numeryczne (prostokąty, trapezy, Simpson, kwadratura Gaussa dla 2, 3 i 4 węzłów)
- aproksymacja metodą najmniejszych kwadratów
- równania różniczkowe (Euler, Heun, punkt środkowy, Runge-Kutta 4. rzędu)
- miejsca zerowe funkcji (bisekcja, Newton, sieczne)

Opis wszystkich funkcji z przykładami jest w pliku `Biblioteka_numeryczna_Dokumentacja.docx`.

## Uruchomienie

Potrzebny jest CMake (3.16 lub nowszy) i kompilator z obsługą C++20 (sama biblioteka wymaga tylko C++11).

```
git clone https://github.com/polo910/biblioteka_numeryczna.git
cd biblioteka_numeryczna
cmake -B build
cmake --build build
```

Testy:

```
ctest --test-dir build --output-on-failure
```

(`--test-dir` działa od CMake 3.20, a w Visual Studio trzeba dodać `-C Debug`)

Przykłady to programy `example1` (kwadratura Gaussa) i `example2` (równania różniczkowe) w katalogu `build/examples`.

Można też po prostu otworzyć folder projektu w CLionie.

## Użycie we własnym projekcie

Wystarczy skopiować `include/library.h` i `src/library.cpp`:

```cpp
#include "library.h"

int main() {
    vector<vector<double>> A = {{2, 1}, {1, 3}};
    vector<double> b = {5, 10};
    vector<double> x = solveLUDecomp(2, A, b); // x = {1, 3}
}
```

```
g++ -std=c++11 main.cpp library.cpp -o program
```

Funkcje rozwiązujące układy równań i szukające miejsc zerowych wypisują na konsolę kolejne kroki obliczeń.

## Struktura

- `include/`, `src/` - kod biblioteki
- `examples/` - przykłady użycia
- `tests/` - testy
