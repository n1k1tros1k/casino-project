package com.nightmirror.casino.backend.dto.game;

import io.swagger.v3.oas.annotations.media.Schema;

public class CardDto {
    @Schema(description = "Масть карты: 0=♦, 1=♥, 2=♠, 3=♣", example = "2")
    private int suit;
    @Schema(description = "Очки карты", example = "10")
    private int value;
    @Schema(description = "Номинал карты", example = "K")
    private String face;

    public CardDto() {
    }

    public CardDto(int suit, int value, String face) {
        this.suit = suit;
        this.value = value;
        this.face = face;
    }

    public int getSuit() {
        return suit;
    }

    public void setSuit(int suit) {
        this.suit = suit;
    }

    public int getValue() {
        return value;
    }

    public void setValue(int value) {
        this.value = value;
    }

    public String getFace() {
        return face;
    }

    public void setFace(String face) {
        this.face = face;
    }
}
