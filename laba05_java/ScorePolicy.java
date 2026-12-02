package minesweeper;

public interface ScorePolicy {
    int calculate(int openedCells, int secondsElapsed);
}
