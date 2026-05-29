#include "mainwindow.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QByteArray>

static void prependPath(const QString& dirPath)
{
    QByteArray current = qgetenv("PATH");
    QByteArray add = QDir::toNativeSeparators(dirPath).toUtf8();
    if (!current.contains(add)) {
        if (!current.isEmpty()) {
            current.prepend(";");
        }
        current.prepend(add);
        qputenv("PATH", current);
    }
}

static void addPathIfHasSsl(const QString& dirPath)
{
    QFileInfo sslFile(QDir(dirPath).filePath("libssl-1_1-x64.dll"));
    QFileInfo cryptoFile(QDir(dirPath).filePath("libcrypto-1_1-x64.dll"));
    if (!sslFile.exists() || !cryptoFile.exists()) {
        return;
    }
    prependPath(dirPath);
}

int main(int argc, char *argv[])
{
    qputenv("CASINO_API_BASE", "http://casino.nightmirror.ru/api");

    QString appDir = QFileInfo(QString::fromLocal8Bit(argv[0])).absolutePath();
    addPathIfHasSsl(appDir);
    QString sslDir = qEnvironmentVariable("CASINO_OPENSSL_DIR");
    if (!sslDir.isEmpty()) {
        addPathIfHasSsl(sslDir);
    }

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
