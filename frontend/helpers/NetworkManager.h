#pragma once

#include <QObject>
#include <QNetworkAccessManager>

class NetworkManager : public QObject {
    Q_OBJECT
public:
    static NetworkManager* instance();
    QNetworkAccessManager* getManager();

private:
    explicit NetworkManager(QObject *parent = nullptr);
    static NetworkManager* _instance;
    QNetworkAccessManager* manager;
};
