package com.nightmirror.casino.backend.dto.game;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;

public class RouletteSpinRequest {
    @Schema(description = "Размер ставки", example = "50")
    @Min(1)
    private int bet;

    @Schema(description = "Цвет ставки: red, black, green", example = "red")
    @NotBlank
    private String color;

    public int getBet() {
        return bet;
    }

    public void setBet(int bet) {
        this.bet = bet;
    }

    public String getColor() {
        return color;
    }

    public void setColor(String color) {
        this.color = color;
    }
}
