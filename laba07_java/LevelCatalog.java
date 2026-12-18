package minesweeper;

import java.util.ArrayList;
import java.util.List;

public class LevelCatalog<T extends BaseGame> {
    private final String name;
    private final List<T> levels = new ArrayList<>();

    public LevelCatalog(String name) {
        this.name = name;
    }

    public void add(T level) {
        levels.add(level);
    }

    public int size() {
        return levels.size();
    }

    public T get(int index) {
        return levels.get(index);
    }

    public T find(String title) {
        for (T level : levels) {
            if (level.getTitle().equals(title)) {
                return level;
            }
        }
        return null;
    }

    public T find(int gameNumber) {
        for (T level : levels) {
            if (level.getGameCount() == gameNumber) {
                return level;
            }
        }
        return null;
    }

    public int countCompleted() {
        int count = 0;
        for (T level : levels) {
            if (level.isVictory()) {
                count++;
            }
        }
        return count;
    }

    public int countAvailable() {
        int count = 0;
        for (T level : levels) {
            if (!level.isGameOver()) {
                count++;
            }
        }
        return count;
    }

    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(levels);
        levels.clear();
        return released;
    }

    public <U extends T> void takeAll(LevelCatalog<U> other) {
        levels.addAll(other.releaseAll());
    }

    public <N extends Number> double percentCompleted(N completed, N total) {
        double totalValue = total.doubleValue();
        if (totalValue == 0) {
            throw new IllegalArgumentException("Всего уровней не может быть 0");
        }
        return 100.0 * completed.doubleValue() / totalValue;
    }

    public String getName() {
        return name;
    }

    @Override
    public String toString() {
        return name + " (" + levels.size() + " уровней)";
    }
}