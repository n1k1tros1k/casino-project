#ifndef STATSWINDOW_H
#define STATSWINDOW_H

#include <QDialog>
#include "backend_client.h"

class QLabel;
class QListWidget;
class QPushButton;

class StatsWindow : public QDialog
{
    Q_OBJECT

public:
    StatsWindow(BackendClient* backendClient, QWidget *parent = nullptr);
    void refreshData();

private:
    BackendClient* backend;

    QLabel* titleLabel;
    QLabel* totalGamesLabel;
    QLabel* winsLabel;
    QLabel* lossesLabel;
    QLabel* winRateLabel;
    QLabel* profitLabel;
    QLabel* biggestWinLabel;
    QLabel* biggestLossLabel;
    QListWidget* historyList;
    QPushButton* closeButton;
};

#endif // STATSWINDOW_H
