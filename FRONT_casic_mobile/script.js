document.addEventListener("DOMContentLoaded", () => {
  const cards = document.querySelectorAll(".card");
  const cursorStorageKey = "casich.loginCursor";
  const cursorEl = document.getElementById("customCursor");
  const cursorDock = document.getElementById("cursorDock");
  const cursorDockToggle = document.getElementById("cursorDockToggle");
  const cursorDockHandleText = cursorDockToggle?.querySelector(".cursor-dock__handle-text");
  const cursorRandomBtn = document.getElementById("cursorRandomBtn");
  const cursorButtons = Array.from(document.querySelectorAll(".cursor-card[data-cursor-src]"));

  function applyCursor(cursorSrc) {
    if (cursorEl) {
      cursorEl.style.backgroundImage = `url('${cursorSrc}')`;
    }

    cursorButtons.forEach(button => {
      button.classList.toggle("is-active", button.dataset.cursorSrc === cursorSrc);
    });

    localStorage.setItem(cursorStorageKey, cursorSrc);
  }

  function updateCursorDockState() {
    const collapsed = cursorDock?.classList.contains("is-collapsed");
    if (cursorDockToggle) {
      cursorDockToggle.setAttribute("aria-expanded", String(!collapsed));
    }

    if (cursorDockHandleText) {
      cursorDockHandleText.textContent = collapsed ? "Выбрать курсор" : "Скрыть панель";
    }
  }

  function setupCursorDock() {
    if (!cursorButtons.length) {
      return;
    }

    const savedCursor = localStorage.getItem(cursorStorageKey);
    const fallbackCursor = cursorButtons[0].dataset.cursorSrc;
    const activeCursor = cursorButtons.some(button => button.dataset.cursorSrc === savedCursor)
      ? savedCursor
      : fallbackCursor;

    applyCursor(activeCursor);
    updateCursorDockState();

    cursorButtons.forEach(button => {
      button.addEventListener("click", () => {
        applyCursor(button.dataset.cursorSrc);
      });
    });

    cursorRandomBtn?.addEventListener("click", () => {
      const randomIndex = Math.floor(Math.random() * cursorButtons.length);
      applyCursor(cursorButtons[randomIndex].dataset.cursorSrc);
    });

    cursorDockToggle?.addEventListener("click", () => {
      cursorDock?.classList.toggle("is-collapsed");
      updateCursorDockState();
    });
  }

  setupCursorDock();

  cards.forEach(card => {
    const container = card.closest(".card-container");
    if (!container) {
      return;
    }

    card.addEventListener("mousemove", event => {
      const rect = card.getBoundingClientRect();
      const x = event.clientX - rect.left;
      const y = event.clientY - rect.top;
      const centerX = rect.width / 2;
      const centerY = rect.height / 2;
      const rotateX = ((y - centerY) / centerY) * -10;
      const rotateY = ((x - centerX) / centerX) * 10;

      container.style.transform = `rotateX(${rotateX}deg) rotateY(${rotateY}deg) scale(1.08)`;
    });

    card.addEventListener("mouseleave", () => {
      container.style.transform = "";
    });

    card.addEventListener("mouseenter", () => {
      container.style.transition = "transform 0.15s ease";
    });
  });
});
