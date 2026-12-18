package minesweeper;

import java.util.*;
import java.util.stream.Collectors;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== Lab 7: containers, algorithms and lambdas (Minesweeper, Java) ===\n");
        System.out.println("--- 1. Array and span-like operations ---");
        final List<GameScore> difficultyMultipliers = List.of(
                new GameScore(1),   // Easy
                new GameScore(2),   // Medium
                new GameScore(3)    // Hard
        );
        System.out.println("Easy multiplier   = " + difficultyMultipliers.get(0));
        System.out.println("Medium multiplier = " + difficultyMultipliers.get(1));
        System.out.println("Hard multiplier   = " + difficultyMultipliers.get(2));
        System.out.println("Sum(multipliers)  = " + sum(difficultyMultipliers));

        final List<GameScore> scores = List.of(
                new GameScore(100), new GameScore(200), new GameScore(300)
        );
        System.out.println("Sum(scores)       = " + sum(scores));
        System.out.println();

        System.out.println("--- 2. List<BaseGame> ---");
        List<BaseGame> games = new ArrayList<>();
        games.add(new AdventureGame(new Field(5, 5, 2), 1, 10));
        games.add(new AdventureGame(new Field(9, 9, 10), 2, 15));
        games.add(new ClassicGame(new Field(16, 16, 40), 0));

        System.out.println("games.size() = " + games.size());
        System.out.println("Games through BaseGame:");
        games.forEach(game -> System.out.println("  " + game));  // toString() → describe()
        System.out.println();

        System.out.println("--- 3. LinkedList: player attempt history ---");
        LinkedList<GameAttempt> myAttempts = new LinkedList<>(List.of(
                new GameAttempt("Adventure Level 1", 12, new GameScore(230), true),
                new GameAttempt("Classic 9x9",       45, new GameScore(180), false),
                new GameAttempt("Adventure Level 2",  8, new GameScore( 90), false),
                new GameAttempt("Classic 16x16",     30, new GameScore(310), true),
                new GameAttempt("Adventure Level 1", 15, new GameScore(200), false)  // дубль, хуже первого
        ));
        System.out.println("Всего попыток: " + myAttempts.size());
        Optional<GameAttempt> dup = myAttempts.stream()
                .filter(a -> a.gameTitle().equals("Adventure Level 1") && a.finalScore().getPoints() == 200)
                .findFirst();
        if (dup.isPresent()) {
            myAttempts.remove(dup.get());
            System.out.println("Дубль удалён, осталось: " + myAttempts.size());
        }
        myAttempts.sort(Comparator.comparingLong(
                (GameAttempt a) -> a.finalScore().getPoints()).reversed());

        System.out.println("Попытки после сортировки:");
        myAttempts.forEach(a -> System.out.println("  " + a.gameTitle() + ": " + a.finalScore()));
        List<GameAttempt> completedFromList = myAttempts.stream()
                .filter(GameAttempt::completed)
                .toList();
        System.out.println("Завершённых (из списка): " + completedFromList.size());

        System.out.print("Незавершённые игры: ");
        myAttempts.stream().filter(a -> !a.completed()).map(GameAttempt::gameTitle).forEach(title -> System.out.print(title + " "));
        System.out.println();
        System.out.println();

        System.out.println("--- 4. TreeMap: player records (one player) ---");
        PlayerRecords myRecords = new PlayerRecords();
        myRecords.put("Adventure Level 1", new GameScore(230));
        myRecords.put("Adventure Level 2", new GameScore(180));
        myRecords.put("Classic 9x9", new GameScore(150));
        myRecords.updateBest("Adventure Level 1", new GameScore(250));  // улучшил

        System.out.println("Adventure Level 1 = " + myRecords.get("Adventure Level 1"));
        System.out.println("Classic 16x16     = " + myRecords.get("Classic 16x16"));  // null
        System.out.println("Has Classic 16x16 = " + myRecords.containsKey("Classic 16x16"));

        System.out.println("\nAll records (sorted by game name):");
        myRecords.forEach((title, score) -> System.out.println("  " + title + ": " + score));
        System.out.println();

        System.out.println("--- 5. Stream API: algorithms ---");
        List<GameAttempt> attempts = new ArrayList<>(List.of(
                new GameAttempt("Adventure Level 1", 12, new GameScore(230), true),
                new GameAttempt("Classic 9x9",       45, new GameScore(180), false),
                new GameAttempt("Adventure Level 2",  8, new GameScore( 90), false),
                new GameAttempt("Classic 16x16",     30, new GameScore(310), true)
        ));

        System.out.println("attempts.size() = " + attempts.size());

        attempts.sort(Comparator.comparingLong((GameAttempt a) -> a.finalScore().getPoints()).reversed());
        System.out.println("Sorted by score (desc):");
        attempts.forEach(a -> System.out.println("  " + a.gameTitle() + ": " + a.finalScore()));

        Optional<GameAttempt> found = attempts.stream()
                .filter(a -> a.finalScore().getPoints() > 200)
                .findFirst();
        found.ifPresent(a -> System.out.println("First with score > 200: " + a.gameTitle()));

        GameAttempt best = Collections.max(attempts,
                Comparator.comparingLong(a -> a.finalScore().getPoints()));
        System.out.println("Best attempt: " + best.gameTitle() + " with " + best.finalScore());

        List<GameAttempt> completed = attempts.stream()
                .filter(GameAttempt::completed)
                .collect(Collectors.toList());
        System.out.println("Completed attempts: " + completed.size());

        System.out.print("Incomplete game titles: ");
        attempts.stream()
                .filter(a -> !a.completed())
                .map(GameAttempt::gameTitle)
                .forEach(title -> System.out.print(title + " "));
        System.out.println();

        attempts.removeIf(GameAttempt::completed);
        System.out.println("attempts.size() after removal = " + attempts.size());
        System.out.println();

        System.out.println("--- 6. Sealed interface: game results ---");
        List<GameResult> results = List.of(
                new Victory(230),
                new Defeat(5),
                new Timeout(0),
                new Victory(180)
        );

        results.forEach(r -> System.out.println(r.describe()));

        int totalScore = results.stream()
                .mapToInt(r -> switch (r) {
                    case Victory v -> v.finalScore();
                    case Defeat d  -> d.cellsOpened();
                    case Timeout t -> 0;
                })
                .sum();
        System.out.println("Total score = " + totalScore);

        GameResult changing = new Victory(100);
        System.out.println("Before: " + changing.describe());
        changing = new Defeat(10);
        System.out.println("After:  " + changing.describe());
        System.out.println();

        System.out.println("--- 7. Lambda captures ---");
        int threshold = 150;

        long countAboveThreshold = attempts.stream()
                .filter(a -> a.finalScore().getPoints() > threshold)
                .count();
        System.out.println("threshold = " + threshold);
        System.out.println("Count above threshold: " + countAboveThreshold);

        GameSession session = new GameSession();
        session.addAttempt(new GameAttempt("Adventure Level 1", 12, new GameScore(230), true));
        session.addAttempt(new GameAttempt("Classic 9x9",        2, new GameScore(180), false));
        session.addAttempt(new GameAttempt("Adventure Level 2",  8, new GameScore( 90), false));

        System.out.println("CountPenalized (grace=" + session.getGraceMoves() + "): "
                + session.countPenalized());
        System.out.println();

        System.out.println("--- 8. Function<Integer, GameScore> ---");
        FineCalculator calculator = new FineCalculator(moves -> new GameScore(10 * moves));
        System.out.println("linear policy (12 moves):   " + calculator.calculate(12));

        calculator.setPolicy(moves -> {
            GameScore capped = new GameScore(5 * moves);
            GameScore limit = new GameScore(100);
            return capped.compareTo(limit) > 0 ? limit : capped;
        });
        System.out.println("capped policy (12 moves):   " + calculator.calculate(12));
        System.out.println("capped policy (40 moves):   " + calculator.calculate(40));

        SpeedBonusPolicy speedPolicy = new SpeedBonusPolicy();
        System.out.println("SpeedBonusPolicy(5 cells, 120 sec): "
                + speedPolicy.calculate(5, 120) + " очков");
        System.out.println();

        System.out.println("--- 9. Generic method ---");
        printAll(difficultyMultipliers);
        printAll(myAttempts);
        printAll(scores);
        printAll(myRecords.keySet());

        System.out.println("\n=== End of program ===");
    }

    private static GameScore sum(GameScore[] array) {
        GameScore total = new GameScore(0);
        for (GameScore s : array) {
            total = total.plus(s);
        }
        return total;
    }

    private static GameScore sum(List<GameScore> list) {
        GameScore total = new GameScore(0);
        for (GameScore s : list) {
            total = total.plus(s);
        }
        return total;
    }

    private static <T> void printAll(Collection<T> collection) {
        collection.forEach(element -> System.out.print(element + "; "));
        System.out.println();
    }
}