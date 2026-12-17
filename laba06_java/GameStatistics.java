package minesweeper;

public final class GameStatistics {
    private GameStatistics() {}

    public static <T extends Number> double percentCompleted(T completed, T total) {
        double totalValue = total.doubleValue();
        if (totalValue == 0) {
            throw new IllegalArgumentException("Всего игр не может быть 0");
        }
        return 100.0 * completed.doubleValue() / totalValue;
    }
}