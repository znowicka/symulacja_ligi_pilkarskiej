#pragma once

#include "Team.hpp"

#include <expected>
#include <string>
#include <vector>

namespace league
{

using TeamsOrError = std::expected<std::vector<Team>, std::string>;

// Wczytuje drużyny z pliku CSV w formacie: name;elo;homeBonus
// Linie zaczynające się od '#' oraz nagłówek są pomijane.
// Zwraca listę drużyn albo opis błędu.
TeamsOrError loadTeams(const std::string& fileName);

}
