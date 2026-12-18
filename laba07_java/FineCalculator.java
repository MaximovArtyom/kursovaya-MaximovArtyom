package minesweeper;

import java.util.function.Function;

public class FineCalculator {
    private Function<Integer, GameScore> policy;

    public FineCalculator(Function<Integer, GameScore> policy) {
        this.policy = policy;
    }

    public void setPolicy(Function<Integer, GameScore> policy) {
        this.policy = policy;
    }

    public GameScore calculate(int moves) {
        return policy.apply(moves);
    }
}