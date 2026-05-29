package com.nightmirror.casino.backend.dto.auth;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.Size;

public class RegisterRequest {
    @Schema(description = "Логин пользователя", example = "player1")
    @NotBlank
    @Size(min = 3, max = 64)
    private String username;

    @Schema(description = "Пароль пользователя", example = "testpass1")
    @NotBlank
    @Size(min = 6, max = 128)
    private String password;

    public String getUsername() {
        return username;
    }

    public void setUsername(String username) {
        this.username = username;
    }

    public String getPassword() {
        return password;
    }

    public void setPassword(String password) {
        this.password = password;
    }
}
