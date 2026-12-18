package minesweeper;

public class SpeedBonusPolicy implements ScorePolicy {
    private static final int POINTS_PER_CELL = 10;
    private static final int TIME_BONUS_BASE = 300;

    @Override
    public int calculate(int cells, int secondsElapsed) {
        int timeBonus = Math.max(0, TIME_BONUS_BASE - secondsElapsed);
        return cells * POINTS_PER_CELL + timeBonus;
    }
}
