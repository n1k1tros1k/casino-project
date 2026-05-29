particlesJS("particles-js", {
  particles: {
    number: { value: 80 },
    color: { value: "#00ffcc" },
    shape: { type: "circle" },
    opacity: { value: 0.5 },
    size: { value: 3 },
    line_linked: {
      enable: true,
      distance: 150,
      color: "#00ffcc",
      opacity: 0.4,
      width: 1
    },
    move: {
      enable: true,
      speed: 2
    }
  },
  interactivity: {
    events: {
      onhover: {
        enable: true,
        mode: "repulse"
      },
      onclick: {
        enable: true,
        mode: "push"
      },
      resize: true
    },
    modes: {
      repulse: {
        distance: 120,
        duration: 0.4
      },
      push: {
        particles_nb: 4
      }
    }
  },
  retina_detect: true
});

const apiClient = window.CASICH_API;
const authCard = document.getElementById("authCard");
const openRegisterBtn = document.getElementById("openRegisterBtn");
const backToLoginBtn = document.getElementById("backToLoginBtn");
const loginForm = document.getElementById("loginForm");
const registerForm = document.getElementById("registerForm");
const loginStatus = document.getElementById("loginStatus");
const registerStatus = document.getElementById("registerStatus");
const flyCursor = document.getElementById("flyCursor");
const flyCursorImage = document.getElementById("flyCursorImage");
const cursorAura = document.querySelector(".cursor-aura");
const cursorPicker = document.getElementById("cursorPicker");
const cursorPickerToggle = document.getElementById("cursorPickerToggle");
const cursorRandomBtn = document.getElementById("cursorRandomBtn");
const cursorButtons = Array.from(document.querySelectorAll(".cursor-chip"));

const CURSOR_STORAGE_KEY = "casich.loginCursor";

function setStatus(el, message, type = "") {
  el.textContent = message || "";
  el.className = "status";
  if (type) {
    el.classList.add(type);
  }
}

function resetPasswordVisibility() {
  document.querySelectorAll(".password-box").forEach(box => {
    box.classList.remove("show-password");
    const input = box.querySelector("input");
    const btn = box.querySelector("[data-toggle-password]");

    if (input) {
      input.type = "password";
    }

    if (btn) {
      btn.setAttribute("aria-label", "Показать пароль");
    }
  });
}

function applyCursor(cursorSrc) {
  if (flyCursorImage) {
    flyCursorImage.src = cursorSrc;
  }

  cursorButtons.forEach(button => {
    button.classList.toggle("is-active", button.dataset.cursorSrc === cursorSrc);
  });

  localStorage.setItem(CURSOR_STORAGE_KEY, cursorSrc);
}



async function handleAuthSuccess(data, statusEl, successMessage) {
  apiClient.saveAuthSession(data);
  setStatus(statusEl, successMessage, "success");
  window.location.replace("index.html");
}

document.querySelectorAll("[data-toggle-password]").forEach(toggleBtn => {
  toggleBtn.addEventListener("click", () => {
    const box = toggleBtn.closest(".password-box");
    const input = box.querySelector("input");
    const isHidden = input.type === "password";

    input.type = isHidden ? "text" : "password";
    box.classList.toggle("show-password", isHidden);
    toggleBtn.setAttribute("aria-label", isHidden ? "Скрыть пароль" : "Показать пароль");
  });

  toggleBtn.addEventListener("keydown", e => {
    if (e.key === "Enter" || e.key === " ") {
      e.preventDefault();
      toggleBtn.click();
    }
  });
});

openRegisterBtn.addEventListener("click", () => {
  setStatus(loginStatus, "");
  authCard.classList.add("is-flipped");
});

backToLoginBtn.addEventListener("click", () => {
  setStatus(registerStatus, "");
  authCard.classList.remove("is-flipped");
});

loginForm.addEventListener("submit", async e => {
  e.preventDefault();

  const username = document.getElementById("loginUsername").value.trim();
  const password = document.getElementById("loginPassword").value;

  if (!username || !password) {
    setStatus(loginStatus, "Заполни username и password.", "error");
    return;
  }

  setStatus(loginStatus, "Вход...");

  try {
    const data = await apiClient.post("/auth/login", { username, password }, { auth: false });
    await handleAuthSuccess(data, loginStatus, "Успешный вход.");
  } catch (error) {
    setStatus(loginStatus, error.message || "Ошибка входа.", "error");
  }
});

registerForm.addEventListener("submit", async e => {
  e.preventDefault();

  const username = document.getElementById("registerUsername").value.trim();
  const password = document.getElementById("registerPassword").value;
  const repeatPassword = document.getElementById("registerPasswordRepeat").value;

  if (!username || !password || !repeatPassword) {
    setStatus(registerStatus, "Заполни все поля.", "error");
    return;
  }

  if (password !== repeatPassword) {
    setStatus(registerStatus, "Пароли не совпадают.", "error");
    return;
  }

  setStatus(registerStatus, "Регистрация...");

  try {
    const data = await apiClient.post("/auth/register", { username, password }, { auth: false });
    registerForm.reset();
    resetPasswordVisibility();
    await handleAuthSuccess(data, registerStatus, "Аккаунт создан.");
  } catch (error) {
    setStatus(registerStatus, error.message || "Ошибка регистрации.", "error");
  }
});

window.addEventListener("load", () => {

 
  document.addEventListener("mousemove", (e) => {
    if (flyCursor) {
      flyCursor.style.transform = `translate(${e.clientX}px, ${e.clientY}px) translate(-50%, -50%)`
      flyCursor.style.opacity = "1";
    }

    if (cursorAura) {
      cursorAura.style.transform = `translate(${e.clientX}px, ${e.clientY}px) translate(-50%, -50%)`
    }
  });

  
  const savedCursor = localStorage.getItem(CURSOR_STORAGE_KEY);
  if (savedCursor) {
    applyCursor(savedCursor);
  }

  
  cursorButtons.forEach(button => {
    button.addEventListener("click", () => {
      const src = button.dataset.cursorSrc;
      if (!src) return;

      applyCursor(src);
    });
  });
  if (cursorRandomBtn) {
  cursorRandomBtn.addEventListener("click", () => {
    const random = cursorButtons[Math.floor(Math.random() * cursorButtons.length)];
    const src = random.dataset.cursorSrc;
    if (src) {
      applyCursor(src);
    }
  });
}
});
