package com.nightmirror.casino.backend.dto.stats;

import io.swagger.v3.oas.annotations.media.Schema;

public class LeaderboardItemResponse {
    @Schema(description = "Позиция в рейтинге", example = "1")
    private int rank;
    @Schema(description = "Имя пользователя", example = "player1")
    private String username;
    @Schema(description = "Общий профит", example = "250")
    private int totalProfit;
    @Schema(description = "Количество игр", example = "42")
    private int totalGames;
    @Schema(description = "Количество побед", example = "18")
    private int wins;
    @Schema(description = "Винрейт в процентах", example = "42.9")
    private double winRate;

    public int getRank() {
        return rank;
    }

    public void setRank(int rank) {
        this.rank = rank;
    }

    public String getUsername() {
        return username;
    }

    public void setUsername(String username) {
        this.username = username;
    }

    public int getTotalProfit() {
        return totalProfit;
    }

    public void setTotalProfit(int totalProfit) {
        this.totalProfit = totalProfit;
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

    public double getWinRate() {
        return winRate;
    }

    public void setWinRate(double winRate) {
        this.winRate = winRate;
    }
}
