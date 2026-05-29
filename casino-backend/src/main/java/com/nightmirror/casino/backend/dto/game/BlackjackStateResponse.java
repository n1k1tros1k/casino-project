package com.nightmirror.casino.backend.dto.game;

import io.swagger.v3.oas.annotations.media.Schema;

import java.util.List;

public class BlackjackStateResponse {
    @Schema(description = "Карты игрока")
    private List<CardDto> playerCards;
    @Schema(description = "Карты дилера")
    private List<CardDto> dealerCards;
    @Schema(description = "Сумма очков игрока", example = "18")
    private int playerSum;
    @Schema(description = "Сумма очков дилера", example = "16")
    private int dealerSum;
    @Schema(description = "Завершена ли партия", example = "false")
    private boolean finished;
    @Schema(description = "Текст результата", example = "Вы выиграли!")
    private String resultText;
    @Schema(description = "Размер ставки", example = "40")
    private int bet;
    @Schema(description = "Выплата по раунду", example = "80")
    private int payout;
    @Schema(description = "Прибыль по раунду", example = "40")
    private int profit;
    @Schema(description = "Баланс после действия", example = "1040")
    private int balanceAfter;

    public List<CardDto> getPlayerCards() {
        return playerCards;
    }

    public void setPlayerCards(List<CardDto> playerCards) {
        this.playerCards = playerCards;
    }

    public List<CardDto> getDealerCards() {
        return dealerCards;
    }

    public void setDealerCards(List<CardDto> dealerCards) {
        this.dealerCards = dealerCards;
    }

    public int getPlayerSum() {
        return playerSum;
    }

    public void setPlayerSum(int playerSum) {
        this.playerSum = playerSum;
    }

    public int getDealerSum() {
        return dealerSum;
    }

    public void setDealerSum(int dealerSum) {
        this.dealerSum = dealerSum;
    }

    public boolean isFinished() {
        return finished;
    }

    public void setFinished(boolean finished) {
        this.finished = finished;
    }

    public String getResultText() {
        return resultText;
    }

    public void setResultText(String resultText) {
        this.resultText = resultText;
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
}
