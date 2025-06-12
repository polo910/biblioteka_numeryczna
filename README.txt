BIBLIOTEKA NUMERYCZNA
======================

OPIS BIBLIOTEKI
================

Biblioteka Numeryczna to kompleksowe narzędzie do rozwiązywania problemów numerycznych w języku C++. Biblioteka zawiera implementacje najważniejszych algorytmów numerycznych używanych w inżynierii i naukach ścisłych.

MOŻLIWOŚCI BIBLIOTEKI:

• Interpolacja funkcji (metody Lagrange'a i Newton'a)
• Rozwiązywanie układów równań liniowych (eliminacja Gaussa, dekompozycja LU)
• Całkowanie numeryczne (metody trapezów, prostokątów, Simpsona, kwadratura Gaussa)
• Aproksymacja funkcji metodą najmniejszych kwadratów
• Rozwiązywanie równań różniczkowych (Euler, Heun, punkt środkowy, Runge-Kutta)
• Znajdowanie pierwiastków równań nieliniowych (bisekcja, Newton, sieczne)

INSTALACJA
==========

WYMAGANIA SYSTEMOWE:
- Kompilator C++ z obsługą standardu C++11 lub nowszego
- System operacyjny: Windows, Linux, macOS
- Środowisko programistyczne (opcjonalnie): Visual Studio, Code::Blocks, CLion

INSTRUKCJA INSTALACJI:

1. Pobranie biblioteki:
   Pobierz pliki: library.h i library.cpp

2. Dodanie do projektu:
   Skopiuj pliki do katalogu swojego projektu

3. Kompilacja:
   g++ -o program main.cpp library.cpp

4. Dołączenie do kodu:
   #include "library.h"