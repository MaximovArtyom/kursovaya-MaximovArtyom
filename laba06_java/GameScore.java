package minesweeper;

import java.util.Objects;

public final class GameScore implements Comparable<GameScore> {
    private final long points;

    public GameScore(long points) {
        if (points < 0) {
            throw new IllegalArgumentException("Очки не могут быть отрицательными: " + points);
        }
        this.points = points;
    }

    public static GameScore zero() {
        return new GameScore(0);
    }

    public long getPoints() {
        return points;
    }

    public GameScore plus(GameScore other) {
        return new GameScore(this.points + other.points);
    }

    public GameScore times(int multiplier) {
        return new GameScore(this.points * multiplier);
    }

    public GameScore addTo(GameScore other) {
        return new GameScore(this.points + other.points);
    }

    @Override
    public int compareTo(GameScore other) {
        return Long.compare(this.points, other.points);
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (!(o instanceof GameScore that)) return false;
        return points == that.points;
    }

    @Override
    public int hashCode() {
        return Long.hashCode(points);
    }

    // Аналог operator<< (вывод в поток)
    @Override
    public String toString() {
        return points + " очков";
    }
}