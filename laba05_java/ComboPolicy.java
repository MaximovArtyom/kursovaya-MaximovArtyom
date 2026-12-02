package minesweeper;

public class ComboPolicy implements ScorePolicy {
    private static final int COMBO_MULTIPLIER = 5;
    private static final int MAX_SCORE = 1000;

    @Override
    public int calculate(int cells, int secondsElapsed) {
        int score = cells * cells * COMBO_MULTIPLIER;
        return Math.min(score, MAX_SCORE);
    }
}

