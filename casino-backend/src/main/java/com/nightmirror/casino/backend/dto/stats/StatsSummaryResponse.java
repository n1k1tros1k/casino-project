package com.nightmirror.casino.backend.dto.stats;

import io.swagger.v3.oas.annotations.media.Schema;

public class StatsSummaryResponse {
    @Schema(description = "Всего игр", example = "12")
    private int totalGames;
    @Schema(description = "Количество побед", example = "5")
    private int wins;
    @Schema(description = "Количество поражений", example = "7")
    private int losses;
    @Schema(description = "Сумма всех ставок", example = "920")
    private int totalBet;
    @Schema(description = "Сумма всех выплат", example = "860")
    private int totalPayout;
    @Schema(description = "Суммарная прибыль", example = "-60")
    private int totalProfit;
    @Schema(description = "Максимальный плюс за раунд", example = "120")
    private int biggestWin;
    @Schema(description = "Максимальный минус за раунд", example = "-100")
    private int biggestLoss;
    @Schema(description = "Винрейт в процентах", example = "41.7")
    private double winRate;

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

    public int getTotalBet() {
        return totalBet;
    }

    public void setTotalBet(int totalBet) {
        this.totalBet = totalBet;
    }

    public int getTotalPayout() {
        return totalPayout;
    }

    public void setTotalPayout(int totalPayout) {
        this.totalPayout = totalPayout;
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
