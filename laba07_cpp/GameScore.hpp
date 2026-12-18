#pragma once
#include <ostream>

class GameScore {
private:
    long long m_points{ 0 };

public:
    GameScore() = default;
    explicit GameScore(long long points) : m_points{ points } {}

    GameScore& operator+=(GameScore other) {
        m_points += other.m_points;
        return *this;
    }

    friend GameScore operator+(GameScore left, GameScore right) {
        left += right;
        return left;
    }

    friend GameScore operator*(GameScore score, int multiplier) {
        score.m_points *= multiplier;
        return score;
    }

    friend GameScore operator*(int multiplier, GameScore score) {
        return score * multiplier;
    }

    auto operator<=>(const GameScore&) const = default;

    friend std::ostream& operator<<(std::ostream& out, GameScore score) {
        return out << score.m_points << " очков";
    }

    long long GetPoints() const { return m_points; }
    
};