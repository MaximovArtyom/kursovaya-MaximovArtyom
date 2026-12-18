#pragma once
#include <variant>
#include <string>
#include <vector>
#include <ostream>
#include <span>        
#include <compare>
namespace minesweeper
{
    struct Victory { int finalScore{ 0 }; };
    struct Defeat { int cellsOpened{ 0 }; };
    struct Timeout { int secondsLeft{ 0 }; };

    using GameResult = std::variant<Victory, Defeat, Timeout>;

    template<typename... Handlers>
    struct Overloaded : Handlers...
    {
        using Handlers::operator()...;
    };
    template<typename... Handlers>
    Overloaded(Handlers...) -> Overloaded<Handlers...>;

    inline std::string DescribeResult(const GameResult& result)
    {
        return std::visit(Overloaded{
            [](const Victory& v) { return "Победа! Счёт: " + std::to_string(v.finalScore); },
            [](const Defeat& d) { return "Поражение. Открыто клеток: " + std::to_string(d.cellsOpened); },
            [](const Timeout& t) { return "Время вышло. Осталось секунд: " + std::to_string(t.secondsLeft); },
            }, result);
    }

    inline int TotalScore(const std::vector<GameResult>& results)
    {
        int total = 0;
        for (const auto& r : results)
        {
            std::visit([&total](const auto& concrete) {
                if constexpr (requires { concrete.finalScore; }) {
                    total += concrete.finalScore;
                }
                else if constexpr (requires { concrete.cellsOpened; }) {
                    total += concrete.cellsOpened;
                }
                }, r);
        }
        return total;
    }
}