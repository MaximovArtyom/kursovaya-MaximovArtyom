#pragma once
#include <vector>
#include <ranges>
#include <algorithm>
#include "GameAttempt.hpp"

namespace minesweeper
{
    class GameSession
    {
    private:
        int m_graceMoves{ 3 };              
        std::vector<GameAttempt> m_attempts{};

    public:
        void AddAttempt(const GameAttempt& attempt)
        {
            m_attempts.push_back(attempt);
        }
        [[nodiscard]] long long CountPenalized() const
        {
            return std::count_if(m_attempts.begin(), m_attempts.end(),
                [this](const GameAttempt& attempt) {
                    return attempt.movesCount > m_graceMoves;
                });
        }

        [[nodiscard]] int GetGraceMoves() const { return m_graceMoves; }
        [[nodiscard]] std::size_t GetAttemptCount() const { return m_attempts.size(); }
    };
}