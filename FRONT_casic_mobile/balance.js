const cursor = document.getElementById("customCursor");
const apiClient = window.CASICH_API;
const cursorStorageKey = "casich.loginCursor";
let balanceSyncPromise = null;

if (cursor) {
  const savedCursor = localStorage.getItem(cursorStorageKey);
  if (savedCursor) {
    cursor.style.backgroundImage = `url('${savedCursor}')`;
  }

  document.addEventListener("mousemove", e => {
    cursor.style.transform = `translate(${e.clientX}px,${e.clientY}px) translate(-50%,-50%)`;
  });
}

function getBalance() {
  return apiClient ? apiClient.getStoredBalance() : 0;
}

function setBalance(value) {
  if (apiClient) {
    apiClient.setStoredBalance(value);
  } else {
    localStorage.setItem("balance", String(Math.max(0, Math.floor(Number(value) || 0))));
  }

  updateMainBalance();
}

function changeBalance(delta) {
  setBalance(getBalance() + delta);
}

function updateMainBalance() {
  const el = document.getElementById("balanceAmount");
  if (el) {
    el.textContent = getBalance();
  }
}

function redirectToLogin() {
  const currentPage = window.location.pathname.split("/").pop() || "index.html";
  if (currentPage !== "login.html") {
    window.location.href = "login.html";
  }
}

async function syncBalanceFromServer() {
  if (!apiClient?.isAuthenticated()) {
    redirectToLogin();
    return null;
  }

  if (!balanceSyncPromise) {
    balanceSyncPromise = apiClient
      .syncProfile()
      .catch(error => {
        if (!apiClient.isAuthenticated()) {
          redirectToLogin();
        }
        throw error;
      })
      .finally(() => {
        balanceSyncPromise = null;
        updateMainBalance();
      });
  }

  return balanceSyncPromise;
}

document.addEventListener("DOMContentLoaded", () => {
  updateMainBalance();
  syncBalanceFromServer().catch(() => {});
});

window.addEventListener("pageshow", () => {
  updateMainBalance();
});

window.addEventListener("focus", () => {
  syncBalanceFromServer().catch(() => {});
});

window.addEventListener("storage", e => {
  if (e.key === "balance") {
    updateMainBalance();
  }

  if (e.key === cursorStorageKey && cursor && e.newValue) {
    cursor.style.backgroundImage = `url('${e.newValue}')`;
  }
});

window.getBalance = getBalance;
window.setBalance = setBalance;
window.changeBalance = changeBalance;
window.updateMainBalance = updateMainBalance;
window.syncBalanceFromServer = syncBalanceFromServer;
