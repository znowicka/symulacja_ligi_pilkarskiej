#pragma once

#include <string>
#include <cstddef>

namespace league
{

// Parametry drużyny wczytywane z pliku wejściowego.
struct Team
{
    std::string name{};
    double elo{};        // siła drużyny w rankingu ELO
    double homeBonus{};  // dodatkowa siła w meczach u siebie (np. Wisła Kraków)
};

// Wynik jednego meczu.
struct MatchResult
{
    std::size_t homeTeamIndex{};
    std::size_t awayTeamIndex{};
    int homeGoals{};
    int awayGoals{};
};

// Jeden wiersz tabeli ligowej.
struct TableRow
{
    std::size_t teamIndex{};
    int points{};
    int goalsScored{};
    int goalsConceded{};
};

}
