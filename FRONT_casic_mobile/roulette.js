const rouletteApi = window.CASICH_API;
const backBtn = document.querySelector(".back");
const spinBtn = document.getElementById("spinBtn");
const rouletteWheel = document.getElementById("rouletteWheel");
const betPanel = document.getElementById("betPanel");
const rouletteContainer = document.getElementById("rouletteWheelContainer");
const resultText = document.getElementById("result");
const betAmountInput = document.getElementById("betAmount");
const searchParams = new URLSearchParams(window.location.search);

document.body.setAttribute("data-roulette-js", "booted");

const sectors = 13;
const colors = [
  "green",
  "red", "black", "red", "black", "red", "black",
  "red", "black", "red", "black", "red", "black"
];

let currentRotation = 0;
let spinning = false;

rouletteContainer.classList.add("show");
betPanel.classList.add("show");
document.body.setAttribute("data-roulette-ui", "visible");

window.addEventListener("load", () => {
  document.body.setAttribute("data-roulette-load", "fired");
  if (typeof syncBalanceFromServer === "function") {
    syncBalanceFromServer()
      .then(() => {
        document.body.setAttribute("data-roulette-sync", "ok");
        maybeRunAutoSpin();
      })
      .catch(error => {
        document.body.setAttribute("data-roulette-sync", error?.message || "failed");
      });
  } else {
    document.body.setAttribute("data-roulette-sync", "no-balance-sync");
    maybeRunAutoSpin();
  }
});

spinBtn.addEventListener("click", async () => {
  if (spinning) {
    return;
  }

  if (typeof syncBalanceFromServer === "function") {
    await syncBalanceFromServer().catch(() => {});
  }

  const betAmount = Number(betAmountInput.value);
  const betColor = document.querySelector('input[name="betColor"]:checked')?.value;

  if (!betAmount || !betColor) {
    alert("Введите ставку и выберите цвет.");
    return;
  }

  if (betAmount > getBalance()) {
    highlightBetInput();
    return;
  }

  spinning = true;
  spinBtn.disabled = true;
  betPanel.classList.add("hide");
  backBtn?.classList.add("hide");
  rouletteContainer.classList.add("zoom");
  resultText.style.opacity = 0;

  try {
    const response = await rouletteApi.post("/games/roulette/spin", {
      bet: betAmount,
      color: betColor
    });

    startSpin(response);
  } catch (error) {
    showSpinError(error.message || "Не удалось выполнить ставку.");
  }
});

function highlightBetInput() {
  betAmountInput.style.borderColor = "red";
  betAmountInput.style.boxShadow = "0 0 10px red";

  setTimeout(() => {
    betAmountInput.style.borderColor = "#ffd700";
    betAmountInput.style.boxShadow = "0 0 10px rgba(255,215,0,0.25)";
  }, 2000);
}

function showSpinError(message) {
  alert(message);
  rouletteContainer.classList.remove("zoom");
  betPanel.classList.remove("hide");
  backBtn?.classList.remove("hide");
  spinBtn.disabled = false;
  spinning = false;
}

function pickWinningSector(color) {
  const options = colors
    .map((item, index) => (item === color ? index : -1))
    .filter(index => index >= 0);

  return options[Math.floor(Math.random() * options.length)] ?? 0;
}

function startSpin(response) {
  const winningSector = pickWinningSector(response.resultColor);
  const degreesPerSector = 360 / sectors;
  const targetAngle = 360 - (winningSector * degreesPerSector + degreesPerSector / 2);
  const finalRotation = 5 * 360 + targetAngle;

  currentRotation = finalRotation;
  rouletteWheel.style.transition = "transform 4s cubic-bezier(.17,.67,.25,1)";
  rouletteWheel.style.transform = `rotate(${currentRotation}deg)`;

  setTimeout(() => {
    currentRotation %= 360;
    rouletteWheel.style.transition = "none";
    rouletteWheel.style.transform = `rotate(${currentRotation}deg)`;
    rouletteContainer.classList.remove("zoom");

    setTimeout(() => {
      setBalance(response.balanceAfter);
      resultText.innerHTML = `${response.message}<br>Баланс: ${response.balanceAfter}`;
      resultText.className = response.win ? "win" : "lose";
      resultText.style.opacity = 1;

      if (response.win) {
        createConfetti();
      }

      setTimeout(() => {
        resetRouletteUi();
      }, 3000);
    }, 500);
  }, 4000);
}

function resetRouletteUi() {
  resultText.style.opacity = 0;
  betPanel.classList.remove("hide");
  backBtn?.classList.remove("hide");
  betAmountInput.value = "";
  document.querySelectorAll('input[name="betColor"]').forEach(radio => {
    radio.checked = false;
  });
  document.querySelectorAll(".confetti").forEach(item => item.remove());
  spinBtn.disabled = false;
  spinning = false;
}

function createConfetti() {
  const count = 350;

  for (let i = 0; i < count; i += 1) {
    const confetti = document.createElement("div");
    confetti.classList.add("confetti");
    confetti.style.width = 6 + Math.random() * 20 + "px";
    confetti.style.height = 6 + Math.random() * 20 + "px";
    confetti.style.background = `hsl(${Math.random() * 360},100%,50%)`;

    const startX = Math.random() * window.innerWidth;
    const startY = Math.random() * window.innerHeight;
    const endX = startX + (Math.random() * 1000 - 500);
    const endY = startY + (Math.random() * 1000 - 500);

    confetti.style.left = startX + "px";
    confetti.style.top = startY + "px";
    confetti.style.setProperty("--x", endX + "px");
    confetti.style.setProperty("--y", endY + "px");
    confetti.style.animation = `confetti-fall ${1.5 + Math.random() * 2}s linear forwards`;

    document.body.appendChild(confetti);
  }
}

function maybeRunAutoSpin() {
  if (searchParams.get("autotest") !== "1") {
    return;
  }

  const color = searchParams.get("color") || "red";
  const bet = Number(searchParams.get("bet") || "10");
  const radio = document.querySelector(`input[name="betColor"][value="${color}"]`);

  if (!radio) {
    return;
  }

  betAmountInput.value = String(bet);
  radio.checked = true;
  document.body.setAttribute("data-roulette-autotest", "prepared");

  setTimeout(() => {
    document.body.setAttribute("data-roulette-autotest", "click");
    spinBtn.click();
  }, 400);
}
