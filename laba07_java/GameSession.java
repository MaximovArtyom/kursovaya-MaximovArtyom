package minesweeper;

import java.util.ArrayList;
import java.util.List;

public class GameSession {
    private final int graceMoves = 3;
    private final List<GameAttempt> attempts = new ArrayList<>();

    public void addAttempt(GameAttempt attempt) {
        attempts.add(attempt);
    }

    public long countPenalized() {
        return attempts.stream()
                .filter(a -> a.movesCount() > graceMoves)
                .count();
    }

    public long countAbove(int threshold) {
        return attempts.stream()
                .filter(a -> a.finalScore().getPoints() > threshold)
                .count();
    }

    public List<GameAttempt> getAttempts() {
        return attempts;
    }

    public int getGraceMoves() {
        return graceMoves;
    }
}