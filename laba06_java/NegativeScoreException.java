package minesweeper;

import javax.security.auth.login.LoginException;

public class NegativeScoreException extends RuntimeException {
    public NegativeScoreException(String title) {
        super("отрицательные очки в игре: " + title);
    }
}
