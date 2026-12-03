package minesweeper;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== ЛР №5: Полиморфизм, Стратегии и Исключения (Java) ===\n");

        // 1. Полиморфный массив
        List<BaseGame> games = new ArrayList<>();
        games.add(new ClassicGame(new Field(9, 9, 10), 0));

        AdventureGame adventure = new AdventureGame(
                new Field(5, 5, 2), 1, 10, new SpeedBonusPolicy());
        games.add(adventure);

        // 2. Работа через интерфейс и instanceof
        System.out.println("--- Демонстрация интерфейса и instanceof ---");
        for (BaseGame game : games) {
            System.out.println("\nИгра: " + game.getTitle());
            System.out.println("Тип (раннее связывание): " + game.getKind());
            System.out.println("Описание (позднее связывание): " + game.describe());

            if (game instanceof Scorable scorable) {
                System.out.println("  -> Игра поддерживает систему очков.");

                try {
                    awardBonus(scorable, 50);

                    System.out.println("  [Стратегия] Завершаем игру (120 секунд)...");
                    if (scorable instanceof AdventureGame advGame) {
                        advGame.finishGame(120);
                    }

                    System.out.println("  [Провокация] Пытаемся начислить -100 очков...");
                    awardBonus(scorable, -100);

                } catch (NegativeScoreException e) {
                    System.err.println("  [ПЕРЕХВАЧЕНО ИСКЛЮЧЕНИЕ] " + e.getMessage());
                }
            } else {
                System.out.println("  -> Эта игра не умеет начислять очки (нет интерфейса Scorable).");
            }
        }

        // 3. Смена политики
        System.out.println("\n--- Смена политики (Динамическое конфигурирование) ---");
        adventure.setScorePolicy(new ComboPolicy());
        System.out.println("Игра Adventure сменила политику на ComboPolicy.");
        adventure.addScore(0);
        adventure.finishGame(60);
        System.out.println("Новый счёт по ComboPolicy: " + adventure.getScore());

        // 4. Comparable
        System.out.println("\n--- Comparable: сортировка игр по счёту ---");
        List<BaseGame> sortableGames = new ArrayList<>();
        sortableGames.add(new ClassicGame(new Field(9, 9, 10), 0));

        AdventureGame game1 = new AdventureGame(new Field(5, 5, 2), 1, 10, new SpeedBonusPolicy());
        game1.addScore(300);
        sortableGames.add(game1);

        AdventureGame game2 = new AdventureGame(new Field(5, 5, 2), 2, 10, new SpeedBonusPolicy());
        game2.addScore(100);
        sortableGames.add(game2);

        System.out.println("До сортировки:");
        for (BaseGame g : sortableGames) {
            System.out.println("  " + g.getTitle() + " — счёт: " +
                    (g instanceof Scorable s ? s.getScore() : "нет очков"));
        }

        Collections.sort(sortableGames);

        System.out.println("После сортировки (по возрастанию счёта):");
        for (BaseGame g : sortableGames) {
            System.out.println("  " + g.getTitle() + " — счёт: " + (g instanceof Scorable s ? s.getScore() : "нет очков"));
        }
    }

    private static void awardBonus(Scorable game, int bonus) {
        System.out.println("  [Система] Начисляем бонус " + bonus + "...");
        game.addScore(bonus);
        System.out.println("  [Система] Текущий счёт: " + game.getScore());
    }
}