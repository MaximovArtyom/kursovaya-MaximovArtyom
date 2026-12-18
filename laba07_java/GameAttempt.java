package minesweeper;

public record GameAttempt(
        String gameTitle,
        int movesCount,
        GameScore finalScore,
        boolean completed
) {}