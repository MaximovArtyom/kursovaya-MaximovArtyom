package minesweeper;

import java.util.ArrayList;
import java.util.List;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== ЛР №5: Полиморфизм, Стратегии и Исключения (Java) ===\n");
        List<BaseGame> games = new ArrayList<>();
        games.add(new ClassicGame(new Field(9, 9, 10), 0));
        AdventureGame adventure = new AdventureGame(
                new Field(5, 5, 2), 1, 10, new SpeedBonusPolicy());
        games.add(adventure);

        for (BaseGame game : games) {
            System.out.println("\n--- Анализ игры ---");
            System.out.println("Тип игры (раннее связывание): " + game.getKind());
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
                } catch (Exception e) {
                    System.err.println("  [НЕИЗВЕСТНАЯ ОШИБКА] " + e.getMessage());
                }
            } else {
                System.out.println("  -> Эта игра не умеет начислять очки (нет интерфейса Scorable).");
            }
        }

        System.out.println("\n=== Конец программы ===");
    }

    private static void awardBonus(Scorable game, int bonus) {
        System.out.println("  [Система] Начисляем бонус " + bonus + "...");
        game.addScore(bonus);
        System.out.println("  [Система] Текущий счёт: " + game.getScore());
    }
}