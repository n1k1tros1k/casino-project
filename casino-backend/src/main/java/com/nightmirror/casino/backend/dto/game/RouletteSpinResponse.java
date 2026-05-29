package com.nightmirror.casino.backend.dto.game;

import io.swagger.v3.oas.annotations.media.Schema;

public class RouletteSpinResponse {
    @Schema(description = "Цвет, выпавший на рулетке", example = "black")
    private String resultColor;
    @Schema(description = "Признак выигрыша", example = "false")
    private boolean win;
    @Schema(description = "Размер ставки", example = "50")
    private int bet;
    @Schema(description = "Выплата по раунду", example = "0")
    private int payout;
    @Schema(description = "Прибыль по раунду", example = "-50")
    private int profit;
    @Schema(description = "Баланс после раунда", example = "950")
    private int balanceAfter;
    @Schema(description = "Текст результата", example = "Вы проиграли!")
    private String message;

    public String getResultColor() {
        return resultColor;
    }

    public void setResultColor(String resultColor) {
        this.resultColor = resultColor;
    }

    public boolean isWin() {
        return win;
    }

    public void setWin(boolean win) {
        this.win = win;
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

    public String getMessage() {
        return message;
    }

    public void setMessage(String message) {
        this.message = message;
    }
}
