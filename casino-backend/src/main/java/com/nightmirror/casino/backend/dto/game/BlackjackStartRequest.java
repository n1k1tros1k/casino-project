package com.nightmirror.casino.backend.dto.game;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Min;

public class BlackjackStartRequest {
    @Schema(description = "Размер ставки", example = "40")
    @Min(1)
    private int bet;

    public int getBet() {
        return bet;
    }

    public void setBet(int bet) {
        this.bet = bet;
    }
}
