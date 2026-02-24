#include "NetworkManager.h"

NetworkManager* NetworkManager::_instance = nullptr;

NetworkManager::NetworkManager(QObject *parent)
    : QObject(parent), manager(new QNetworkAccessManager(this)) {}

NetworkManager* NetworkManager::instance() {
    if (!_instance){
        _instance = new NetworkManager();}
    return _instance;
}

QNetworkAccessManager* NetworkManager::getManager() {
    return manager;
}
