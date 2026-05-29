const CASICH_API_BASE_URL = (() => {
  const host = window.location.hostname;
  if (
    window.location.protocol === "file:" ||
    host === "localhost" ||
    host === "127.0.0.1"
  ) {
    return "https://casino.nightmirror.ru/api";
  }

  return `${window.location.origin}/api`;
})();
const CASICH_TOKEN_KEY = "casich.token";
const CASICH_USERNAME_KEY = "casich.username";
const CASICH_BALANCE_KEY = "balance";
const CASICH_EXPIRES_AT_KEY = "casich.expiresAt";

function parseApiError(payload, fallback) {
  if (!payload || typeof payload !== "object") {
    return fallback;
  }

  if (typeof payload.error === "string" && payload.error.trim()) {
    return payload.error;
  }

  if (typeof payload.message === "string" && payload.message.trim()) {
    return payload.message;
  }

  return fallback;
}

async function apiRequest(path, options = {}) {
  const {
    method = "GET",
    body,
    auth = true,
    headers = {}
  } = options;

  const token = localStorage.getItem(CASICH_TOKEN_KEY);
  const requestHeaders = { ...headers };

  if (body !== undefined) {
    requestHeaders["Content-Type"] = "application/json";
  }

  if (auth && token) {
    requestHeaders.Authorization = `Bearer ${token}`;
  }

  const response = await fetch(`${CASICH_API_BASE_URL}${path}`, {
    method,
    headers: requestHeaders,
    body: body === undefined ? undefined : JSON.stringify(body)
  });

  let payload = null;
  try {
    payload = await response.json();
  } catch {}

  if (!response.ok) {
    const message = parseApiError(payload, `HTTP ${response.status}`);

    if (response.status === 401 || response.status === 403) {
      clearAuthSession();
    }

    throw new Error(message);
  }

  return payload;
}

function saveAuthSession(authResponse) {
  if (!authResponse?.token) {
    return;
  }

  localStorage.setItem(CASICH_TOKEN_KEY, authResponse.token);
  localStorage.setItem(CASICH_USERNAME_KEY, authResponse.username || "");
  localStorage.setItem(CASICH_BALANCE_KEY, String(Number(authResponse.balance) || 0));

  const expiresIn = Number(authResponse.expiresIn) || 0;
  const expiresAt = expiresIn > 0 ? Date.now() + expiresIn * 1000 : 0;
  localStorage.setItem(CASICH_EXPIRES_AT_KEY, String(expiresAt));
}

function clearAuthSession() {
  localStorage.removeItem(CASICH_TOKEN_KEY);
  localStorage.removeItem(CASICH_USERNAME_KEY);
  localStorage.removeItem(CASICH_EXPIRES_AT_KEY);
  localStorage.removeItem(CASICH_BALANCE_KEY);
}

function isAuthenticated() {
  const token = localStorage.getItem(CASICH_TOKEN_KEY);
  if (!token) {
    return false;
  }

  const expiresAt = Number(localStorage.getItem(CASICH_EXPIRES_AT_KEY)) || 0;
  if (expiresAt && Date.now() > expiresAt) {
    clearAuthSession();
    return false;
  }

  return true;
}

function getStoredBalance() {
  const balance = Number(localStorage.getItem(CASICH_BALANCE_KEY));
  return Number.isFinite(balance) ? balance : 0;
}

function setStoredBalance(value) {
  const balance = Math.max(0, Math.floor(Number(value) || 0));
  localStorage.setItem(CASICH_BALANCE_KEY, String(balance));
  return balance;
}

function getStoredUsername() {
  return localStorage.getItem(CASICH_USERNAME_KEY) || "";
}

async function syncProfile() {
  const profile = await apiRequest("/profile");
  localStorage.setItem(CASICH_USERNAME_KEY, profile.username || "");
  setStoredBalance(profile.balance);
  return profile;
}

window.CASICH_API = {
  baseUrl: CASICH_API_BASE_URL,
  getToken: () => localStorage.getItem(CASICH_TOKEN_KEY) || "",
  isAuthenticated,
  getStoredBalance,
  setStoredBalance,
  getStoredUsername,
  saveAuthSession,
  clearAuthSession,
  syncProfile,
  get: (path, options = {}) => apiRequest(path, { ...options, method: "GET" }),
  post: (path, body, options = {}) => apiRequest(path, { ...options, method: "POST", body })
};
