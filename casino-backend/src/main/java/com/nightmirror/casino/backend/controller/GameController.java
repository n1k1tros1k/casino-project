package com.nightmirror.casino.backend.controller;

import com.nightmirror.casino.backend.dto.game.BlackjackStartRequest;
import com.nightmirror.casino.backend.dto.game.BlackjackStateResponse;
import com.nightmirror.casino.backend.dto.game.ProfileResponse;
import com.nightmirror.casino.backend.dto.game.RouletteSpinRequest;
import com.nightmirror.casino.backend.dto.game.RouletteSpinResponse;
import com.nightmirror.casino.backend.service.GameService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.security.core.Authentication;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

@RestController
@RequestMapping("/api")
@Tag(name = "Игры", description = "Профиль игрока и игровые действия")
public class GameController {
    private final GameService gameService;

    public GameController(GameService gameService) {
        this.gameService = gameService;
    }

    @GetMapping("/profile")
    @Operation(summary = "Профиль", description = "Возвращает текущий баланс и логин пользователя.")
    public ProfileResponse profile(Authentication authentication) {
        return gameService.profile(authentication);
    }

    @PostMapping("/games/roulette/spin")
    @Operation(summary = "Рулетка", description = "Проводит один спин рулетки и возвращает результат.")
    public RouletteSpinResponse spin(Authentication authentication, @Valid @RequestBody RouletteSpinRequest request) {
        return gameService.spinRoulette(authentication, request.getBet(), request.getColor());
    }

    @PostMapping("/games/blackjack/start")
    @Operation(summary = "Blackjack: старт", description = "Начинает новую партию blackjack.")
    public BlackjackStateResponse start(Authentication authentication, @Valid @RequestBody BlackjackStartRequest request) {
        return gameService.startBlackjack(authentication, request.getBet());
    }

    @PostMapping("/games/blackjack/hit")
    @Operation(summary = "Blackjack: взять карту", description = "Добавляет карту игроку.")
    public BlackjackStateResponse hit(Authentication authentication) {
        return gameService.hitBlackjack(authentication);
    }

    @PostMapping("/games/blackjack/stand")
    @Operation(summary = "Blackjack: остановиться", description = "Завершает ход игрока и доигрывает дилера.")
    public BlackjackStateResponse stand(Authentication authentication) {
        return gameService.standBlackjack(authentication);
    }

    @PostMapping("/games/blackjack/reset")
    @Operation(summary = "Blackjack: сброс", description = "Сбрасывает текущую незавершенную сессию blackjack.")
    public void reset(Authentication authentication) {
        gameService.resetBlackjack(authentication);
    }
}
