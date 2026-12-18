package minesweeper;

import java.util.ArrayList;
import java.util.List;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== Lab 6: static polymorphism (Minesweeper) ===\n");

        System.out.println("--- 1. GameScore: methods ---");
        GameScore bonus = new GameScore(100);
        GameScore deposit = new GameScore(50);

        GameScore total = deposit.plus(bonus);
        total = total.plus(new GameScore(150));

        System.out.println("bonus = " + bonus);
        System.out.println("deposit = " + deposit);
        System.out.println("total = deposit + bonus = " + total);

        System.out.println("deposit < bonus: " + (deposit.compareTo(bonus) < 0));
        System.out.println("bonus == GameScore{100}: " + bonus.equals(new GameScore(100)));

        System.out.println("bonus * 3 = " + bonus.times(3));
        System.out.println("3 * bonus = " + bonus.times(3));
        System.out.println();

        System.out.println("--- 2. LevelCatalog: generic class + Find overloads ---");
        LevelCatalog<AdventureGame> adventureLevels = new LevelCatalog<>("Adventure");
        adventureLevels.add(new AdventureGame(new Field(5, 5, 2), 1, 10));

        LevelCatalog<ClassicGame> classicLevels = new LevelCatalog<>("Classic");
        classicLevels.add(new ClassicGame(new Field(9, 9, 10), 0));

        System.out.println("adventureLevels.size() = " + adventureLevels.size());
        System.out.println("classicLevels.size() = " + classicLevels.size());
        System.out.println("adventureLevels.countAvailable() = "
                + adventureLevels.countAvailable());

        AdventureGame byTitle = adventureLevels.find("Adventure");
        if (byTitle != null) {
            System.out.println("Find by title: " + byTitle.describe());
        }

        int level1Number = adventureLevels.get(0).getGameCount();
        AdventureGame byNumber = adventureLevels.find(level1Number);
        if (byNumber != null) {
            System.out.println("Find by number " + level1Number + ": "
                    + byNumber.describe());
        }
        System.out.println();

        System.out.println("--- 3. TakeAll + toString() (BaseGame) ---");
        LevelCatalog<BaseGame> allGames = new LevelCatalog<>("All games");
        allGames.takeAll(adventureLevels);
        allGames.takeAll(classicLevels);

        System.out.println("allGames.size() = " + allGames.size());
        System.out.println("adventureLevels.size() = " + adventureLevels.size());
        System.out.println("classicLevels.size() = " + classicLevels.size());
        System.out.println("allGames.countAvailable() = " + allGames.countAvailable());

        for (int i = 0; i < allGames.size(); i++) {
            System.out.println("allGames[" + i + "] = " + allGames.get(i));
        }

        BaseGame found = allGames.find("Adventure");
        if (found != null) {
            System.out.println("Find Adventure: " + found.describe());
        }
        System.out.println();

        System.out.println("--- 4. Percent: generic method + constraint ---");
        int totalGames = allGames.size();
        int completedGames = allGames.countCompleted();

        System.out.println("Percent(completedGames, totalGames) = "
                + GameStatistics.percentCompleted(completedGames, totalGames) + "%");
        System.out.println("Percent(1.5, 6.0) = "
                + GameStatistics.percentCompleted(1.5, 6.0) + "%");

        System.out.println("adventureLevels.percentCompleted(2, 8) = "
                + adventureLevels.percentCompleted(2, 8) + "%");

        // Вызов с недопустимым типом (не скомпилируется благодаря ограничению extends Number):
        // GameStatistics.percentCompleted("3", "12");

        System.out.println("\n=== End of program ===");
    }
}