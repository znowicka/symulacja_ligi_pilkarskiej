# Symulacja ligi piłkarskiej

Projekt zaliczeniowy z przedmiotu Nowoczesny C++ w Programowaniu Funkcyjnym i Obiektowym.
Autorzy: Iga Bebak, Zofia Nowicka, Hubert Wiktorowicz (grupa 2)

Program symuluje cały sezon Ekstraklasy (każdy z każdym, u siebie i na wyjeździe).
Powtarza to wiele razy i podaje, z jakim prawdopodobieństwem każda drużyna zajmie
każde miejsce w tabeli (tablica 18 × 18) oraz jaka jest szansa na spadek.

## Jak zbudować

Do zbudowania projektu potrzebny jest CMake i kompilator obsługujący C++23
(sprawdzaliśmy na Visual Studio 2022 i g++ 13). Nie są potrzebne żadne dodatkowe biblioteki.

W folderze projektu wpisujemy:

```
cmake -S . -B build
cmake --build build --config Release
```

Jeśli używamy g++ z MSYS2 na Windowsie, w pierwszym poleceniu trzeba dodać -G "MinGW Makefiles".

Projekt można też otworzyć w Visual Studio 2022 albo w VS Code z rozszerzeniem CMake Tools.

## Jak uruchomić

```
league_simulation plik_z_druzynami [liczba_symulacji] [seed]
```

- plik_druzyn.csv – plik z drużynami (wymagany), u nas data/ekstraklasa_2026_27.csv,
- liczba_symulacji` – ile razy powtórzyć sezon (domyślnie 100000),
- seed – liczba startowa losowania; ten sam seed daje ten sam wynik (domyślnie losowy).

Przykład:

```
build\league_simulation.exe data\ekstraklasa_2026_27.csv 100000 2026
```

(przy Visual Studio program jest w folderze build\Release)

Program najpierw pokazuje tabelę jednego przykładowego sezonu, a potem tablicę prawdopodobieństw w procentach.

## Plik wejściowy

Dane drużyn są w pliku data/ekstraklasa_2026_27.csv. W każdym wierszu jest nazwa drużyny,
jej ranking ELO i dodatkowy bonus za grę u siebie, oddzielone średnikami:

```
name;elo;homeBonus
Lech Poznan;1575;10
Wisla Krakow;1470;40
```

Linie zaczynające się od # są komentarzami i program je pomija.
Wartości ELO są przybliżone, aktualne można znaleźć na stronie clubelo.com.

## Jak działa symulacja

Każdy mecz jest podzielony na 6 kwadransów. W każdym kwadransie obie drużyny mogą strzelić gola,
a szansa zależy od różnicy w rankingu ELO. Gospodarz dostaje dodatkowe punkty za grę u siebie.
Dzięki temu symulujemy nie tylko kto wygrał, ale też dokładny wynik (0:0 też może się zdarzyć).

Za wygraną drużyna dostaje 3 punkty, za remis 1. Przy równej liczbie punktów decyduje
różnica bramek, a potem liczba strzelonych goli.

## Struktura kodu

- Team.hpp - struktury drużyny, wyniku meczu i wiersza tabeli
- FileReader - wczytywanie drużyn z pliku
- League - symulacja meczu, sezonu i wielu sezonów
- main.cpp - obsługa parametrów i uruchomienie

Nazwy typów piszemy z wielkiej litery (np. MatchResult), a funkcje i zmienne w stylu camelCase
(np. simulateMatch, homeTeamIndex).
