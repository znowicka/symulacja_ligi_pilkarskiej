#include "FileReader.hpp"
#include "League.hpp"

#include <cstdlib>
#include <iostream>
#include <random>
#include <string>

// Użycie:
//   league_simulation <plik_druzyn.csv> [liczba_symulacji] [seed]
// Przykład:
//   league_simulation data/ekstraklasa_2026_27.csv 100000 2026

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "usage: " << argv[0] << " <teams_file.csv> [simulation_count] [seed]\n";
        return EXIT_FAILURE;
    }

    const std::string fileName{argv[1]};
    int simulationCount{100000};
    unsigned int seed{std::random_device{}()};

    try
    {
        if (argc >= 3)
        {
            simulationCount = std::stoi(argv[2]);
        }
        if (argc >= 4)
        {
            seed = static_cast<unsigned int>(std::stoul(argv[3]));
        }
    }
    catch (const std::exception&)
    {
        std::cout << "error: simulation_count and seed must be numbers\n";
        return EXIT_FAILURE;
    }

    if (simulationCount <= 0)
    {
        std::cout << "error: simulation_count must be greater than 0\n";
        return EXIT_FAILURE;
    }

    const auto teams{league::loadTeams(fileName)};
    if (!teams.has_value())
    {
        std::cout << "error: " << teams.error() << "\n";
        return EXIT_FAILURE;
    }

    std::cout << "Teams: " << teams->size() << ", seed: " << seed << "\n\n";

    league::League league{teams.value(), seed};

    std::cout << "Example season:\n";
    league.printSeasonTable(league.simulateSeason());

    std::cout << "\nSimulating " << simulationCount << " seasons...\n";
    league.runSimulations(simulationCount);
    league.printProbabilityTable();

    return EXIT_SUCCESS;
}
