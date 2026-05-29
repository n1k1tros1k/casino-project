#include "leaderboardwindow.h"

#include <QAbstractItemView>
#include <QDialog>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <algorithm>

LeaderboardWindow::LeaderboardWindow(BackendClient* backendClient, QWidget *parent)
    : QDialog(parent)
{
    backend = backendClient;

    setWindowTitle("Топ игроков");
    resize(900, 600);

    titleLabel = new QLabel("Рейтинг игроков", this);
    infoLabel = new QLabel("Сортировка: профит по убыванию, победы по убыванию, имя по возрастанию", this);
    table = new QTableWidget(this);
    refreshButton = new QPushButton("Обновить", this);
    viewProfileButton = new QPushButton("Профиль игрока", this);
    viewGamesButton = new QPushButton("Игры игрока", this);
    closeButton = new QPushButton("Закрыть", this);

    table->setColumnCount(6);
    table->setHorizontalHeaderLabels(QStringList()
        << "Место" << "Игрок" << "Профит" << "Игр" << "Побед" << "Винрейт");
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QHBoxLayout* buttons = new QHBoxLayout();
    buttons->addWidget(refreshButton);
    buttons->addWidget(viewProfileButton);
    buttons->addWidget(viewGamesButton);
    buttons->addStretch(1);
    buttons->addWidget(closeButton);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(titleLabel);
    layout->addWidget(infoLabel);
    layout->addWidget(table);
    layout->addLayout(buttons);
    setLayout(layout);

    setStyleSheet(
        "QDialog {"
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #1f1429, stop:1 #0f1b25);"
        "border: 2px solid #cfb56f;"
        "}"
        "QLabel {"
        "color: #f3de9e;"
        "font-size: 18px;"
        "font-weight: 700;"
        "padding: 2px;"
        "}"
        "QTableWidget {"
        "background: rgba(0, 0, 0, 120);"
        "color: #ffffff;"
        "gridline-color: rgba(255, 255, 255, 40);"
        "border: 2px solid #cfb56f;"
        "font-size: 14px;"
        "}"
        "QHeaderView::section {"
        "background: #2f2a3d;"
        "color: #f3de9e;"
        "font-size: 14px;"
        "font-weight: 700;"
        "padding: 6px;"
        "border: 1px solid #4f4666;"
        "}"
        "QPushButton {"
        "background-color: #cfb56f;"
        "color: #1f1c15;"
        "font-size: 15px;"
        "font-weight: 700;"
        "border-radius: 10px;"
        "padding: 8px 14px;"
        "}"
        "QPushButton:hover {"
        "background-color: #e5cc84;"
        "}"
    );

    connect(refreshButton, &QPushButton::clicked, this, &LeaderboardWindow::refreshData);
    connect(viewProfileButton, &QPushButton::clicked, this, &LeaderboardWindow::showSelectedProfile);
    connect(viewGamesButton, &QPushButton::clicked, this, &LeaderboardWindow::showSelectedGames);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::close);
}

void LeaderboardWindow::refreshData()
{
    QString error;
    QList<LeaderboardItem> rows;
    if (!backend->fetchLeaderboard(rows, 25, error)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось загрузить рейтинг: " + error);
        return;
    }

    std::sort(rows.begin(), rows.end(), [](const LeaderboardItem& a, const LeaderboardItem& b) {
        if (a.totalProfit != b.totalProfit) {
            return a.totalProfit > b.totalProfit;
        }
        if (a.wins != b.wins) {
            return a.wins > b.wins;
        }
        return QString::compare(a.username, b.username, Qt::CaseInsensitive) < 0;
    });

    table->setRowCount(rows.size());
    for (int i = 0; i < rows.size(); i++) {
        const LeaderboardItem& row = rows[i];
        table->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        table->setItem(i, 1, new QTableWidgetItem(row.username));
        table->setItem(i, 2, new QTableWidgetItem(QString::number(row.totalProfit)));
        table->setItem(i, 3, new QTableWidgetItem(QString::number(row.totalGames)));
        table->setItem(i, 4, new QTableWidgetItem(QString::number(row.wins)));
        table->setItem(i, 5, new QTableWidgetItem(QString::number(row.winRate, 'f', 1) + "%"));
    }
    if (!rows.isEmpty()) {
        table->selectRow(0);
    }
}

void LeaderboardWindow::showSelectedProfile()
{
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "Профиль", "Выберите игрока в таблице.");
        return;
    }

    QTableWidgetItem* item = table->item(row, 1);
    if (item == nullptr || item->text().isEmpty()) {
        return;
    }

    PublicPlayerProfile profile;
    QString error;
    if (!backend->fetchPublicProfile(item->text(), profile, error)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось загрузить профиль: " + error);
        return;
    }

    QMessageBox box(this);
    box.setWindowTitle("Публичный профиль");
    box.setIcon(QMessageBox::Information);
    box.setText(
        "Игрок: " + profile.username + "\n" +
        "Баланс: " + QString::number(profile.balance) + "\n" +
        "Игр: " + QString::number(profile.totalGames) + "\n" +
        "Побед: " + QString::number(profile.wins) + "\n" +
        "Поражений: " + QString::number(profile.losses) + "\n" +
        "Винрейт: " + QString::number(profile.winRate, 'f', 1) + "%\n" +
        "Профит: " + QString::number(profile.totalProfit) + "\n" +
        "Макс. плюс: +" + QString::number(profile.biggestWin) + "\n" +
        "Макс. минус: " + QString::number(profile.biggestLoss)
    );
    box.exec();
}

void LeaderboardWindow::showSelectedGames()
{
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "История", "Выберите игрока в таблице.");
        return;
    }

    QTableWidgetItem* item = table->item(row, 1);
    if (item == nullptr || item->text().isEmpty()) {
        return;
    }

    QList<HistoryItem> history;
    QString error;
    if (!backend->fetchPlayerHistory(item->text(), history, 50, error)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось загрузить историю игр: " + error);
        return;
    }

    QDialog* dialog = new QDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setWindowTitle("Игры игрока: " + item->text());
    dialog->resize(940, 560);

    QLabel* header = new QLabel("Последние игры игрока " + item->text(), dialog);
    QTableWidget* historyTable = new QTableWidget(dialog);
    historyTable->setColumnCount(6);
    historyTable->setHorizontalHeaderLabels(QStringList()
        << "Игра" << "Ставка" << "Выплата" << "Профит" << "Баланс" << "Время");
    historyTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    historyTable->verticalHeader()->setVisible(false);
    historyTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    historyTable->setSelectionMode(QAbstractItemView::SingleSelection);
    historyTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    historyTable->setRowCount(history.size());

    for (int i = 0; i < history.size(); i++) {
        const HistoryItem& h = history[i];
        historyTable->setItem(i, 0, new QTableWidgetItem(h.gameType));
        historyTable->setItem(i, 1, new QTableWidgetItem(QString::number(h.bet)));
        historyTable->setItem(i, 2, new QTableWidgetItem(QString::number(h.payout)));
        historyTable->setItem(i, 3, new QTableWidgetItem(QString::number(h.profit)));
        historyTable->setItem(i, 4, new QTableWidgetItem(QString::number(h.balanceAfter)));
        historyTable->setItem(i, 5, new QTableWidgetItem(h.createdAt));
    }

    QPushButton* close = new QPushButton("Закрыть", dialog);
    connect(close, &QPushButton::clicked, dialog, &QDialog::close);

    QVBoxLayout* layout = new QVBoxLayout(dialog);
    layout->addWidget(header);
    layout->addWidget(historyTable);
    layout->addWidget(close);
    dialog->setLayout(layout);

    dialog->setStyleSheet(
        "QDialog {"
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #172430, stop:1 #13251f);"
        "border: 2px solid #cfb56f;"
        "}"
        "QLabel {"
        "color: #f3de9e;"
        "font-size: 17px;"
        "font-weight: 700;"
        "padding: 2px;"
        "}"
        "QTableWidget {"
        "background: rgba(0, 0, 0, 120);"
        "color: #ffffff;"
        "gridline-color: rgba(255, 255, 255, 40);"
        "border: 2px solid #cfb56f;"
        "font-size: 14px;"
        "}"
        "QHeaderView::section {"
        "background: #2f2a3d;"
        "color: #f3de9e;"
        "font-size: 14px;"
        "font-weight: 700;"
        "padding: 6px;"
        "border: 1px solid #4f4666;"
        "}"
        "QPushButton {"
        "background-color: #cfb56f;"
        "color: #1f1c15;"
        "font-size: 15px;"
        "font-weight: 700;"
        "border-radius: 10px;"
        "padding: 8px 14px;"
        "}"
        "QPushButton:hover {"
        "background-color: #e5cc84;"
        "}"
    );

    dialog->open();
}
