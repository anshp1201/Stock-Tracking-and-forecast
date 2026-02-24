#include "LoginWindow.h"
#include "MainWindow.h"
#include "RegisterWindow.h"
#include "../models/UserSession.h"
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include "../config.h"

LoginWindow::LoginWindow() {
    auto *layout = new QVBoxLayout(this);

    userInput = new QLineEdit();
    userInput->setPlaceholderText("Username");

    passInput = new QLineEdit();
    passInput->setPlaceholderText("Password");
    passInput->setEchoMode(QLineEdit::Password);

    auto *loginBtn = new QPushButton("Login");
    auto *registerBtn = new QPushButton("Register");

    layout->addWidget(userInput);
    layout->addWidget(passInput);
    layout->addWidget(loginBtn);
    layout->addWidget(registerBtn);

    connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::handleLogin);

    connect(registerBtn, &QPushButton::clicked, this, [=]() {
        auto *regWin = new RegisterWindow();
        regWin->show();
    });
}

void LoginWindow::handleLogin() {
    QJsonObject payload;
    payload["username"] = userInput->text();
    payload["password"] = passInput->text();

    QNetworkRequest req(QUrl(API_BASE_URL + "/login"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkAccessManager *mgr = new QNetworkAccessManager(this);
    QNetworkReply *reply = mgr->post(req, QJsonDocument(payload).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {
        auto data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);

        if (doc.object().contains("message")) {
            UserSession::username = userInput->text();
            auto *mainWin = new MainWindow();
            mainWin->show();
            this->close();
        } else {
            QMessageBox::warning(this, "Login Failed", "Invalid credentials");
        }
    });
}
