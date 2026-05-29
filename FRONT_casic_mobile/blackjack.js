document.addEventListener("DOMContentLoaded", () => {
  const apiClient = window.CASICH_API;
  const actionButtons = document.getElementById("actionButtons");
  const hitBtn = document.getElementById("hitBtn");
  const standBtn = document.getElementById("standBtn");
  const overlay = document.getElementById("overlay");
  const startBtn = document.getElementById("startBtn");
  const playerCards = document.getElementById("playerCards");
  const dealerCards = document.getElementById("dealerCards");
  const startPanel = document.getElementById("startPanel");
  const betInput = document.getElementById("betInput");
  const playerScoreEl = document.getElementById("playerScore");
  const dealerScoreEl = document.getElementById("dealerScore");

  const suitMap = {
    0: "b",
    1: "ch",
    2: "pk",
    3: "cr"
  };

  let gameLocked = false;

  const style = document.createElement("style");
  style.textContent = `
    #resultText {
      position: fixed;
      bottom: 70px;
      left: 50%;
      transform: translateX(-50%) translateY(20px);
      opacity: 0;
      z-index: 30;
      pointer-events: none;
      text-align: center;
      font-size: 45px;
      font-weight: 800;
      letter-spacing: 0.5px;
      transition: opacity 0.35s ease, transform 0.35s ease;
      white-space: nowrap;
    }

    #resultText.show {
      opacity: 1;
      transform: translateX(-50%) translateY(0);
    }

    #resultText.win {
      background: linear-gradient(90deg, #fff4b0, #ffd84d, #fff4b0, #d4af37);
      background-size: 200% auto;
      -webkit-background-clip: text;
      background-clip: text;
      color: transparent;
      text-shadow: 0 0 10px rgba(255, 215, 0, 0.35);
      animation: goldShine 1.8s linear infinite;
    }

    #resultText.lose {
      color: #ff3b3b;
      text-shadow: 0 0 10px rgba(255, 0, 0, 0.45);
    }

    #resultText.draw {
      color: #ffffff;
      text-shadow: 0 0 10px rgba(255,255,255,0.35);
    }

    @keyframes goldShine {
      0% { background-position: 0% center; }
      100% { background-position: 200% center; }
    }

    .confetti {
      position: fixed;
      z-index: 40;
      pointer-events: none;
      border-radius: 2px;
      opacity: 1;
    }

    @keyframes confetti-fall {
      0% {
        transform: translate(0, 0) rotate(0deg);
        opacity: 1;
      }
      100% {
        transform: translate(var(--x), var(--y)) rotate(720deg);
        opacity: 0;
      }
    }
  `;
  document.head.appendChild(style);

  const resultTextEl = document.createElement("div");
  resultTextEl.id = "resultText";
  document.body.appendChild(resultTextEl);

  function setLocked(value) {
    gameLocked = value;
    startBtn.disabled = value;
    hitBtn.disabled = value;
    standBtn.disabled = value;
  }

  function getCardImage(card) {
    const suitPrefix = suitMap[card?.suit];
    if (!suitPrefix || !card?.face) {
      return "images/cards/back.png";
    }

    return `images/cards/${suitPrefix}${card.face}.png`;
  }

  function createCardElement(card, type) {
    const container = document.createElement("div");
    container.classList.add("card-container");
    container.classList.add(type === "dealer" ? "from-top" : "from-bottom");
    container.classList.add("show");

    const cardEl = document.createElement("div");
    cardEl.classList.add("card", "flipped");

    const back = document.createElement("img");
    back.classList.add("back");
    back.src = "images/cards/back.png";

    const front = document.createElement("img");
    front.classList.add("front");
    front.src = getCardImage(card);

    cardEl.appendChild(back);
    cardEl.appendChild(front);
    container.appendChild(cardEl);
    return container;
  }

  function clearRenderedCards() {
    playerCards.querySelectorAll(".card-container").forEach(card => card.remove());
    dealerCards.querySelectorAll(".card-container").forEach(card => card.remove());
  }

  function renderHand(target, cards, type) {
    cards.forEach(card => {
      target.appendChild(createCardElement(card, type));
    });
  }

  function renderState(state) {
    clearRenderedCards();
    renderHand(playerCards, state.playerCards || [], "player");
    renderHand(dealerCards, state.dealerCards || [], "dealer");
    playerScoreEl.textContent = state.playerSum ?? 0;
    dealerScoreEl.textContent = state.dealerSum ?? 0;
    setBalance(state.balanceAfter ?? getBalance());
  }

  function showResult(type, text, balance) {
    resultTextEl.className = type;
    resultTextEl.innerHTML = `${text}<br>Баланс: ${balance}`;
    resultTextEl.classList.add("show");
  }

  function hideResult() {
    resultTextEl.classList.remove("show");
  }

  function createConfetti() {
    const count = 220;

    for (let i = 0; i < count; i += 1) {
      const confetti = document.createElement("div");
      confetti.classList.add("confetti");

      const size = 6 + Math.random() * 12;
      confetti.style.width = `${size}px`;
      confetti.style.height = `${size}px`;
      confetti.style.background = `hsl(${Math.random() * 360}, 100%, 55%)`;

      const startX = Math.random() * window.innerWidth;
      const startY = Math.random() * (window.innerHeight * 0.35);
      const endX = (Math.random() * 800 - 400) + "px";
      const endY = (Math.random() * 900 + 200) + "px";

      confetti.style.left = `${startX}px`;
      confetti.style.top = `${startY}px`;
      confetti.style.setProperty("--x", endX);
      confetti.style.setProperty("--y", endY);
      confetti.style.animation = `confetti-fall ${1.4 + Math.random() * 1.8}s linear forwards`;

      document.body.appendChild(confetti);
    }
  }

  function clearConfetti() {
    document.querySelectorAll(".confetti").forEach(item => item.remove());
  }

  function resetBoard() {
    clearRenderedCards();
    clearConfetti();
    playerScoreEl.textContent = 0;
    dealerScoreEl.textContent = 0;
    betInput.value = "";
    actionButtons.classList.remove("show");
    hideResult();
    startPanel.style.transform = "translateX(-50%)";
    startPanel.style.opacity = "1";
    setLocked(false);
  }

  async function finishRound(state) {
    renderState(state);
    actionButtons.classList.remove("show");

    const type = state.profit > 0 ? "win" : state.profit < 0 ? "lose" : "draw";
    showResult(type, state.resultText || "Раунд завершен.", state.balanceAfter ?? getBalance());

    if (state.profit > 0) {
      createConfetti();
    }

    setTimeout(() => {
      resetBoard();
    }, 3000);
  }

  async function postBlackjack(path, body) {
    setLocked(true);

    try {
      return await apiClient.post(path, body);
    } finally {
      setLocked(false);
    }
  }

  async function ensureCleanSession() {
    try {
      await apiClient.post("/games/blackjack/reset");
    } catch {}
  }

  startBtn.addEventListener("click", async () => {
    if (gameLocked) {
      return;
    }

    const bet = Number(betInput.value.trim());
    if (!bet || Number.isNaN(bet) || bet <= 0) {
      alert("Введите корректную ставку.");
      return;
    }

    if (bet > getBalance()) {
      alert("Недостаточно средств.");
      return;
    }

    try {
      const state = await postBlackjack("/games/blackjack/start", { bet });
      renderState(state);
      startPanel.style.transform = "translateX(-50%) translateY(150%)";
      startPanel.style.opacity = "0";

      if (state.finished) {
        await finishRound(state);
        return;
      }

      actionButtons.classList.add("show");
    } catch (error) {
      if ((error.message || "").includes("already running")) {
        await ensureCleanSession();
      }
      alert(error.message || "Не удалось начать игру.");
    }
  });

  hitBtn.addEventListener("click", async () => {
    if (gameLocked) {
      return;
    }

    try {
      const state = await postBlackjack("/games/blackjack/hit");
      renderState(state);

      if (state.finished) {
        await finishRound(state);
      }
    } catch (error) {
      alert(error.message || "Не удалось взять карту.");
    }
  });

  standBtn.addEventListener("click", async () => {
    if (gameLocked) {
      return;
    }

    try {
      const state = await postBlackjack("/games/blackjack/stand");
      await finishRound(state);
    } catch (error) {
      alert(error.message || "Не удалось завершить ход.");
    }
  });

  window.addEventListener("load", async () => {
    setTimeout(() => overlay.classList.remove("show"), 50);
    await ensureCleanSession();
    resetBoard();
  });
});
