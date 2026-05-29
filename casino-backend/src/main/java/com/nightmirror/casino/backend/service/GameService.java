package com.nightmirror.casino.backend.service;

import com.nightmirror.casino.backend.dto.game.BlackjackStateResponse;
import com.nightmirror.casino.backend.dto.game.CardDto;
import com.nightmirror.casino.backend.dto.game.ProfileResponse;
import com.nightmirror.casino.backend.dto.game.RouletteSpinResponse;
import com.nightmirror.casino.backend.entity.GameHistory;
import com.nightmirror.casino.backend.entity.UserAccount;
import com.nightmirror.casino.backend.exception.ApiException;
import com.nightmirror.casino.backend.repository.GameHistoryRepository;
import com.nightmirror.casino.backend.repository.UserAccountRepository;
import org.springframework.security.core.Authentication;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.ThreadLocalRandom;

@Service
public class GameService {
    private final UserAccountRepository userAccountRepository;
    private final GameHistoryRepository gameHistoryRepository;
    private final Map<Long, BlackjackSession> blackjackSessions = new ConcurrentHashMap<>();

    public GameService(UserAccountRepository userAccountRepository, GameHistoryRepository gameHistoryRepository) {
        this.userAccountRepository = userAccountRepository;
        this.gameHistoryRepository = gameHistoryRepository;
    }

    @Transactional(readOnly = true)
    public ProfileResponse profile(Authentication authentication) {
        UserAccount user = findUser(authentication);
        return new ProfileResponse(user.getUsername(), user.getBalance());
    }

    @Transactional
    public RouletteSpinResponse spinRoulette(Authentication authentication, int bet, String selectedColorRaw) {
        UserAccount user = findUser(authentication);
        String selectedColor = normalizeColor(selectedColorRaw);
        if (bet <= 0) {
            throw new ApiException("Bet must be greater than zero");
        }
        if (bet > user.getBalance()) {
            throw new ApiException("Insufficient balance");
        }

        user.setBalance(user.getBalance() - bet);
        String resultColor = randomRouletteColor();
        boolean win = resultColor.equals(selectedColor);
        int payout = 0;
        if (win) {
            payout = resultColor.equals("green") ? bet * 3 : bet * 2;
            user.setBalance(user.getBalance() + payout);
        }
        int profit = payout - bet;

        userAccountRepository.save(user);
        saveGame(user, "Roulette", bet, payout, profit);

        RouletteSpinResponse response = new RouletteSpinResponse();
        response.setResultColor(resultColor);
        response.setWin(win);
        response.setBet(bet);
        response.setPayout(payout);
        response.setProfit(profit);
        response.setBalanceAfter(user.getBalance());
        response.setMessage(win ? "Вы выиграли!" : "Вы проиграли!");
        return response;
    }

    @Transactional
    public BlackjackStateResponse startBlackjack(Authentication authentication, int bet) {
        UserAccount user = findUser(authentication);
        if (bet <= 0) {
            throw new ApiException("Bet must be greater than zero");
        }
        if (bet > user.getBalance()) {
            throw new ApiException("Insufficient balance");
        }
        if (blackjackSessions.containsKey(user.getId())) {
            throw new ApiException("Blackjack game is already running");
        }

        user.setBalance(user.getBalance() - bet);
        userAccountRepository.save(user);

        BlackjackSession session = new BlackjackSession();
        session.bet = bet;
        session.playerCards.add(createCard());
        session.playerCards.add(createCard());
        session.dealerCards.add(createCard());
        session.playerSum = calculateSum(session.playerCards);
        session.dealerSum = calculateSum(session.dealerCards);
        blackjackSessions.put(user.getId(), session);

        return toResponse(session, user.getBalance());
    }

    @Transactional
    public BlackjackStateResponse hitBlackjack(Authentication authentication) {
        UserAccount user = findUser(authentication);
        BlackjackSession session = getSession(user.getId());
        if (session.finished) {
            throw new ApiException("Game is already finished");
        }

        session.playerCards.add(createCard());
        session.playerSum = calculateSum(session.playerCards);
        if (session.playerSum > 21) {
            session.finished = true;
            session.resultText = "Вы проиграли!";
            session.payout = 0;
            session.profit = -session.bet;
            saveGame(user, "Blackjack", session.bet, session.payout, session.profit);
            blackjackSessions.remove(user.getId());
        }

        return toResponse(session, user.getBalance());
    }

    @Transactional
    public BlackjackStateResponse standBlackjack(Authentication authentication) {
        UserAccount user = findUser(authentication);
        BlackjackSession session = getSession(user.getId());
        if (session.finished) {
            throw new ApiException("Game is already finished");
        }

        while (session.dealerSum < 17) {
            session.dealerCards.add(createCard());
            session.dealerSum = calculateSum(session.dealerCards);
        }

        session.finished = true;
        if (session.dealerSum > 21 || session.playerSum > session.dealerSum) {
            session.payout = session.bet * 2;
            session.profit = session.bet;
            session.resultText = "Вы выиграли!";
            user.setBalance(user.getBalance() + session.payout);
        } else if (session.dealerSum == session.playerSum) {
            session.payout = session.bet;
            session.profit = 0;
            session.resultText = "Ничья!";
            user.setBalance(user.getBalance() + session.payout);
        } else {
            session.payout = 0;
            session.profit = -session.bet;
            session.resultText = "Вы проиграли!";
        }

        userAccountRepository.save(user);
        saveGame(user, "Blackjack", session.bet, session.payout, session.profit);
        blackjackSessions.remove(user.getId());
        return toResponse(session, user.getBalance());
    }

    @Transactional
    public void resetBlackjack(Authentication authentication) {
        UserAccount user = findUser(authentication);
        blackjackSessions.remove(user.getId());
    }

    private BlackjackSession getSession(Long userId) {
        BlackjackSession session = blackjackSessions.get(userId);
        if (session == null) {
            throw new ApiException("No active blackjack game");
        }
        return session;
    }

    private String normalizeColor(String raw) {
        String color = raw == null ? "" : raw.trim().toLowerCase(Locale.ROOT);
        if (!color.equals("red") && !color.equals("black") && !color.equals("green")) {
            throw new ApiException("Color must be red, black or green");
        }
        return color;
    }

    private String randomRouletteColor() {
        int r = ThreadLocalRandom.current().nextInt(100);
        if (r < 40) {
            return "red";
        }
        if (r < 80) {
            return "black";
        }
        return "green";
    }

    private Card createCard() {
        int rank = ThreadLocalRandom.current().nextInt(1, 14);
        int suit = ThreadLocalRandom.current().nextInt(0, 4);
        Card card = new Card();
        card.suit = suit;
        if (rank == 1) {
            card.value = 11;
            card.face = "A";
        } else if (rank >= 11) {
            card.value = 10;
            card.face = rank == 11 ? "J" : rank == 12 ? "Q" : "K";
        } else {
            card.value = rank;
            card.face = String.valueOf(rank);
        }
        return card;
    }

    private int calculateSum(List<Card> cards) {
        int sum = 0;
        int aces = 0;
        for (Card card : cards) {
            sum += card.value;
            if (card.value == 11) {
                aces++;
            }
        }
        while (sum > 21 && aces > 0) {
            sum -= 10;
            aces--;
        }
        return sum;
    }

    private BlackjackStateResponse toResponse(BlackjackSession session, int balanceAfter) {
        BlackjackStateResponse response = new BlackjackStateResponse();
        response.setPlayerCards(toCardDto(session.playerCards));
        response.setDealerCards(toCardDto(session.dealerCards));
        response.setPlayerSum(session.playerSum);
        response.setDealerSum(session.dealerSum);
        response.setFinished(session.finished);
        response.setResultText(session.resultText);
        response.setBet(session.bet);
        response.setPayout(session.payout);
        response.setProfit(session.profit);
        response.setBalanceAfter(balanceAfter);
        return response;
    }

    private List<CardDto> toCardDto(List<Card> cards) {
        List<CardDto> result = new ArrayList<>();
        for (Card card : cards) {
            result.add(new CardDto(card.suit, card.value, card.face));
        }
        return result;
    }

    private void saveGame(UserAccount user, String gameType, int bet, int payout, int profit) {
        GameHistory row = new GameHistory();
        row.setUser(user);
        row.setGameType(gameType);
        row.setBet(bet);
        row.setPayout(payout);
        row.setProfit(profit);
        row.setBalanceAfter(user.getBalance());
        gameHistoryRepository.save(row);
    }

    private UserAccount findUser(Authentication authentication) {
        return userAccountRepository.findByUsername(authentication.getName())
            .orElseThrow(() -> new ApiException("User not found"));
    }

    private static class Card {
        private int suit;
        private int value;
        private String face;
    }

    private static class BlackjackSession {
        private final List<Card> playerCards = new ArrayList<>();
        private final List<Card> dealerCards = new ArrayList<>();
        private int playerSum;
        private int dealerSum;
        private int bet;
        private int payout;
        private int profit;
        private boolean finished;
        private String resultText = "";
    }
}
