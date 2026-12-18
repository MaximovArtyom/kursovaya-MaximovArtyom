package minesweeper;

import java.util.TreeMap;

public class PlayerRecords extends TreeMap<String, GameScore> {
    public void updateBest(String gameTitle, GameScore newScore) {
        GameScore current = get(gameTitle);
        if (current == null || newScore.compareTo(current) > 0) {
            put(gameTitle, newScore);
        }
    }
}
