#include "AdventureGame.hpp"
#include <iostream>
#include "SpeedBonusPolicy.hpp"
#include "Exceptions.hpp"

namespace minesweeper
{
    AdventureGame::AdventureGame(std::shared_ptr<Field> field, int level, int timeLimit,
        std::unique_ptr<IScorePolicy> policy)
        : BaseGame("Adventure", std::move(field))
        , m_level(level)
        , m_timeLimit(timeLimit)
        , m_timeRemaining(timeLimit)
        , m_policy(std::move(policy))
    {
        std::cout << "[AdventureGame ctor] уровень " << m_level<< ", лимит: " << m_timeLimit << " ходов"<< ", политика: " << (m_policy ? "задана" : "отсутствует") << "\n";
    }

    AdventureGame::AdventureGame(std::shared_ptr<Field> field, int level, int timeLimit)
        : AdventureGame(std::move(field), level, timeLimit, nullptr)
    {
    }
    AdventureGame::AdventureGame(const AdventureGame& other)
        : BaseGame(other)
        , m_level(other.m_level)
        , m_timeLimit(other.m_timeLimit)
        , m_timeRemaining(other.m_timeRemaining)
        , m_score(other.m_score)
        , m_openedCells(other.m_openedCells)
    {
        m_field = std::make_shared<Field>(
            other.m_field->GetRows(),
            other.m_field->GetCols(),
            other.m_field->GetMineCount());

        if (other.m_policy)
        {
            
            m_policy = std::make_unique<SpeedBonusPolicy>();
        }

        std::cout << "[AdventureGame copy ctor] (глубока€ копи€)\n";
    }

    AdventureGame& AdventureGame::operator=(const AdventureGame& other)
    {
        if (this == &other)
        {
            return *this;
        }

        BaseGame::operator=(other);
        m_level = other.m_level;
        m_timeLimit = other.m_timeLimit;
        m_timeRemaining = other.m_timeRemaining;
        m_score = other.m_score;
        m_openedCells = other.m_openedCells;

        if (other.m_policy)
        {
            m_policy = std::make_unique<SpeedBonusPolicy>();
        }
        else
        {
            m_policy.reset();
        }

        return *this;
    }

    AdventureGame::AdventureGame(AdventureGame&& other) noexcept
        : BaseGame(std::move(other))
        , m_level(other.m_level)
        , m_timeLimit(other.m_timeLimit)
        , m_timeRemaining(other.m_timeRemaining)
        , m_score(other.m_score)
        , m_openedCells(other.m_openedCells)
        , m_policy(std::move(other.m_policy))  
    {
        other.m_level = 0;
        other.m_timeLimit = 0;
        other.m_timeRemaining = 0;
        other.m_score = 0;
        other.m_openedCells = 0;

        std::cout << "[AdventureGame move ctor]\n";
    }

    AdventureGame& AdventureGame::operator=(AdventureGame&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        BaseGame::operator=(std::move(other));
        m_level = other.m_level;
        m_timeLimit = other.m_timeLimit;
        m_timeRemaining = other.m_timeRemaining;
        m_score = other.m_score;
        m_openedCells = other.m_openedCells;
        m_policy = std::move(other.m_policy);

        other.m_level = 0;
        other.m_timeLimit = 0;
        other.m_timeRemaining = 0;
        other.m_score = 0;
        other.m_openedCells = 0;

        return *this;
    }

    AdventureGame::~AdventureGame()
    {
        std::cout << "[AdventureGame dtor] уровень " << m_level<< ", финальный счЄт: " << m_score << "\n";
    }

    void AdventureGame::Start()
    {
        std::cout << "[AdventureGame] Ќачало уровн€ " << m_level
            << ", у вас " << m_timeLimit << " ходов\n";
        m_field->PlaceMines();
        m_field->CalculateNeighborMines();
        m_gameOver = false;
        m_victory = false;
        m_timeRemaining = m_timeLimit;
        m_score = 0;
        m_openedCells = 0;
    }

    void AdventureGame::MakeMove(int row, int col, bool setFlag)
    {
        if (m_gameOver)
        {
            throw GameFinishedException(GetTitle());
        }

        if (setFlag)
        {
            m_field->FlagCell(row, col);
        }
        else
        {
            m_field->OpenCell(row, col);
            if (m_field->GetCell(row, col).HasMine())
            {
                m_gameOver = true;
                m_victory = false;
                std::cout << "[AdventureGame] ѕоражение! ѕодорвались на мине!\n";
                return;
            }
            m_openedCells++; 
        }

        CheckVictory();
    }

    bool AdventureGame::CheckVictory() const
    {
        return m_victory;
    }

    std::string AdventureGame::Describe() const
    {
        return Header() + ", уровень " + std::to_string(m_level) +
            ", лимит: " + std::to_string(m_timeLimit) + " ходов" +
            ", осталось: " + std::to_string(m_timeRemaining) + " ходов" +
            ", счЄт: " + std::to_string(m_score);
    }

    std::unique_ptr<BaseGame> AdventureGame::Clone() const
    {
        return std::make_unique<AdventureGame>(*this);
    }


    void AdventureGame::AddScore(int points)
    {
        if (points < 0)
        {
            throw NegativeScoreException(GetTitle());
        }
        m_score += points;
    }


}