#pragma once
#include <string>
#include <string_view>
#include <memory>
namespace minesweeper
{
	class IScorePolicy
	{
	public:
		virtual ~IScorePolicy() = default;
		virtual int Calculate(int openedCells, int secondsElapsed) const = 0;
	};

}