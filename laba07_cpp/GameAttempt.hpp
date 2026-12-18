#pragma once
#include <string>
#include "GameScore.hpp"

namespace minesweeper
{
    struct GameAttempt
    {
        std::string gameTitle{};    
        int movesCount{ 0 };        
        GameScore finalScore{};     
        bool completed{ false };
        friend std::ostream& operator<<(std::ostream& out, const GameAttempt& attempt)
        {
            out << attempt.gameTitle
                << " (" << attempt.movesCount << " ходов, "
                << attempt.finalScore
                << (attempt.completed ? ", завершена" : ", в процессе") << ")";
            return out;
        }
    };
}