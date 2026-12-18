#pragma once
#include <map>
#include <string>
#include "GameScore.hpp"

namespace minesweeper
{
    using PlayerRecords = std::map<std::string, GameScore>;
}