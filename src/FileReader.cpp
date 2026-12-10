#include "FileReader.hpp"

#include <fstream>
#include <sstream>

namespace league
{

TeamsOrError loadTeams(const std::string& fileName)
{
    std::ifstream file{fileName};
    if (!file)
    {
        return std::unexpected("cannot open file: " + fileName);
    }

    std::vector<Team> teams{};
    std::string line{};

    while (std::getline(file, line))
    {
        // pliki z Windows mają na końcu linii znak '\r'
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        // pomijamy puste linie, komentarze i nagłówek
        if (line.empty() || line[0] == '#' || line.starts_with("name;"))
        {
            continue;
        }

        std::istringstream lineStream{line};
        std::string name{};
        std::string eloText{};
        std::string homeBonusText{};

        std::getline(lineStream, name, ';');
        std::getline(lineStream, eloText, ';');
        std::getline(lineStream, homeBonusText, ';');

        try
        {
            const auto elo{std::stod(eloText)};
            const auto homeBonus{homeBonusText.empty() ? 0.0 : std::stod(homeBonusText)};
            teams.push_back(Team{name, elo, homeBonus});
        }
        catch (const std::exception&)
        {
            return std::unexpected("wrong number in line: " + line);
        }
    }

    if (teams.size() < 2)
    {
        return std::unexpected("file must contain at least 2 teams: " + fileName);
    }

    return teams;
}

}
