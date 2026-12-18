package minesweeper;

public sealed interface GameResult permits Victory, Defeat, Timeout {
    default String describe() {
        return switch (this) {
            case Victory v -> "Победа! Счёт: " + v.finalScore();
            case Defeat d  -> "Поражение. Открыто клеток: " + d.cellsOpened();
            case Timeout t -> "Время вышло. Осталось секунд: " + t.secondsLeft();
        };
    }
}

record Victory(int finalScore) implements GameResult {}
record Defeat(int cellsOpened) implements GameResult {}
record Timeout(int secondsLeft) implements GameResult {}