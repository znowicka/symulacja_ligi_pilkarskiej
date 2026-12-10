# Symulacja ligi piłkarskiej (Ekstraklasa)

Projekt zaliczeniowy z przedmiotu „Nowoczesny C++ w programowaniu funkcyjnym i obiektowym”.

Autorzy (gr. 2): Iga Bebak, Zofia Nowicka, Hubert Wiktorowicz

Program symuluje cały sezon Ekstraklasy (każdy z każdym, u siebie i na wyjeździe).
Powtarza to wiele razy i podaje, z jakim prawdopodobieństwem każda drużyna zajmie
każde miejsce w tabeli (tablica 18 × 18) oraz jaka jest szansa na spadek.


## Jak zbudować

Potrzebny jest CMake i kompilator C++23 (np. g++ 13+ lub Visual Studio 2022).
Projekt nie używa zewnętrznych bibliotek.

W folderze projektu:

```
cmake -S . -B build
cmake --build build --config Release
```

Na Windows z g++ z MSYS2 w pierwszym poleceniu trzeba podać generator:
`cmake -S . -B build -G "MinGW Makefiles"`.

Program pojawi się w `build/` (przy Visual Studio w `build/Release/`).

Projekt można też otworzyć w Visual Studio 2022 (Plik → Otwórz → Folder…)
albo w VS Code z rozszerzeniem CMake Tools.

## Jak uruchomić

```
league_simulation <plik_druzyn.csv> [liczba_symulacji] [seed]
```

- `plik_druzyn.csv` – plik z drużynami (wymagany), u nas `data/ekstraklasa_2026_27.csv`,
- `liczba_symulacji` – ile razy powtórzyć sezon (domyślnie 100000),
- `seed` – liczba startowa losowania; ten sam seed daje ten sam wynik (domyślnie losowy).

Przykład (uruchamiać z folderu projektu):

```
./build/league_simulation data/ekstraklasa_2026_27.csv 100000 2026
```

Na Windows: `build\league_simulation.exe data\ekstraklasa_2026_27.csv 100000 2026`.

Program wypisuje tabelę jednego przykładowego sezonu, a potem tablicę prawdopodobieństw [%].

## Plik wejściowy

Przykładowe dane: `data/ekstraklasa_2026_27.csv`. Kolumny oddzielone średnikiem,
linie zaczynające się od `#` to komentarze.

```
name;elo;homeBonus
Lech Poznan;1575;10
Wisla Krakow;1470;40
```

- `name` – nazwa drużyny,
- `elo` – siła drużyny w rankingu ELO,
- `homeBonus` – dodatkowa siła w meczach u siebie.

Wartości ELO są przykładowe (aktualne: http://clubelo.com/POL).

## Jak działa symulacja

- Gospodarz dostaje +65 ELO za grę u siebie oraz swój `homeBonus`.
- Mecz jest podzielony na 6 kwadransów. W każdym kwadransie drużyna może strzelić gola –
  im większa przewaga ELO, tym większa szansa. Możliwy jest wynik 0:0.
- Wygrana to 3 pkt, remis 1 pkt. O miejscu decydują punkty, potem różnica bramek, potem bramki zdobyte.
- Sezon jest powtarzany wiele razy, a program liczy, jak często drużyna zajęła dane miejsce.

## Pliki

- `src/Team.hpp` - struktury drużyny, wyniku meczu i wiersza tabeli,
- `src/FileReader.hpp/.cpp` - wczytywanie drużyn z pliku,
- `src/League.hpp/.cpp` - symulacja meczu, sezonu i wielu sezonów,
- `src/main.cpp` - obsługa argumentów i uruchomienie programu,
- `data/` - przykładowe dane.

## Nazewnictwo

Typy (`struct`, `class`) - PascalCase, np. `MatchResult`.
Funkcje i zmienne - camelCase, np. `simulateMatch()`, `homeTeamIndex`. Nazwy są opisowe.
