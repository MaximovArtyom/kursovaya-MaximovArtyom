#pragma once
#include <memory>
#include <chrono>
#include "BaseGame.hpp"
#include "IScorable.hpp"
#include "IScorePolicy.hpp"
#pragma once

namespace minesweeper
{
    class AdventureGame final: public BaseGame, public IScorable
    {
    private:
        int m_level;
        int m_timeLimit;
        int m_timeRemaining;
        int m_score{ 0 };
        int m_openedCells{ 0 };
        std::unique_ptr<IScorePolicy> m_policy;
    public:
        AdventureGame(std::shared_ptr<Field> field,int level, int timeLimit,std::unique_ptr<IScorePolicy> policy);
        AdventureGame(std::shared_ptr<Field> field, int level, int timeLimit);
        ~AdventureGame() override;
        AdventureGame& operator=(const AdventureGame& other);
        AdventureGame(const AdventureGame& other);
        AdventureGame& operator=(AdventureGame&& other) noexcept;
        AdventureGame(AdventureGame&& other) noexcept;
        void SetScorePolicy(std::unique_ptr<IScorePolicy> p) { m_policy = std::move(p); }
        void FinishGame(int seconds)
        {
            int finalScore = m_policy->Calculate(m_openedCells, seconds);
            AddScore(finalScore);
        }
        int GetScore() const override { return m_score; }
        void AddScore(int points) override;
        bool CheckVictory() const override;
        void MakeMove(int row, int col, bool setFlag) override;
        void Start() override;
        std::string Describe() const override;
        std::unique_ptr<BaseGame> Clone() const override;
        std::string GetKind() const { return "Приключенческая игра"; }
        int GetScoreValue() const override { return GetScore(); }
        int GetLevel() const { return m_level; }
        int GetTimeLimit() const{ return m_timeLimit; }
    };
}