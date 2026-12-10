#include "League.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

namespace league
{

// Parametry modelu
constexpr int quartersInMatch{6};                 // 90 minut / 15 minut
constexpr double averageGoalChancePerQuarter{0.24}; // ok. 1.45 gola na drużynę w meczu
constexpr double leagueHomeAdvantage{65.0};       // atut własnego boiska w punktach ELO
constexpr int pointsForWin{3};
constexpr int pointsForDraw{1};
constexpr std::size_t relegationPlaces{3};

League::League(const std::vector<Team>& teams, const unsigned int seed) :
teams{teams}, randomEngine{seed}
{
}

double League::goalProbabilityPerQuarter(const double eloDifference) const
{
    // Wzór ELO: oczekiwany wynik drużyny (od 0 do 1).
    const auto expectedScore{1.0 / (1.0 + std::pow(10.0, -eloDifference / 400.0))};

    // Równe drużyny (expectedScore = 0.5) mają szansę 0.24 na gola w kwadransie.
    // Mocniejsza drużyna ma większą szansę, słabsza mniejszą.
    return 2.0 * averageGoalChancePerQuarter * expectedScore;
}

MatchResult League::simulateMatch(const std::size_t homeTeamIndex, const std::size_t awayTeamIndex)
{
    const Team& homeTeam{teams[homeTeamIndex]};
    const Team& awayTeam{teams[awayTeamIndex]};

    const auto homeStrength{homeTeam.elo + leagueHomeAdvantage + homeTeam.homeBonus};
    const auto awayStrength{awayTeam.elo};

    const auto homeGoalChance{goalProbabilityPerQuarter(homeStrength - awayStrength)};
    const auto awayGoalChance{goalProbabilityPerQuarter(awayStrength - homeStrength)};

    std::uniform_real_distribution<double> randomNumber{0.0, 1.0};

    MatchResult result{homeTeamIndex, awayTeamIndex, 0, 0};
    for (int quarter{0}; quarter < quartersInMatch; ++quarter)
    {
        if (randomNumber(randomEngine) < homeGoalChance)
        {
            ++result.homeGoals;
        }
        if (randomNumber(randomEngine) < awayGoalChance)
        {
            ++result.awayGoals;
        }
    }
    return result;
}

std::vector<TableRow> League::simulateSeason()
{
    std::vector<TableRow> table(teams.size());
    for (std::size_t teamIndex{0}; teamIndex < teams.size(); ++teamIndex)
    {
        table[teamIndex].teamIndex = teamIndex;
    }

    // Każda drużyna gra z każdą u siebie i na wyjeździe.
    for (std::size_t homeIndex{0}; homeIndex < teams.size(); ++homeIndex)
    {
        for (std::size_t awayIndex{0}; awayIndex < teams.size(); ++awayIndex)
        {
            if (homeIndex == awayIndex)
            {
                continue;
            }

            const auto [home, away, homeGoals, awayGoals]{simulateMatch(homeIndex, awayIndex)};

            TableRow& homeRow{table[home]};
            TableRow& awayRow{table[away]};

            homeRow.goalsScored += homeGoals;
            homeRow.goalsConceded += awayGoals;
            awayRow.goalsScored += awayGoals;
            awayRow.goalsConceded += homeGoals;

            if (homeGoals > awayGoals)
            {
                homeRow.points += pointsForWin;
            }
            else if (homeGoals < awayGoals)
            {
                awayRow.points += pointsForWin;
            }
            else
            {
                homeRow.points += pointsForDraw;
                awayRow.points += pointsForDraw;
            }
        }
    }

    // Kolejność: punkty, różnica bramek, bramki zdobyte.
    std::sort(table.begin(), table.end(), [](const TableRow& first, const TableRow& second)
    {
        if (first.points != second.points)
        {
            return first.points > second.points;
        }
        const auto firstDifference{first.goalsScored - first.goalsConceded};
        const auto secondDifference{second.goalsScored - second.goalsConceded};
        if (firstDifference != secondDifference)
        {
            return firstDifference > secondDifference;
        }
        return first.goalsScored > second.goalsScored;
    });

    return table;
}

void League::runSimulations(const int numberOfSimulations)
{
    simulationCount = numberOfSimulations;
    placeCounts.assign(teams.size(), std::vector<int>(teams.size(), 0));

    for (int simulation{0}; simulation < numberOfSimulations; ++simulation)
    {
        const auto table{simulateSeason()};
        for (std::size_t place{0}; place < table.size(); ++place)
        {
            ++placeCounts[table[place].teamIndex][place];
        }
    }
}

void League::printSeasonTable(const std::vector<TableRow>& table) const
{
    std::cout << "Place  Pts  Goals    Team\n";
    for (std::size_t place{0}; place < table.size(); ++place)
    {
        const TableRow& row{table[place]};
        std::cout << std::setw(4) << place + 1 << ".  "
                  << std::setw(3) << row.points << "  "
                  << std::setw(3) << row.goalsScored << ":" << std::left << std::setw(3)
                  << row.goalsConceded << std::right << "  "
                  << teams[row.teamIndex].name << "\n";
    }
}

void League::printProbabilityTable() const
{
    std::cout << "Probability [%] of each place (" << simulationCount << " simulations)\n\n";

    for (std::size_t place{0}; place < teams.size(); ++place)
    {
        std::cout << std::setw(6) << place + 1;
    }
    std::cout << "  Releg.  Team\n";

    std::cout << std::fixed << std::setprecision(1);
    for (std::size_t teamIndex{0}; teamIndex < teams.size(); ++teamIndex)
    {
        double relegationProbability{0.0};
        for (std::size_t place{0}; place < teams.size(); ++place)
        {
            const auto probability{100.0 * placeCounts[teamIndex][place] / simulationCount};
            std::cout << std::setw(6) << probability;

            if (place >= teams.size() - relegationPlaces)
            {
                relegationProbability += probability;
            }
        }
        std::cout << std::setw(8) << relegationProbability << "  " << teams[teamIndex].name << "\n";
    }
}

}
