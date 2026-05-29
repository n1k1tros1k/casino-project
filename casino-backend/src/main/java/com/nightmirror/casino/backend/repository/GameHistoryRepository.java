package com.nightmirror.casino.backend.repository;

import com.nightmirror.casino.backend.entity.GameHistory;
import com.nightmirror.casino.backend.entity.UserAccount;
import org.springframework.data.jpa.repository.JpaRepository;

import java.util.List;

public interface GameHistoryRepository extends JpaRepository<GameHistory, Long> {
    List<GameHistory> findByUserOrderByIdDesc(UserAccount user);
}
