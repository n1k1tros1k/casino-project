package com.nightmirror.casino.backend.controller;

import com.nightmirror.casino.backend.dto.stats.HistoryItemResponse;
import com.nightmirror.casino.backend.dto.stats.LeaderboardItemResponse;
import com.nightmirror.casino.backend.dto.stats.PlayerPublicProfileResponse;
import com.nightmirror.casino.backend.dto.stats.StatsSummaryResponse;
import com.nightmirror.casino.backend.service.StatsService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import org.springframework.security.core.Authentication;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

@RestController
@RequestMapping("/api/stats")
@Tag(name = "Статистика", description = "Сводка и история игр пользователя")
public class StatsController {
    private final StatsService statsService;

    public StatsController(StatsService statsService) {
        this.statsService = statsService;
    }

    @GetMapping("/summary")
    @Operation(summary = "Сводка", description = "Возвращает агрегированную статистику по играм текущего пользователя.")
    public StatsSummaryResponse summary(Authentication authentication) {
        return statsService.summary(authentication);
    }

    @GetMapping("/global")
    @Operation(summary = "Глобальная сводка", description = "Возвращает агрегированную статистику по всем игрокам.")
    public StatsSummaryResponse globalSummary() {
        return statsService.globalSummary();
    }

    @GetMapping("/leaderboard")
    @Operation(summary = "Топ игроков", description = "Возвращает рейтинг игроков по суммарному профиту.")
    public List<LeaderboardItemResponse> leaderboard(
        @Parameter(description = "Размер топа", example = "20")
        @RequestParam(defaultValue = "20") int limit
    ) {
        return statsService.leaderboard(limit);
    }

    @GetMapping("/player/{username}")
    @Operation(summary = "Публичный профиль игрока", description = "Возвращает профиль и статистику выбранного игрока.")
    public PlayerPublicProfileResponse playerProfile(@PathVariable String username) {
        return statsService.playerProfile(username);
    }

    @GetMapping("/player/{username}/history")
    @Operation(summary = "История игр игрока", description = "Возвращает последние игры выбранного игрока.")
    public List<HistoryItemResponse> playerHistory(
        @PathVariable String username,
        @Parameter(description = "Количество записей", example = "25")
        @RequestParam(defaultValue = "25") int limit
    ) {
        return statsService.playerHistory(username, limit);
    }

    @GetMapping("/history")
    @Operation(summary = "История", description = "Возвращает последние записи истории игр текущего пользователя.")
    public List<HistoryItemResponse> history(
        Authentication authentication,
        @Parameter(description = "Количество записей", example = "25")
        @RequestParam(defaultValue = "25") int limit
    ) {
        return statsService.history(authentication, limit);
    }
}
