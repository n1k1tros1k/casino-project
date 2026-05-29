package com.nightmirror.casino.backend.dto.stats;

import io.swagger.v3.oas.annotations.media.Schema;

import java.time.Instant;

public class HistoryItemResponse {
    @Schema(description = "Тип игры", example = "Roulette")
    private String gameType;
    @Schema(description = "Ставка", example = "50")
    private int bet;
    @Schema(description = "Выплата", example = "0")
    private int payout;
    @Schema(description = "Прибыль", example = "-50")
    private int profit;
    @Schema(description = "Баланс после раунда", example = "950")
    private int balanceAfter;
    @Schema(description = "Время записи", example = "2026-03-11T14:20:15.102Z")
    private Instant createdAt;

    public String getGameType() {
        return gameType;
    }

    public void setGameType(String gameType) {
        this.gameType = gameType;
    }

    public int getBet() {
        return bet;
    }

    public void setBet(int bet) {
        this.bet = bet;
    }

    public int getPayout() {
        return payout;
    }

    public void setPayout(int payout) {
        this.payout = payout;
    }

    public int getProfit() {
        return profit;
    }

    public void setProfit(int profit) {
        this.profit = profit;
    }

    public int getBalanceAfter() {
        return balanceAfter;
    }

    public void setBalanceAfter(int balanceAfter) {
        this.balanceAfter = balanceAfter;
    }

    public Instant getCreatedAt() {
        return createdAt;
    }

    public void setCreatedAt(Instant createdAt) {
        this.createdAt = createdAt;
    }
}
