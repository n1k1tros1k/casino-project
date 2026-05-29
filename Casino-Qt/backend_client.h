#ifndef BACKEND_CLIENT_H
#define BACKEND_CLIENT_H

#include <QString>
#include <QList>

struct BackendCard
{
    int suit = 0;
    int value = 0;
    QString face;
};

struct RouletteResult
{
    bool ok = false;
    QString error;
    QString resultColor;
    int payout = 0;
    int profit = 0;
    int balanceAfter = 0;
    QString message;
};

struct BlackjackResult
{
    bool ok = false;
    QString error;
    QList<BackendCard> playerCards;
    QList<BackendCard> dealerCards;
    int playerSum = 0;
    int dealerSum = 0;
    bool finished = false;
    QString resultText;
    int balanceAfter = 0;
};

struct StatsSummary
{
    int totalGames = 0;
    int wins = 0;
    int losses = 0;
    int totalProfit = 0;
    int biggestWin = 0;
    int biggestLoss = 0;
    double winRate = 0.0;
};

struct HistoryItem
{
    QString gameType;
    int bet = 0;
    int payout = 0;
    int profit = 0;
    int balanceAfter = 0;
    QString createdAt;
};

struct LeaderboardItem
{
    int rank = 0;
    QString username;
    int totalProfit = 0;
    int totalGames = 0;
    int wins = 0;
    double winRate = 0.0;
};

struct PublicPlayerProfile
{
    QString username;
    int balance = 0;
    int totalGames = 0;
    int wins = 0;
    int losses = 0;
    int totalProfit = 0;
    int biggestWin = 0;
    int biggestLoss = 0;
    double winRate = 0.0;
};

struct ProfileData
{
    QString username;
    int balance = 0;
};

class QNetworkAccessManager;
class QJsonValue;

class BackendClient
{
public:
    BackendClient();
    ~BackendClient();

    bool login(const QString& username, const QString& password, QString& error);
    bool registerUser(const QString& username, const QString& password, QString& error);
    bool fetchProfile(ProfileData& outProfile, QString& error);

    RouletteResult spinRoulette(int bet, const QString& color);
    BlackjackResult startBlackjack(int bet);
    BlackjackResult hitBlackjack();
    BlackjackResult standBlackjack();
    bool resetBlackjack(QString& error);

    bool fetchStatsSummary(StatsSummary& outSummary, QString& error);
    bool fetchHistory(QList<HistoryItem>& outItems, int limit, QString& error);
    bool fetchLeaderboard(QList<LeaderboardItem>& outItems, int limit, QString& error);
    bool fetchPublicProfile(const QString& username, PublicPlayerProfile& outProfile, QString& error);
    bool fetchPlayerHistory(const QString& username, QList<HistoryItem>& outItems, int limit, QString& error);

private:
    QString baseUrl;
    QString token;
    QNetworkAccessManager* network = nullptr;
    bool tlsSupported = true;
    QString tlsErrorMessage;

    bool postJson(const QString& path, const QByteArray& body, QJsonValue& outData, int& statusCode, QString& error);
    bool getJson(const QString& path, QJsonValue& outData, int& statusCode, QString& error);
    QString extractError(const QByteArray& body) const;
    BlackjackResult parseBlackjack(const QJsonValue& data) const;
};

#endif // BACKEND_CLIENT_H
