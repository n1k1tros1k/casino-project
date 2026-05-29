package com.nightmirror.casino.backend.service;

import com.nightmirror.casino.backend.dto.stats.HistoryItemResponse;
import com.nightmirror.casino.backend.dto.stats.LeaderboardItemResponse;
import com.nightmirror.casino.backend.dto.stats.PlayerPublicProfileResponse;
import com.nightmirror.casino.backend.dto.stats.StatsSummaryResponse;
import com.nightmirror.casino.backend.entity.GameHistory;
import com.nightmirror.casino.backend.entity.UserAccount;
import com.nightmirror.casino.backend.exception.ApiException;
import com.nightmirror.casino.backend.repository.GameHistoryRepository;
import com.nightmirror.casino.backend.repository.UserAccountRepository;
import org.springframework.security.core.Authentication;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

@Service
public class StatsService {
    private final UserAccountRepository userAccountRepository;
    private final GameHistoryRepository gameHistoryRepository;

    public StatsService(UserAccountRepository userAccountRepository, GameHistoryRepository gameHistoryRepository) {
        this.userAccountRepository = userAccountRepository;
        this.gameHistoryRepository = gameHistoryRepository;
    }

    @Transactional(readOnly = true)
    public StatsSummaryResponse summary(Authentication authentication) {
        UserAccount user = findUser(authentication);
        List<GameHistory> rows = gameHistoryRepository.findByUserOrderByIdDesc(user);
        return calculateSummary(rows);
    }

    @Transactional(readOnly = true)
    public StatsSummaryResponse globalSummary() {
        List<GameHistory> rows = gameHistoryRepository.findAll();
        return calculateSummary(rows);
    }

    @Transactional(readOnly = true)
    public List<LeaderboardItemResponse> leaderboard(int limit) {
        int size = Math.min(Math.max(limit, 1), 200);
        List<UserAccount> users = userAccountRepository.findAll();
        List<GameHistory> rows = gameHistoryRepository.findAll();
        Map<String, StatsSummaryResponse> map = calculateByUser(rows);

        List<LeaderboardItemResponse> result = new ArrayList<>();
        for (UserAccount user : users) {
            StatsSummaryResponse summary = map.getOrDefault(user.getUsername(), new StatsSummaryResponse());
            LeaderboardItemResponse item = new LeaderboardItemResponse();
            item.setUsername(user.getUsername());
            item.setTotalProfit(summary.getTotalProfit());
            item.setTotalGames(summary.getTotalGames());
            item.setWins(summary.getWins());
            item.setWinRate(summary.getWinRate());
            result.add(item);
        }

        result.sort(
            Comparator.comparingInt(LeaderboardItemResponse::getTotalProfit).reversed()
                .thenComparing(Comparator.comparingInt(LeaderboardItemResponse::getWins).reversed())
                .thenComparing(LeaderboardItemResponse::getUsername, String.CASE_INSENSITIVE_ORDER)
        );

        if (result.size() > size) {
            result = new ArrayList<>(result.subList(0, size));
        }

        for (int i = 0; i < result.size(); i++) {
            result.get(i).setRank(i + 1);
        }
        return result;
    }

    @Transactional(readOnly = true)
    public PlayerPublicProfileResponse playerProfile(String username) {
        UserAccount user = userAccountRepository.findByUsername(username)
            .orElseThrow(() -> new ApiException("User not found"));
        List<GameHistory> rows = gameHistoryRepository.findByUserOrderByIdDesc(user);
        StatsSummaryResponse summary = calculateSummary(rows);

        PlayerPublicProfileResponse response = new PlayerPublicProfileResponse();
        response.setUsername(user.getUsername());
        response.setBalance(user.getBalance());
        response.setTotalGames(summary.getTotalGames());
        response.setWins(summary.getWins());
        response.setLosses(summary.getLosses());
        response.setTotalProfit(summary.getTotalProfit());
        response.setBiggestWin(summary.getBiggestWin());
        response.setBiggestLoss(summary.getBiggestLoss());
        response.setWinRate(summary.getWinRate());
        return response;
    }

    @Transactional(readOnly = true)
    public List<HistoryItemResponse> history(Authentication authentication, int limit) {
        UserAccount user = findUser(authentication);
        List<GameHistory> rows = gameHistoryRepository.findByUserOrderByIdDesc(user);
        return buildHistory(rows, limit);
    }

    @Transactional(readOnly = true)
    public List<HistoryItemResponse> playerHistory(String username, int limit) {
        UserAccount user = userAccountRepository.findByUsername(username)
            .orElseThrow(() -> new ApiException("User not found"));
        List<GameHistory> rows = gameHistoryRepository.findByUserOrderByIdDesc(user);
        return buildHistory(rows, limit);
    }

    private UserAccount findUser(Authentication authentication) {
        return userAccountRepository.findByUsername(authentication.getName())
            .orElseThrow(() -> new ApiException("User not found"));
    }

    private StatsSummaryResponse calculateSummary(List<GameHistory> rows) {
        StatsSummaryResponse data = new StatsSummaryResponse();
        data.setTotalGames(rows.size());
        data.setBiggestWin(0);
        data.setBiggestLoss(0);

        for (GameHistory row : rows) {
            data.setTotalBet(data.getTotalBet() + row.getBet());
            data.setTotalPayout(data.getTotalPayout() + row.getPayout());
            data.setTotalProfit(data.getTotalProfit() + row.getProfit());
            if (row.getProfit() > 0) {
                data.setWins(data.getWins() + 1);
            } else if (row.getProfit() < 0) {
                data.setLosses(data.getLosses() + 1);
            }
            if (row.getProfit() > data.getBiggestWin()) {
                data.setBiggestWin(row.getProfit());
            }
            if (row.getProfit() < data.getBiggestLoss()) {
                data.setBiggestLoss(row.getProfit());
            }
        }

        if (data.getTotalGames() > 0) {
            data.setWinRate((double) data.getWins() * 100.0 / (double) data.getTotalGames());
        } else {
            data.setWinRate(0.0);
        }
        return data;
    }

    private Map<String, StatsSummaryResponse> calculateByUser(List<GameHistory> rows) {
        Map<String, List<GameHistory>> grouped = new HashMap<>();
        for (GameHistory row : rows) {
            String username = row.getUser().getUsername();
            grouped.computeIfAbsent(username, x -> new ArrayList<>()).add(row);
        }

        Map<String, StatsSummaryResponse> result = new HashMap<>();
        for (Map.Entry<String, List<GameHistory>> entry : grouped.entrySet()) {
            result.put(entry.getKey(), calculateSummary(entry.getValue()));
        }
        return result;
    }

    private List<HistoryItemResponse> buildHistory(List<GameHistory> rows, int limit) {
        int size = Math.min(Math.max(limit, 1), 200);
        int count = Math.min(size, rows.size());
        List<HistoryItemResponse> result = new ArrayList<>();
        for (int i = 0; i < count; i++) {
            GameHistory row = rows.get(i);
            HistoryItemResponse item = new HistoryItemResponse();
            item.setGameType(row.getGameType());
            item.setBet(row.getBet());
            item.setPayout(row.getPayout());
            item.setProfit(row.getProfit());
            item.setBalanceAfter(row.getBalanceAfter());
            item.setCreatedAt(row.getCreatedAt());
            result.add(item);
        }
        return result;
    }
}
