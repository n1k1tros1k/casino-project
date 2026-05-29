package com.nightmirror.casino.backend.service;

import com.nightmirror.casino.backend.dto.auth.AuthResponse;
import com.nightmirror.casino.backend.dto.auth.LoginRequest;
import com.nightmirror.casino.backend.dto.auth.RegisterRequest;
import com.nightmirror.casino.backend.entity.UserAccount;
import com.nightmirror.casino.backend.exception.ApiException;
import com.nightmirror.casino.backend.repository.UserAccountRepository;
import com.nightmirror.casino.backend.security.JwtService;
import org.springframework.security.authentication.AuthenticationManager;
import org.springframework.security.authentication.BadCredentialsException;
import org.springframework.security.authentication.UsernamePasswordAuthenticationToken;
import org.springframework.security.crypto.password.PasswordEncoder;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Service
public class AuthService {
    private final UserAccountRepository userAccountRepository;
    private final PasswordEncoder passwordEncoder;
    private final AuthenticationManager authenticationManager;
    private final JwtService jwtService;

    public AuthService(
        UserAccountRepository userAccountRepository,
        PasswordEncoder passwordEncoder,
        AuthenticationManager authenticationManager,
        JwtService jwtService
    ) {
        this.userAccountRepository = userAccountRepository;
        this.passwordEncoder = passwordEncoder;
        this.authenticationManager = authenticationManager;
        this.jwtService = jwtService;
    }

    @Transactional
    public AuthResponse register(RegisterRequest request) {
        String username = request.getUsername().trim();
        if (userAccountRepository.existsByUsername(username)) {
            throw new ApiException("User already exists");
        }
        UserAccount user = new UserAccount();
        user.setUsername(username);
        user.setPasswordHash(passwordEncoder.encode(request.getPassword()));
        user.setBalance(1000);
        userAccountRepository.save(user);
        String token = jwtService.generateToken(user.getUsername());
        return new AuthResponse(token, jwtService.getExpirationSeconds(), user.getUsername(), user.getBalance());
    }

    public AuthResponse login(LoginRequest request) {
        try {
            authenticationManager.authenticate(
                new UsernamePasswordAuthenticationToken(request.getUsername().trim(), request.getPassword())
            );
        } catch (Exception ex) {
            throw new BadCredentialsException("Invalid credentials");
        }
        UserAccount user = userAccountRepository.findByUsername(request.getUsername().trim())
            .orElseThrow(() -> new BadCredentialsException("Invalid credentials"));
        String token = jwtService.generateToken(user.getUsername());
        return new AuthResponse(token, jwtService.getExpirationSeconds(), user.getUsername(), user.getBalance());
    }
}
