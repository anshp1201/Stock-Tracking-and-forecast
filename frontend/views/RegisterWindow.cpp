#include "RegisterWindow.h"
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

RegisterWindow::RegisterWindow() {
    auto *layout = new QVBoxLayout(this);

    auto *username = new QLineEdit();
    auto *password = new QLineEdit();
    password->setEchoMode(QLineEdit::Password);
    auto *registerBtn = new QPushButton("Register");

    username->setPlaceholderText("Username");
    password->setPlaceholderText("Password");

    layout->addWidget(username);
    layout->addWidget(password);
    layout->addWidget(registerBtn);

    connect(registerBtn, &QPushButton::clicked, this, [=]() {
        QString user = username->text();
        QString pass = password->text();

        // Validate input (basic)
        if (user.isEmpty() || pass.isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Username and password cannot be empty");
            return;
        }

        // Prepare registration data
        QJsonObject payload;
        payload["username"] = user;
        payload["password"] = pass;

        // Set up the request
        QNetworkRequest req(QUrl(API_BASE_URL + "/register"));
        req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

        QNetworkAccessManager *mgr = new QNetworkAccessManager(this);
        QNetworkReply *reply = mgr->post(req, QJsonDocument(payload).toJson());

        // Handle response
        connect(reply, &QNetworkReply::finished, this, [=]() {
            auto data = reply->readAll();
            QJsonDocument doc = QJsonDocument::fromJson(data);

            if (doc.object().contains("message") && doc.object()["message"].toString() == "User registered") {
                QMessageBox::information(this, "Registration Successful", "You have successfully registered!");
                this->close();  // Close the registration window
            } else {
                QMessageBox::warning(this, "Registration Failed", "An error occurred during registration.");
            }
        });
    });
}
