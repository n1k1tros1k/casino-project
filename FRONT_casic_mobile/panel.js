const api = window.CASICH_API;

function formatProfit(value) {
  const numeric = Number(value) || 0;
  return `${numeric > 0 ? "+" : ""}${numeric}`;
}

function formatDate(value) {
  if (!value) {
    return "-";
  }

  const date = new Date(value);
  if (Number.isNaN(date.getTime())) {
    return value;
  }

  return date.toLocaleString("ru-RU");
}

function renderMetricGrid(container, metrics) {
  container.innerHTML = metrics.map(metric => `
    <article class="metric-card">
      <h3>${metric.label}</h3>
      <strong>${metric.value}</strong>
    </article>
  `).join("");
}

function renderHistory(container, rows) {
  if (!rows.length) {
    container.innerHTML = '<div class="panel-empty">История пока пустая.</div>';
    return;
  }

  container.innerHTML = rows.map(row => `
    <article class="history-item">
      <div>
        <div class="item-main">${row.gameType}</div>
        <div class="item-muted">${formatDate(row.createdAt)}</div>
      </div>
      <div>Ставка: <strong>${row.bet}</strong></div>
      <div>Выплата: <strong>${row.payout}</strong></div>
      <div class="${row.profit >= 0 ? "profit-pos" : "profit-neg"}">Профит: <strong>${formatProfit(row.profit)}</strong></div>
      <div>Баланс: <strong>${row.balanceAfter}</strong></div>
    </article>
  `).join("");
}

function renderLeaderboard(container, rows) {
  if (!rows.length) {
    container.innerHTML = '<div class="panel-empty">Лидерборд пока пустой.</div>';
    return;
  }

  container.innerHTML = rows.map(row => `
    <article class="leaderboard-item">
      <div class="item-main">#${row.rank}</div>
      <div class="item-main">${row.username}</div>
      <div class="${row.totalProfit >= 0 ? "profit-pos" : "profit-neg"}">${formatProfit(row.totalProfit)}</div>
      <div>Игр: <strong>${row.totalGames}</strong></div>
      <div>Винрейт: <strong>${Number(row.winRate || 0).toFixed(1)}%</strong></div>
    </article>
  `).join("");
}

async function loadPage(config) {
  if (!api.isAuthenticated()) {
    window.location.replace("login.html");
    return;
  }

  try {
    if (typeof syncBalanceFromServer === "function") {
      await syncBalanceFromServer();
    }

    await config.load();
  } catch (error) {
    const target = document.getElementById("pageError");
    if (target) {
      target.innerHTML = `<div class="panel-error">${error.message || "Не удалось загрузить данные."}</div>`;
    }
  }
}

window.panelHelpers = {
  api,
  renderMetricGrid,
  renderHistory,
  renderLeaderboard,
  loadPage
};
