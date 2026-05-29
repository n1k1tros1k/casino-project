#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "backend_client.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QPushButton;
class StatsWindow;
class LeaderboardWindow;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QPushButton *statsButton = nullptr;
    QPushButton *profileButton = nullptr;
    QPushButton *logoutButton = nullptr;
    QPushButton *leaderboardButton = nullptr;
    StatsWindow *statsWindow = nullptr;
    LeaderboardWindow *leaderboardWindow = nullptr;
    BackendClient* backend = nullptr;

    QString currentUsername;
    int balance = 1000;
    int currentBet = 0;
    bool gameStarted = false;
    QString selectedColor;

    void updateBalance();
    void resetRulet();
    void resetBlackjack();
    QString cardToString(const BackendCard& card);
    void renderBlackjackState(const BlackjackResult& state);
    bool authorizeUser();
    void showProfile();
    void logoutProfile();
};

#endif // MAINWINDOW_H
