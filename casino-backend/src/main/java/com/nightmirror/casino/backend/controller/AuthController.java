package com.nightmirror.casino.backend.controller;

import com.nightmirror.casino.backend.dto.auth.AuthResponse;
import com.nightmirror.casino.backend.dto.auth.LoginRequest;
import com.nightmirror.casino.backend.dto.auth.RegisterRequest;
import com.nightmirror.casino.backend.service.AuthService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

@RestController
@RequestMapping("/api/auth")
@Tag(name = "Авторизация", description = "Регистрация и вход пользователя")
public class AuthController {
    private final AuthService authService;

    public AuthController(AuthService authService) {
        this.authService = authService;
    }

    @PostMapping("/register")
    @Operation(
        summary = "Регистрация",
        description = "Создает нового пользователя и возвращает JWT токен."
    )
    public AuthResponse register(@Valid @RequestBody RegisterRequest request) {
        return authService.register(request);
    }

    @PostMapping("/login")
    @Operation(
        summary = "Вход",
        description = "Выполняет вход существующего пользователя и возвращает JWT токен."
    )
    public AuthResponse login(@Valid @RequestBody LoginRequest request) {
        return authService.login(request);
    }
}
