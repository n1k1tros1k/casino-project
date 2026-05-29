#include "authdialog.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

AuthDialog::AuthDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Добро пожаловать");
    setFixedSize(460, 320);
    setModal(true);

    stack = new QStackedWidget(this);

    QWidget* choicePage = new QWidget(this);
    QVBoxLayout* choiceLayout = new QVBoxLayout(choicePage);
    choiceLayout->setContentsMargins(24, 24, 24, 24);
    choiceLayout->setSpacing(14);

    QLabel* title = new QLabel("Casino Online", choicePage);
    title->setAlignment(Qt::AlignCenter);
    QPushButton* loginButton = new QPushButton("Войти", choicePage);
    QPushButton* registerButton = new QPushButton("Зарегистрироваться", choicePage);
    QLabel* subtitle = new QLabel("Выберите действие для продолжения", choicePage);
    subtitle->setAlignment(Qt::AlignCenter);

    choiceLayout->addWidget(title);
    choiceLayout->addWidget(subtitle);
    choiceLayout->addStretch(1);
    choiceLayout->addWidget(loginButton);
    choiceLayout->addWidget(registerButton);
    choiceLayout->addStretch(1);

    QWidget* formPage = new QWidget(this);
    QVBoxLayout* formLayout = new QVBoxLayout(formPage);
    formLayout->setContentsMargins(24, 24, 24, 24);
    formLayout->setSpacing(10);

    modeLabel = new QLabel(formPage);
    modeLabel->setAlignment(Qt::AlignCenter);
    QLabel* loginLabel = new QLabel("Логин", formPage);
    usernameEdit = new QLineEdit(formPage);
    QLabel* passLabel = new QLabel("Пароль", formPage);
    passwordEdit = new QLineEdit(formPage);
    passwordEdit->setEchoMode(QLineEdit::Password);

    QHBoxLayout* actions = new QHBoxLayout();
    QPushButton* backButton = new QPushButton("Назад", formPage);
    submitButton = new QPushButton(formPage);
    actions->addWidget(backButton);
    actions->addWidget(submitButton);

    formLayout->addWidget(modeLabel);
    formLayout->addSpacing(6);
    formLayout->addWidget(loginLabel);
    formLayout->addWidget(usernameEdit);
    formLayout->addWidget(passLabel);
    formLayout->addWidget(passwordEdit);
    formLayout->addStretch(1);
    formLayout->addLayout(actions);

    stack->addWidget(choicePage);
    stack->addWidget(formPage);

    QVBoxLayout* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->addWidget(stack);

    setStyleSheet(
        "QDialog {"
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #101c1b, stop:1 #1b2f2d);"
        "border: 2px solid #d7b86e;"
        "}"
        "QLabel {"
        "color: #f7df9d;"
        "font-size: 17px;"
        "font-weight: 700;"
        "}"
        "QLineEdit {"
        "background: rgba(0,0,0,0.35);"
        "border: 1px solid #d7b86e;"
        "border-radius: 8px;"
        "padding: 8px;"
        "color: white;"
        "font-size: 15px;"
        "}"
        "QPushButton {"
        "background: #d7b86e;"
        "border: none;"
        "border-radius: 10px;"
        "padding: 10px;"
        "color: #11201f;"
        "font-size: 16px;"
        "font-weight: 700;"
        "}"
        "QPushButton:hover {"
        "background: #efcf83;"
        "}"
    );

    connect(loginButton, &QPushButton::clicked, this, [this]() {
        showForm(Login);
    });
    connect(registerButton, &QPushButton::clicked, this, [this]() {
        showForm(Register);
    });
    connect(backButton, &QPushButton::clicked, this, [this]() {
        stack->setCurrentIndex(0);
        currentMode = None;
        usernameEdit->clear();
        passwordEdit->clear();
    });
    connect(submitButton, &QPushButton::clicked, this, [this]() {
        if (usernameEdit->text().trimmed().isEmpty() || passwordEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Заполните логин и пароль.");
            return;
        }
        accept();
    });
}

AuthDialog::AuthMode AuthDialog::mode() const
{
    return currentMode;
}

QString AuthDialog::username() const
{
    return usernameEdit->text().trimmed();
}

QString AuthDialog::password() const
{
    return passwordEdit->text();
}

void AuthDialog::showForm(AuthMode mode)
{
    currentMode = mode;
    if (mode == Login) {
        modeLabel->setText("Вход в аккаунт");
        submitButton->setText("Войти");
    } else {
        modeLabel->setText("Регистрация аккаунта");
        submitButton->setText("Создать аккаунт");
    }
    stack->setCurrentIndex(1);
    usernameEdit->setFocus();
}
