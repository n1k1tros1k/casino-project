#ifndef LEADERBOARDWINDOW_H
#define LEADERBOARDWINDOW_H

#include <QDialog>
#include "backend_client.h"

class QLabel;
class QTableWidget;
class QPushButton;

class LeaderboardWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LeaderboardWindow(BackendClient* backendClient, QWidget *parent = nullptr);
    void refreshData();

private:
    BackendClient* backend;
    QLabel* titleLabel;
    QLabel* infoLabel;
    QTableWidget* table;
    QPushButton* refreshButton;
    QPushButton* viewProfileButton;
    QPushButton* viewGamesButton;
    QPushButton* closeButton;

    void showSelectedProfile();
    void showSelectedGames();
};

#endif // LEADERBOARDWINDOW_H
