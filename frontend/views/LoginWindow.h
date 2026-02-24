#pragma once

#include <QWidget>


class QLineEdit;
class QPushButton;
class LoginWindow : public QWidget {
    Q_OBJECT
public:
    LoginWindow();
private slots:
    void handleLogin();
private:
    QLineEdit *userInput, *passInput;
};
