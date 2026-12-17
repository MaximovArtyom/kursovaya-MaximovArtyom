#pragma once
#include <string>
#include <string_view>
#include <memory>
namespace minesweeper
{
    class ComboPolicy : public IScorePolicy
    {
    public:
        int Calculate(int cells, int seconds) const override
        {
            return cells * cells * 5;
        }
    };
}