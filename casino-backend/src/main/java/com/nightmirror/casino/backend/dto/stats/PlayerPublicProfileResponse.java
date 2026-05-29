package com.nightmirror.casino.backend.dto.stats;

import io.swagger.v3.oas.annotations.media.Schema;

public class PlayerPublicProfileResponse {
    @Schema(description = "Имя пользователя", example = "player1")
    private String username;
    @Schema(description = "Текущий баланс", example = "1130")
    private int balance;
    @Schema(description = "Всего игр", example = "25")
    private int totalGames;
    @Schema(description = "Победы", example = "11")
    private int wins;
    @Schema(description = "Поражения", example = "14")
    private int losses;
    @Schema(description = "Суммарный профит", example = "130")
    private int totalProfit;
    @Schema(description = "Максимальный выигрыш", example = "200")
    private int biggestWin;
    @Schema(description = "Максимальный проигрыш", example = "-100")
    private int biggestLoss;
    @Schema(description = "Винрейт в процентах", example = "44.0")
    private double winRate;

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

    public int getTotalGames() {
        return totalGames;
    }

    public void setTotalGames(int totalGames) {
        this.totalGames = totalGames;
    }

    public int getWins() {
        return wins;
    }

    public void setWins(int wins) {
        this.wins = wins;
    }

    public int getLosses() {
        return losses;
    }

    public void setLosses(int losses) {
        this.losses = losses;
    }

    public int getTotalProfit() {
        return totalProfit;
    }

    public void setTotalProfit(int totalProfit) {
        this.totalProfit = totalProfit;
    }

    public int getBiggestWin() {
        return biggestWin;
    }

    public void setBiggestWin(int biggestWin) {
        this.biggestWin = biggestWin;
    }

    public int getBiggestLoss() {
        return biggestLoss;
    }

    public void setBiggestLoss(int biggestLoss) {
        this.biggestLoss = biggestLoss;
    }

    public double getWinRate() {
        return winRate;
    }

    public void setWinRate(double winRate) {
        this.winRate = winRate;
    }
}
