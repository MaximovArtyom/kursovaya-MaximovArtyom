#pragma once
#include <string>
#include <string_view>
#include <memory>
namespace minesweeper
{
	class IScorable
	{
	public:
		virtual ~IScorable() = default;
		virtual int GetScore() const = 0;
		virtual void AddScore(int points) = 0;
	};

}


