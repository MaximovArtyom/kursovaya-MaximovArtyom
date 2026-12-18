#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <stdexcept>
class NegativeScoreException : public std::logic_error
{
public:
    explicit NegativeScoreException(std::string_view title)
        : std::logic_error{ "отрицательные очки в игре: " + std::string(title) } {}
};

class GameFinishedException : public std::runtime_error
{
public:
    explicit GameFinishedException(std::string_view title)
        : std::runtime_error{ "игра завершена: " + std::string(title) } {}
};