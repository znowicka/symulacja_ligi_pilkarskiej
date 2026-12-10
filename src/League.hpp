#pragma once

#include "Team.hpp"

#include <random>
#include <vector>

namespace league
{

class League
{
public:
    League(const std::vector<Team>& teams, const unsigned int seed);

    // Symuluje jeden mecz: 90 minut podzielone na 6 kwadransów.
    MatchResult simulateMatch(const std::size_t homeTeamIndex, const std::size_t awayTeamIndex);

    // Symuluje cały sezon (każdy z każdym, u siebie i na wyjeździe)
    // i zwraca tabelę końcową posortowaną od 1. miejsca.
    std::vector<TableRow> simulateSeason();

    // Symuluje sezon wiele razy i zlicza, ile razy drużyna zajęła dane miejsce.
    void runSimulations(const int numberOfSimulations);

    void printSeasonTable(const std::vector<TableRow>& table) const;
    void printProbabilityTable() const;

private:
    double goalProbabilityPerQuarter(const double eloDifference) const;

    std::vector<Team> teams{};
    std::mt19937 randomEngine{};

    // placeCounts[drużyna][miejsce] - ile razy drużyna zajęła dane miejsce
    std::vector<std::vector<int>> placeCounts{};
    int simulationCount{};
};

}
