package com.nightmirror.casino.backend.dto.game;

import io.swagger.v3.oas.annotations.media.Schema;

public class ProfileResponse {
    @Schema(description = "Логин пользователя", example = "player1")
    private String username;
    @Schema(description = "Текущий баланс", example = "1000")
    private int balance;

    public ProfileResponse() {
    }

    public ProfileResponse(String username, int balance) {
        this.username = username;
        this.balance = balance;
    }

    public String getUsername() {
        return username;
    }

    public void setUsername(String username) {
        this.username = username;
    }

    public int getBalance() {
        return balance;
    }

    public void setBalance(int balance) {
        this.balance = balance;
    }
}
