#include "statswindow.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

StatsWindow::StatsWindow(BackendClient* backendClient, QWidget *parent)
    : QDialog(parent)
{
    backend = backendClient;

    setWindowTitle("Статистика");
    resize(700, 520);

    titleLabel = new QLabel("История заработка и сливов", this);
    totalGamesLabel = new QLabel(this);
    winsLabel = new QLabel(this);
    lossesLabel = new QLabel(this);
    winRateLabel = new QLabel(this);
    profitLabel = new QLabel(this);
    biggestWinLabel = new QLabel(this);
    biggestLossLabel = new QLabel(this);
    historyList = new QListWidget(this);
    closeButton = new QPushButton("Закрыть", this);

    historyList->setMinimumHeight(230);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QHBoxLayout* topNumbers = new QHBoxLayout();
    QVBoxLayout* leftPart = new QVBoxLayout();
    QVBoxLayout* rightPart = new QVBoxLayout();

    leftPart->addWidget(totalGamesLabel);
    leftPart->addWidget(winsLabel);
    leftPart->addWidget(lossesLabel);
    leftPart->addWidget(winRateLabel);

    rightPart->addWidget(profitLabel);
    rightPart->addWidget(biggestWinLabel);
    rightPart->addWidget(biggestLossLabel);

    topNumbers->addLayout(leftPart);
    topNumbers->addLayout(rightPart);

    mainLayout->addWidget(titleLabel);
    mainLayout->addLayout(topNumbers);
    mainLayout->addWidget(historyList);
    mainLayout->addWidget(closeButton);
    setLayout(mainLayout);

    setStyleSheet(
        "QDialog {"
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #0f2b1d, stop:1 #0b1410);"
        "border: 2px solid #caa64f;"
        "}"
        "QLabel {"
        "color: #f0d98f;"
        "font-size: 18px;"
        "font-weight: bold;"
        "padding: 4px;"
        "}"
        "QListWidget {"
        "background-color: rgba(0, 0, 0, 110);"
        "color: white;"
        "font-size: 14px;"
        "border: 2px solid #caa64f;"
        "border-radius: 8px;"
        "}"
        "QPushButton {"
        "background-color: #caa64f;"
        "color: #0b1410;"
        "font-size: 16px;"
        "font-weight: bold;"
        "border-radius: 8px;"
        "padding: 8px;"
        "}"
        "QPushButton:hover {"
        "background-color: #e5c66f;"
        "}"
    );

    connect(closeButton, &QPushButton::clicked, this, &QDialog::close);
}

void StatsWindow::refreshData()
{
    StatsSummary data;
    QString error;
    if (!backend->fetchStatsSummary(data, error)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось загрузить статистику: " + error);
        return;
    }

    totalGamesLabel->setText("Всего игр: " + QString::number(data.totalGames));
    winsLabel->setText("Победы: " + QString::number(data.wins));
    lossesLabel->setText("Проигрыши: " + QString::number(data.losses));
    winRateLabel->setText("Винрейт: " + QString::number(data.winRate, 'f', 1) + "%");
    profitLabel->setText("Итог по деньгам: " + QString::number(data.totalProfit));
    biggestWinLabel->setText("Самый большой плюс: +" + QString::number(data.biggestWin));
    biggestLossLabel->setText("Самый большой слив: " + QString::number(data.biggestLoss));

    historyList->clear();
    QList<HistoryItem> rows;
    if (!backend->fetchHistory(rows, 25, error)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось загрузить историю: " + error);
        return;
    }

    for (int i = 0; i < rows.size(); i++) {
        HistoryItem row = rows[i];
        QString sign = row.profit > 0 ? "+" : "";
        QString line =
            row.createdAt + " | " + row.gameType +
            " | ставка: " + QString::number(row.bet) +
            " | выплата: " + QString::number(row.payout) +
            " | итог: " + sign + QString::number(row.profit) +
            " | баланс: " + QString::number(row.balanceAfter);
        historyList->addItem(line);
    }
}
