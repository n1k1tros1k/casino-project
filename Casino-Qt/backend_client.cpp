#include "backend_client.h"

#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QByteArray>
#include <QSslSocket>
#include <QSslError>
#include <QtGlobal>

BackendClient::BackendClient()
{
    baseUrl = qEnvironmentVariable("CASINO_API_BASE", "https://casino.nightmirror.ru/api");
    network = new QNetworkAccessManager();
    if (baseUrl.startsWith("https://") && !QSslSocket::supportsSsl()) {
        tlsSupported = false;
        tlsErrorMessage =
            "TLS не поддерживается в текущей сборке Qt. "
            "Переустановите Qt с SSL/TLS поддержкой или укажите CASINO_API_BASE на http.";
    }
}

BackendClient::~BackendClient()
{
    delete network;
}

bool BackendClient::login(const QString& username, const QString& password, QString& error)
{
    QJsonObject body;
    body["username"] = username.trimmed();
    body["password"] = password;

    QJsonValue loginData;
    int statusCode = 0;
    if (!postJson("/auth/login", QJsonDocument(body).toJson(QJsonDocument::Compact), loginData, statusCode, error)) {
        return false;
    }
    token = loginData.toObject().value("token").toString();
    if (token.isEmpty()) {
        error = "JWT token is missing";
        return false;
    }
    return true;
}

bool BackendClient::registerUser(const QString& username, const QString& password, QString& error)
{
    QJsonObject body;
    body["username"] = username.trimmed();
    body["password"] = password;

    QJsonValue data;
    int statusCode = 0;
    if (!postJson("/auth/register", QJsonDocument(body).toJson(QJsonDocument::Compact), data, statusCode, error)) {
        return false;
    }
    token = data.toObject().value("token").toString();
    if (token.isEmpty()) {
        error = "JWT token is missing";
        return false;
    }
    return true;
}

bool BackendClient::fetchProfile(ProfileData& outProfile, QString& error)
{
    QJsonValue data;
    int statusCode = 0;
    if (!getJson("/profile", data, statusCode, error)) {
        return false;
    }
    QJsonObject obj = data.toObject();
    outProfile.username = obj.value("username").toString();
    outProfile.balance = obj.value("balance").toInt();
    return true;
}

RouletteResult BackendClient::spinRoulette(int bet, const QString& color)
{
    RouletteResult result;
    QJsonObject body;
    body["bet"] = bet;
    body["color"] = color;

    QJsonValue data;
    int statusCode = 0;
    QString error;
    if (!postJson("/games/roulette/spin", QJsonDocument(body).toJson(QJsonDocument::Compact), data, statusCode, error)) {
        result.error = error;
        return result;
    }

    QJsonObject obj = data.toObject();
    result.ok = true;
    result.resultColor = obj.value("resultColor").toString();
    result.payout = obj.value("payout").toInt();
    result.profit = obj.value("profit").toInt();
    result.balanceAfter = obj.value("balanceAfter").toInt();
    result.message = obj.value("message").toString();
    return result;
}

BlackjackResult BackendClient::startBlackjack(int bet)
{
    QJsonObject body;
    body["bet"] = bet;
    QJsonValue data;
    int statusCode = 0;
    QString error;
    if (!postJson("/games/blackjack/start", QJsonDocument(body).toJson(QJsonDocument::Compact), data, statusCode, error)) {
        BlackjackResult result;
        result.error = error;
        return result;
    }
    return parseBlackjack(data);
}

BlackjackResult BackendClient::hitBlackjack()
{
    QJsonValue data;
    int statusCode = 0;
    QString error;
    if (!postJson("/games/blackjack/hit", QByteArray("{}"), data, statusCode, error)) {
        BlackjackResult result;
        result.error = error;
        return result;
    }
    return parseBlackjack(data);
}

BlackjackResult BackendClient::standBlackjack()
{
    QJsonValue data;
    int statusCode = 0;
    QString error;
    if (!postJson("/games/blackjack/stand", QByteArray("{}"), data, statusCode, error)) {
        BlackjackResult result;
        result.error = error;
        return result;
    }
    return parseBlackjack(data);
}

bool BackendClient::resetBlackjack(QString& error)
{
    QJsonValue data;
    int statusCode = 0;
    return postJson("/games/blackjack/reset", QByteArray("{}"), data, statusCode, error);
}

bool BackendClient::fetchStatsSummary(StatsSummary& outSummary, QString& error)
{
    QJsonValue data;
    int statusCode = 0;
    if (!getJson("/stats/summary", data, statusCode, error)) {
        return false;
    }
    QJsonObject obj = data.toObject();
    outSummary.totalGames = obj.value("totalGames").toInt();
    outSummary.wins = obj.value("wins").toInt();
    outSummary.losses = obj.value("losses").toInt();
    outSummary.totalProfit = obj.value("totalProfit").toInt();
    outSummary.biggestWin = obj.value("biggestWin").toInt();
    outSummary.biggestLoss = obj.value("biggestLoss").toInt();
    outSummary.winRate = obj.value("winRate").toDouble();
    return true;
}

bool BackendClient::fetchHistory(QList<HistoryItem>& outItems, int limit, QString& error)
{
    QJsonValue data;
    int statusCode = 0;
    if (!getJson("/stats/history?limit=" + QString::number(limit), data, statusCode, error)) {
        return false;
    }
    QJsonArray arr = data.toArray();
    outItems.clear();
    for (const QJsonValue& item : arr) {
        QJsonObject obj = item.toObject();
        HistoryItem row;
        row.gameType = obj.value("gameType").toString();
        row.bet = obj.value("bet").toInt();
        row.payout = obj.value("payout").toInt();
        row.profit = obj.value("profit").toInt();
        row.balanceAfter = obj.value("balanceAfter").toInt();
        row.createdAt = obj.value("createdAt").toString();
        outItems.append(row);
    }
    return true;
}

bool BackendClient::fetchLeaderboard(QList<LeaderboardItem>& outItems, int limit, QString& error)
{
    QJsonValue data;
    int statusCode = 0;
    if (!getJson("/stats/leaderboard?limit=" + QString::number(limit), data, statusCode, error)) {
        return false;
    }
    QJsonArray arr = data.toArray();
    outItems.clear();
    for (const QJsonValue& item : arr) {
        QJsonObject obj = item.toObject();
        LeaderboardItem row;
        row.rank = obj.value("rank").toInt();
        row.username = obj.value("username").toString();
        row.totalProfit = obj.value("totalProfit").toInt();
        row.totalGames = obj.value("totalGames").toInt();
        row.wins = obj.value("wins").toInt();
        row.winRate = obj.value("winRate").toDouble();
        outItems.append(row);
    }
    return true;
}

bool BackendClient::fetchPublicProfile(const QString& username, PublicPlayerProfile& outProfile, QString& error)
{
    QJsonValue data;
    int statusCode = 0;
    QString encodedUsername = QString::fromUtf8(QUrl::toPercentEncoding(username));
    if (!getJson("/stats/player/" + encodedUsername, data, statusCode, error)) {
        return false;
    }
    QJsonObject obj = data.toObject();
    outProfile.username = obj.value("username").toString();
    outProfile.balance = obj.value("balance").toInt();
    outProfile.totalGames = obj.value("totalGames").toInt();
    outProfile.wins = obj.value("wins").toInt();
    outProfile.losses = obj.value("losses").toInt();
    outProfile.totalProfit = obj.value("totalProfit").toInt();
    outProfile.biggestWin = obj.value("biggestWin").toInt();
    outProfile.biggestLoss = obj.value("biggestLoss").toInt();
    outProfile.winRate = obj.value("winRate").toDouble();
    return true;
}

bool BackendClient::fetchPlayerHistory(const QString& username, QList<HistoryItem>& outItems, int limit, QString& error)
{
    QJsonValue data;
    int statusCode = 0;
    QString encodedUsername = QString::fromUtf8(QUrl::toPercentEncoding(username));
    if (!getJson("/stats/player/" + encodedUsername + "/history?limit=" + QString::number(limit), data, statusCode, error)) {
        return false;
    }
    QJsonArray arr = data.toArray();
    outItems.clear();
    for (const QJsonValue& item : arr) {
        QJsonObject obj = item.toObject();
        HistoryItem row;
        row.gameType = obj.value("gameType").toString();
        row.bet = obj.value("bet").toInt();
        row.payout = obj.value("payout").toInt();
        row.profit = obj.value("profit").toInt();
        row.balanceAfter = obj.value("balanceAfter").toInt();
        row.createdAt = obj.value("createdAt").toString();
        outItems.append(row);
    }
    return true;
}

bool BackendClient::postJson(const QString& path, const QByteArray& body, QJsonValue& outData, int& statusCode, QString& error)
{
    if (!tlsSupported) {
        error = tlsErrorMessage;
        return false;
    }

    QNetworkRequest request(QUrl(baseUrl + path));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    if (!token.isEmpty()) {
        request.setRawHeader("Authorization", QByteArray("Bearer ") + token.toUtf8());
    }

    QNetworkReply* reply = network->post(request, body);
    QObject::connect(reply, &QNetworkReply::sslErrors, reply, [reply](const QList<QSslError>&) {
        reply->ignoreSslErrors();
    });
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QByteArray raw = reply->readAll();
    bool success = reply->error() == QNetworkReply::NoError && statusCode >= 200 && statusCode < 300;
    if (success) {
        if (!raw.isEmpty()) {
            outData = QJsonDocument::fromJson(raw).isArray()
                ? QJsonValue(QJsonDocument::fromJson(raw).array())
                : QJsonValue(QJsonDocument::fromJson(raw).object());
        } else {
            outData = QJsonValue();
        }
        reply->deleteLater();
        return true;
    }

    if (statusCode >= 300 && statusCode < 400) {
        QUrl redirection = reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
        if (!redirection.isEmpty()) {
            QString location = redirection.toString();
            if (location.startsWith("https://") && !QSslSocket::supportsSsl()) {
                error = "Сервер перенаправляет на HTTPS, но в этой сборке Qt нет TLS/SSL. "
                        "Нужен Qt с SSL поддержкой или сервер без редиректа на HTTPS.";
            } else {
                error = "Сервер вернул редирект: " + location;
            }
        }
    }

    if (error.isEmpty() && reply->error() == QNetworkReply::NoError && statusCode >= 400) {
        error = extractError(raw);
        if (error.isEmpty()) {
            error = "HTTP error: " + QString::number(statusCode);
        }
    }

    if (error.isEmpty()) {
        error = extractError(raw);
    }
    if (error.isEmpty() && reply->error() != QNetworkReply::NoError) {
        error = reply->errorString();
    }
    if (error.isEmpty()) {
        error = "HTTP error: " + QString::number(statusCode);
    }
    reply->deleteLater();
    return false;
}

bool BackendClient::getJson(const QString& path, QJsonValue& outData, int& statusCode, QString& error)
{
    if (!tlsSupported) {
        error = tlsErrorMessage;
        return false;
    }

    QNetworkRequest request(QUrl(baseUrl + path));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    if (!token.isEmpty()) {
        request.setRawHeader("Authorization", QByteArray("Bearer ") + token.toUtf8());
    }

    QNetworkReply* reply = network->get(request);
    QObject::connect(reply, &QNetworkReply::sslErrors, reply, [reply](const QList<QSslError>&) {
        reply->ignoreSslErrors();
    });
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QByteArray raw = reply->readAll();
    bool success = reply->error() == QNetworkReply::NoError && statusCode >= 200 && statusCode < 300;
    if (success) {
        if (QJsonDocument::fromJson(raw).isArray()) {
            outData = QJsonDocument::fromJson(raw).array();
        } else {
            outData = QJsonDocument::fromJson(raw).object();
        }
        reply->deleteLater();
        return true;
    }

    if (statusCode >= 300 && statusCode < 400) {
        QUrl redirection = reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
        if (!redirection.isEmpty()) {
            QString location = redirection.toString();
            if (location.startsWith("https://") && !QSslSocket::supportsSsl()) {
                error = "Сервер перенаправляет на HTTPS, но в этой сборке Qt нет TLS/SSL. "
                        "Нужен Qt с SSL поддержкой или сервер без редиректа на HTTPS.";
            } else {
                error = "Сервер вернул редирект: " + location;
            }
        }
    }

    if (error.isEmpty() && reply->error() == QNetworkReply::NoError && statusCode >= 400) {
        error = extractError(raw);
        if (error.isEmpty()) {
            error = "HTTP error: " + QString::number(statusCode);
        }
    }

    if (error.isEmpty()) {
        error = extractError(raw);
    }
    if (error.isEmpty() && reply->error() != QNetworkReply::NoError) {
        error = reply->errorString();
    }
    if (error.isEmpty()) {
        error = "HTTP error: " + QString::number(statusCode);
    }
    reply->deleteLater();
    return false;
}

QString BackendClient::extractError(const QByteArray& body) const
{
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(body, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        return QString::fromUtf8(body).trimmed();
    }
    QJsonObject obj = doc.object();
    if (obj.contains("error")) {
        return obj.value("error").toString();
    }
    for (auto it = obj.constBegin(); it != obj.constEnd(); ++it) {
        if (it.value().isString()) {
            return it.value().toString();
        }
    }
    return QString();
}

BlackjackResult BackendClient::parseBlackjack(const QJsonValue& data) const
{
    BlackjackResult result;
    QJsonObject obj = data.toObject();
    QJsonArray player = obj.value("playerCards").toArray();
    QJsonArray dealer = obj.value("dealerCards").toArray();

    for (const QJsonValue& cardValue : player) {
        QJsonObject c = cardValue.toObject();
        BackendCard card;
        card.suit = c.value("suit").toInt();
        card.value = c.value("value").toInt();
        card.face = c.value("face").toString();
        result.playerCards.append(card);
    }
    for (const QJsonValue& cardValue : dealer) {
        QJsonObject c = cardValue.toObject();
        BackendCard card;
        card.suit = c.value("suit").toInt();
        card.value = c.value("value").toInt();
        card.face = c.value("face").toString();
        result.dealerCards.append(card);
    }

    result.playerSum = obj.value("playerSum").toInt();
    result.dealerSum = obj.value("dealerSum").toInt();
    result.finished = obj.value("finished").toBool();
    result.resultText = obj.value("resultText").toString();
    result.balanceAfter = obj.value("balanceAfter").toInt();
    result.ok = true;
    return result;
}
