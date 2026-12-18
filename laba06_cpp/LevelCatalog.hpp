#pragma once
#include <vector>
#include <memory>
#include <string>
#include <string_view>
#include <concepts>
#include <stdexcept>
#include <functional>
#include <utility>
#include "BaseGame.hpp"

namespace minesweeper
{
    template<typename T>
        requires std::derived_from<T, BaseGame>
    class LevelCatalog
    {
    private:
        std::string m_name{};
        std::vector<std::unique_ptr<T>> m_levels{};

    public:
        explicit LevelCatalog(std::string_view name) : m_name{ name } {}

        const T* Find(std::string_view title) const
        {
            for (const auto& level : m_levels)
            {
                if (level->GetTitle() == title)
                {
                    return level.get();
                }
            }
            return nullptr;
        }

        const T* Find(int gameNumber) const
        {
            for (const auto& level : m_levels)
            {
                if (level->GetGameNumber() == gameNumber)
                {
                    return level.get();
                }
            }
            return nullptr;
        }

        void Add(std::unique_ptr<T> level)
        {
            m_levels.push_back(std::move(level));
        }

        [[nodiscard]] std::size_t Size() const
        {
            return m_levels.size();
        }

        T& operator[](std::size_t index)
        {
            return *m_levels.at(index);
        }

        const T& operator[](std::size_t index) const
        {
            return *m_levels.at(index);
        }

        [[nodiscard]] std::size_t CountCompleted() const
        {
            std::size_t count = 0;
            for (const auto& level : m_levels)
            {
                if (level->IsVictory())
                {
                    ++count;
                }
            }
            return count;
        }

        [[nodiscard]] std::size_t CountAvailable() const
        {
            std::size_t count = 0;
            for (const auto& level : m_levels)
            {
                if (!level->IsGameOver())
                {
                    ++count;
                }
            }
            return count;
        }

        std::vector<std::unique_ptr<T>> ReleaseAll()
        {
            return std::exchange(m_levels, {});
        }

        template<typename U>
            requires std::derived_from<U, T>
        void TakeAll(LevelCatalog<U>& other)
        {
            for (auto& level : other.ReleaseAll())
            {
                m_levels.push_back(std::move(level));
            }
        }

        template<typename N>
            requires std::integral<N> || std::floating_point<N>
        [[nodiscard]] double PercentCompleted(N completed, N total) const
        {
            if (total == 0)
            {
                throw std::invalid_argument{ "PercentCompleted: total == 0" };
            }
            return 100.0 * static_cast<double>(completed) / static_cast<double>(total);
        }

        template<typename Predicate>
        [[nodiscard]] std::vector<const T*> FindIf(Predicate pred) const
        {
            std::vector<const T*> result;
            for (const auto& level : m_levels)
            {
                if (pred(*level))
                {
                    result.push_back(level.get());
                }
            }
            return result;
        }

        [[nodiscard]] const std::string& GetName() const
        {
            return m_name;
        }
    };
}