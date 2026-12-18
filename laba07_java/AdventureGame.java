package minesweeper;
import java.util.Objects;
public final class AdventureGame extends BaseGame implements Scorable {
    private int level;
    private int timeLimit;
    private int timeRemaining;
    private int score = 0;
    private int openedCells = 0;
    private ScorePolicy policy;

    public AdventureGame(Field field, int level, int timeLimit, ScorePolicy policy) {
        super( field, "Adventure");
        this.level = level;
        this.timeLimit = timeLimit;
        this.timeRemaining = timeLimit;
        this.policy = policy;
        System.out.println("[AdventureGame ctor] уровень " + level + ", лимит: " + timeLimit + " ходов");
    }

    public AdventureGame(Field field, int level, int timeLimit) {
        this(field, level, timeLimit, null);
    }

    public AdventureGame(AdventureGame other) {
        super(other);
        this.level = other.level;
        this.timeLimit = other.timeLimit;
        this.timeRemaining = other.timeRemaining;
        this.score = other.score;
        this.openedCells = other.openedCells;
        this.field = new Field(other.field.getRows(), other.field.getCols(),
                other.field.getMineCount());
        if (other.policy != null) {
            this.policy = new SpeedBonusPolicy();
        }
        System.out.println("[AdventureGame copy ctor] (глубокая копия)");
    }

    @Override
    public int getScore() {
        return score;
    }

    @Override
    public void addScore(int points) {
        if (points < 0) {
            throw new NegativeScoreException(getTitle());
        }
        score += points;
    }

    public void setScorePolicy(ScorePolicy policy) {
        this.policy = policy;
        System.out.println("[AdventureGame] Политика начисления очков изменена");
    }

    public void finishGame(int secondsElapsed) {
        if (policy == null) {
            System.out.println("[AdventureGame] Политика не задана, финальный счёт не рассчитан");
            return;
        }

        int finalScore = policy.calculate(openedCells, secondsElapsed);
        score += finalScore;

        System.out.println("[AdventureGame] Игра завершена. Открыто клеток: " + openedCells + ", затрачено секунд: " + secondsElapsed + ", начислено по политике: " + finalScore + ", итоговый счёт: " + score);
    }

    @Override
    public void start() {
        System.out.println("[AdventureGame] Начало уровня " + level
                + ", у вас " + timeLimit + " ходов");
        field.placeMines();
        field.calculateNeighborMines();
        gameOver = false;
        victory = false;
        timeRemaining = timeLimit;
        score = 0;
        openedCells = 0;
    }

    @Override
    public void makeMove(int row, int col, boolean setFlag) {
        if (gameOver) {
            System.out.println("[AdventureGame] Ошибка: игра уже завершена");
            return;
        }

        timeRemaining--;
        if (timeRemaining <= 0) {
            gameOver = true;
            victory = false;
            System.out.println("[AdventureGame] Время вышло! Поражение!");
            return;
        }

        if (setFlag) {
            field.flagCell(row, col);
        } else {
            field.openCell(row, col);
            if (field.getCell(row, col).hasMine()) {
                gameOver = true;
                victory = false;
                System.out.println("[AdventureGame] Поражение! Подорвались на мине!");
                return;
            }
            openedCells++;
        }

        checkVictory();
    }

    @Override
    public boolean checkVictory() {
        return victory;
    }

    @Override
    public String describe() {
        return header() + ", уровень " + level + ", лимит: " + timeLimit + " ходов" + ", осталось: " + timeRemaining + " ходов" + ", счёт: " + score;
    }

    @Override
    public BaseGame clone() {
        return new AdventureGame(this);
    }

    // Геттеры
    public int getLevel() { return level; }
    public int getTimeLimit() { return timeLimit; }
    public int getTimeRemaining() { return timeRemaining; }
    public int getOpenedCells() { return openedCells; }
    public boolean isTimeExpired() { return timeRemaining <= 0; }
}