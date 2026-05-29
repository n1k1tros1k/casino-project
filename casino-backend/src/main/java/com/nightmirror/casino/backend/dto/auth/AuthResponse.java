package com.nightmirror.casino.backend.dto.auth;

import io.swagger.v3.oas.annotations.media.Schema;

public class AuthResponse {
    @Schema(description = "JWT access token", example = "eyJhbGciOiJIUzM4NCJ9...")
    private String token;
    @Schema(description = "Время жизни токена в секундах", example = "86400")
    private long expiresIn;
    @Schema(description = "Логин пользователя", example = "player1")
    private String username;
    @Schema(description = "Текущий баланс пользователя", example = "1000")
    private int balance;

    public AuthResponse() {
    }

    public AuthResponse(String token, long expiresIn, String username, int balance) {
        this.token = token;
        this.expiresIn = expiresIn;
        this.username = username;
        this.balance = balance;
    }

    public String getToken() {
        return token;
    }

    public void setToken(String token) {
        this.token = token;
    }

    public long getExpiresIn() {
        return expiresIn;
    }

    public void setExpiresIn(long expiresIn) {
        this.expiresIn = expiresIn;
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
