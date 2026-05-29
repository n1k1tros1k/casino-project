#ifndef AUTHDIALOG_H
#define AUTHDIALOG_H

#include <QDialog>

class QStackedWidget;
class QLabel;
class QLineEdit;
class QPushButton;

class AuthDialog : public QDialog
{
    Q_OBJECT

public:
    enum AuthMode
    {
        None,
        Login,
        Register
    };

    explicit AuthDialog(QWidget* parent = nullptr);

    AuthMode mode() const;
    QString username() const;
    QString password() const;

private:
    AuthMode currentMode = None;
    QStackedWidget* stack = nullptr;
    QLabel* modeLabel = nullptr;
    QLineEdit* usernameEdit = nullptr;
    QLineEdit* passwordEdit = nullptr;
    QPushButton* submitButton = nullptr;

    void showForm(AuthMode mode);
};

#endif // AUTHDIALOG_H
