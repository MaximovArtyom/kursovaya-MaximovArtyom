#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <algorithm>
#include "IScorePolicy.hpp"
namespace minesweeper
{
    class SpeedBonusPolicy : public IScorePolicy
    {
    public:
        virtual ~SpeedBonusPolicy() = default;
        int Calculate(int cells, int seconds) const override
        {
            return cells * 10 + std::max(0, 300 - seconds);
        }
    };
}

