#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "statswindow.h"
#include "authdialog.h"
#include "leaderboardwindow.h"

#include <QMessageBox>
#include <QPushButton>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    backend = new BackendClient();
    statsWindow = new StatsWindow(backend, this);
    leaderboardWindow = new LeaderboardWindow(backend, this);

    this->setWindowFlags(Qt::FramelessWindowHint);
    ui->stackedWidget->setCurrentWidget(ui->page_main);

    if (!authorizeUser()) {
        QTimer::singleShot(0, this, &QWidget::close);
        return;
    }

    updateBalance();

    ui->closeButton->setText("✕");
    ui->closeButton->setStyleSheet(
        "QPushButton {"
        "color: white;"
        "font-size: 18px;"
        "font-weight: bold;"
        "background-color: rgba(180, 0, 0, 180);"
        "border-radius: 12px;"
        "border: 2px solid red;"
        "}"
        "QPushButton:hover {"
        "background-color: red;"
        "}"
    );
    connect(ui->closeButton, &QPushButton::clicked, this, &QWidget::close);

    connect(ui->pushButton_Ruletka, &QPushButton::clicked, this, [=]() {
        ui->stackedWidget->setCurrentWidget(ui->page_rulet);
    });
    connect(ui->pushButton_Black, &QPushButton::clicked, this, [=]() {
        ui->stackedWidget->setCurrentWidget(ui->page_black);
    });
    connect(ui->pushButton_back, &QPushButton::clicked, this, [=]() {
        resetRulet();
        ui->stackedWidget->setCurrentWidget(ui->page_main);
    });
    connect(ui->pushButton_back_2, &QPushButton::clicked, this, [=]() {
        resetBlackjack();
        ui->stackedWidget->setCurrentWidget(ui->page_main);
    });
    connect(ui->pushButton_quit, &QPushButton::clicked, this, [=]() {
        close();
    });

    leaderboardButton = new QPushButton("Топ игроков", ui->page_main);
    leaderboardButton->setGeometry(40, 330, 170, 45);
    leaderboardButton->setStyleSheet(
        "QPushButton {"
        "background-color: rgb(58, 34, 70);"
        "border-radius: 16px;"
        "color: rgb(232, 203, 255);"
        "font-size: 20px;"
        "font-weight: bold;"
        "border: 2px solid rgb(121, 87, 148);"
        "}"
        "QPushButton:hover {"
        "background-color: rgb(74, 43, 91);"
        "border: 2px solid rgb(151, 110, 186);"
        "}"
    );
    connect(leaderboardButton, &QPushButton::clicked, this, [=]() {
        leaderboardWindow->refreshData();
        leaderboardWindow->show();
        leaderboardWindow->raise();
        leaderboardWindow->activateWindow();
    });
    leaderboardButton->raise();

    statsButton = new QPushButton("Статистика", ui->page_main);
    statsButton->setGeometry(225, 330, 170, 45);
    statsButton->setStyleSheet(
        "QPushButton {"
        "background-color: rgb(30, 30, 30);"
        "border-radius: 16px;"
        "color: rgb(244, 211, 94);"
        "font-size: 20px;"
        "font-weight: bold;"
        "border: 2px solid rgb(190, 150, 40);"
        "}"
        "QPushButton:hover {"
        "background-color: rgb(50, 50, 50);"
        "border: 2px solid rgb(235, 205, 100);"
        "}"
    );
    connect(statsButton, &QPushButton::clicked, this, [=]() {
        statsWindow->refreshData();
        statsWindow->show();
        statsWindow->raise();
        statsWindow->activateWindow();
    });
    statsButton->raise();

    profileButton = new QPushButton("Профиль", ui->page_main);
    profileButton->setGeometry(410, 330, 170, 45);
    profileButton->setStyleSheet(
        "QPushButton {"
        "background-color: rgb(26, 45, 66);"
        "border-radius: 16px;"
        "color: rgb(180, 220, 255);"
        "font-size: 20px;"
        "font-weight: bold;"
        "border: 2px solid rgb(70, 120, 170);"
        "}"
        "QPushButton:hover {"
        "background-color: rgb(35, 60, 88);"
        "border: 2px solid rgb(95, 155, 214);"
        "}"
    );
    connect(profileButton, &QPushButton::clicked, this, &MainWindow::showProfile);
    profileButton->raise();

    logoutButton = new QPushButton("Выйти из профиля", ui->page_main);
    logoutButton->setGeometry(70, 382, 300, 40);
    logoutButton->setStyleSheet(
        "QPushButton {"
        "background-color: rgb(85, 22, 22);"
        "border-radius: 14px;"
        "color: rgb(255, 214, 214);"
        "font-size: 18px;"
        "font-weight: bold;"
        "border: 2px solid rgb(145, 45, 45);"
        "}"
        "QPushButton:hover {"
        "background-color: rgb(112, 28, 28);"
        "border: 2px solid rgb(180, 64, 64);"
        "}"
    );
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::logoutProfile);
    logoutButton->raise();
    ui->widget->setGeometry(390, 377, 151, 51);

    auto resetColorButtons = [=]() {
        ui->red_choice->setStyleSheet(
            "background-color: rgb(80,0,0);"
            "border-radius: 12px;"
            "color: red;"
            "border: none;"
        );
        ui->black_choice->setStyleSheet(
            "background-color: rgb(20,20,20);"
            "border-radius: 12px;"
            "color: rgb(255, 255, 255);"
            "border: none;"
        );
        ui->green_choice->setStyleSheet(
            "background-color: rgb(0,50,0);"
            "border-radius: 12px;"
            "color: lime;"
            "border: none;"
        );
    };

    connect(ui->red_choice, &QPushButton::clicked, this, [=]() {
        selectedColor = "red";
        resetColorButtons();
        ui->red_choice->setStyleSheet(
            "background-color: red;"
            "border-radius: 12px;"
            "color: white;"
            "border: 4px solid qlineargradient("
            "x1:0, y1:0, x2:1, y2:0,"
            "stop:0 red,"
            "stop:0.25 yellow,"
            "stop:0.5 lime,"
            "stop:0.75 cyan,"
            "stop:1 magenta"
            ");"
        );
    });

    connect(ui->black_choice, &QPushButton::clicked, this, [=]() {
        selectedColor = "black";
        resetColorButtons();
        ui->black_choice->setStyleSheet(
            "background-color: black;"
            "border-radius: 12px;"
            "color: white;"
            "border: 4px solid qlineargradient("
            "x1:0, y1:0, x2:1, y2:0,"
            "stop:0 red,"
            "stop:0.25 yellow,"
            "stop:0.5 lime,"
            "stop:0.75 cyan,"
            "stop:1 magenta"
            ");"
        );
    });

    connect(ui->green_choice, &QPushButton::clicked, this, [=]() {
        selectedColor = "green";
        resetColorButtons();
        ui->green_choice->setStyleSheet(
            "background-color: green;"
            "border-radius: 12px;"
            "color: white;"
            "border: 4px solid qlineargradient("
            "x1:0, y1:0, x2:1, y2:0,"
            "stop:0 red,"
            "stop:0.25 yellow,"
            "stop:0.5 lime,"
            "stop:0.75 cyan,"
            "stop:1 magenta"
            ");"
        );
    });

    connect(ui->spin_button, &QPushButton::clicked, this, [=]() {
        currentBet = ui->bet_line->text().toInt();
        if (currentBet <= 0 || currentBet > balance || selectedColor.isEmpty()) {
            return;
        }

        RouletteResult result = backend->spinRoulette(currentBet, selectedColor);
        if (!result.ok) {
            QMessageBox::warning(this, "Ошибка", result.error);
            return;
        }

        balance = result.balanceAfter;
        ui->result_label->setText(result.message);
        updateBalance();
    });

    connect(ui->new_game_button, &QPushButton::clicked, this, [=]() {
        resetRulet();
    });

    connect(ui->startBtn, &QPushButton::clicked, this, [=]() {
        currentBet = ui->lineEdit_2->text().toInt();
        if (currentBet <= 0 || currentBet > balance) {
            return;
        }

        BlackjackResult state = backend->startBlackjack(currentBet);
        if (!state.ok) {
            QMessageBox::warning(this, "Ошибка", state.error);
            return;
        }

        balance = state.balanceAfter;
        gameStarted = true;
        renderBlackjackState(state);
        updateBalance();
        ui->result_2->clear();
        ui->pushButton_pick->setEnabled(true);
    });

    connect(ui->pushButton_pick, &QPushButton::clicked, this, [=]() {
        if (!gameStarted) {
            return;
        }

        BlackjackResult state = backend->hitBlackjack();
        if (!state.ok) {
            QMessageBox::warning(this, "Ошибка", state.error);
            return;
        }

        balance = state.balanceAfter;
        renderBlackjackState(state);
        updateBalance();
        if (state.finished) {
            gameStarted = false;
            ui->result_2->setText(state.resultText);
            ui->pushButton_pick->setEnabled(false);
        }
    });

    connect(ui->pushButton_stop, &QPushButton::clicked, this, [=]() {
        if (!gameStarted) {
            return;
        }

        BlackjackResult state = backend->standBlackjack();
        if (!state.ok) {
            QMessageBox::warning(this, "Ошибка", state.error);
            return;
        }

        balance = state.balanceAfter;
        renderBlackjackState(state);
        updateBalance();
        gameStarted = false;
        ui->result_2->setText(state.resultText);
        ui->pushButton_pick->setEnabled(false);
    });

    connect(ui->pushButton_newgame_2, &QPushButton::clicked, this, [=]() {
        resetBlackjack();
    });
}

MainWindow::~MainWindow()
{
    delete leaderboardWindow;
    delete statsWindow;
    delete backend;
    delete ui;
}

void MainWindow::updateBalance()
{
    ui->balance->setText("Баланс: " + QString::number(balance));
    ui->balance_2->setText("Баланс: " + QString::number(balance));
    ui->balance_3->setText("Баланс: " + QString::number(balance));
}

void MainWindow::resetRulet()
{
    ui->bet_line->clear();
    ui->result_label->setText("Результат:");
    selectedColor.clear();
}

void MainWindow::resetBlackjack()
{
    QString error;
    backend->resetBlackjack(error);
    ui->lineEdit_2->clear();
    ui->ourCards_2->clear();
    ui->dilerCards_2->clear();
    ui->result_2->clear();
    ui->label_39->setText("Сумма очков:");
    ui->sumD->setText("Сумма очков:");
    gameStarted = false;
    ui->pushButton_pick->setEnabled(true);
}

QString MainWindow::cardToString(const BackendCard& card)
{
    QString symbols[4] = {"♦", "♥", "♠", "♣"};
    QString colors[4] = {"red", "red", "black", "black"};
    int suit = card.suit;
    if (suit < 0 || suit > 3) {
        suit = 0;
    }
    return "<span style='color:white;'>" + card.face + "</span><span style='color:" +
           colors[suit] + ";'>" + symbols[suit] + "</span>";
}

void MainWindow::renderBlackjackState(const BlackjackResult& state)
{
    QString p;
    for (const BackendCard& c : state.playerCards) {
        p += cardToString(c) + " ";
    }
    ui->ourCards_2->setText(p);
    ui->label_39->setText("Сумма очков: " + QString::number(state.playerSum));

    QString d;
    for (const BackendCard& c : state.dealerCards) {
        d += cardToString(c) + " ";
    }
    ui->dilerCards_2->setText(d);
    ui->sumD->setText("Сумма очков: " + QString::number(state.dealerSum));
}

bool MainWindow::authorizeUser()
{
    while (true) {
        AuthDialog dialog(this);
        if (dialog.exec() != QDialog::Accepted) {
            return false;
        }

        QString error;
        bool authOk = false;
        if (dialog.mode() == AuthDialog::Login) {
            authOk = backend->login(dialog.username(), dialog.password(), error);
        } else if (dialog.mode() == AuthDialog::Register) {
            authOk = backend->registerUser(dialog.username(), dialog.password(), error);
        }

        if (!authOk) {
            QMessageBox::critical(this, "Ошибка авторизации", error);
            continue;
        }

        ProfileData profile;
        if (!backend->fetchProfile(profile, error)) {
            QMessageBox::critical(this, "Ошибка профиля", error);
            continue;
        }
        currentUsername = profile.username;
        balance = profile.balance;
        return true;
    }
}

void MainWindow::showProfile()
{
    ProfileData profile;
    QString error;
    if (!backend->fetchProfile(profile, error)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось загрузить профиль: " + error);
        return;
    }
    currentUsername = profile.username;
    balance = profile.balance;
    updateBalance();

    QMessageBox profileBox(this);
    profileBox.setWindowTitle("Профиль");
    profileBox.setIcon(QMessageBox::Information);
    profileBox.setText(
        "Имя пользователя: " + currentUsername + "\n" +
        "Текущий баланс: " + QString::number(balance)
    );
    profileBox.setStyleSheet(
        "QMessageBox { background-color: #11221f; }"
        "QLabel { color: #f4d38c; font-size: 16px; }"
        "QPushButton {"
        "background: #d7b86e; color: #1c2c2a; border-radius: 8px; padding: 6px 12px; font-weight: 700;"
        "}"
    );
    profileBox.exec();
}

void MainWindow::logoutProfile()
{
    auto answer = QMessageBox::question(
        this,
        "Выход из профиля",
        "Вы действительно хотите выйти из текущего профиля?"
    );
    if (answer != QMessageBox::Yes) {
        return;
    }

    delete backend;
    backend = new BackendClient();

    resetRulet();
    resetBlackjack();
    ui->stackedWidget->setCurrentWidget(ui->page_main);
    currentUsername.clear();
    balance = 1000;
    updateBalance();

    if (!authorizeUser()) {
        close();
        return;
    }
    updateBalance();
    QMessageBox::information(this, "Профиль", "Вы вошли в новый профиль.");
}
