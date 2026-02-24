#include "MainWindow.h"
#include "StockInfoWidget.h"
#include "../models/UserSession.h"
#include "../helpers/NetworkManager.h"
#include "../config.h"

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QListWidget>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>

MainWindow::MainWindow() {
    auto *central = new QWidget();
    auto *mainLayout = new QVBoxLayout(central);

    auto *topBar = new QHBoxLayout();
    //QPushButton *menuButton = new QPushButton("Menu");

    //searchButton = new QPushButton("Search");
    searchBar = new QLineEdit();  
    searchBar->setPlaceholderText("Search for a stock..."); 
    searchBar->setClearButtonEnabled(true);  

    //topBar->addWidget(menuButton);
    topBar->addWidget(searchBar);
    topBar->addStretch();
    mainLayout->addLayout(topBar);

    auto *bodyLayout = new QHBoxLayout();
    sidebar = new QListWidget();
    stack = new QStackedWidget();

    bodyLayout->addWidget(sidebar);
    bodyLayout->addWidget(stack);
    mainLayout->addLayout(bodyLayout);

    QLabel *defaultLabel = new QLabel("Please search for a stock to begin.");
    defaultLabel->setAlignment(Qt::AlignCenter);
    stack->addWidget(defaultLabel);

    setCentralWidget(central);

    connect(sidebar, &QListWidget::itemClicked, this, [=](QListWidgetItem *item) {
        QString symbol = item->text();
        auto *info = new StockInfoWidget(symbol);
        stack->addWidget(info);
        stack->setCurrentWidget(info);
    });

    connect(searchBar, &QLineEdit::returnPressed, this, &MainWindow::showSearchScreen);

    loadTrackedStocks();
}

void MainWindow::showSearchScreen() {
    QString query = searchBar->text().trimmed();  
    if (query.isEmpty()) return;                 

    auto *info = new StockInfoWidget(query);     
    stack->addWidget(info);                      
    stack->setCurrentWidget(info);  
}

void MainWindow::loadTrackedStocks() {
    QString url = API_BASE_URL + "/tracked?username=" + UserSession::username;
    QNetworkRequest request{QUrl(url)};

    QNetworkReply *reply = NetworkManager::instance()->getManager()->get(request);

    connect(reply, &QNetworkReply::finished, [=]() {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        QJsonArray arr = doc.array();
        sidebar->clear();
        for (const auto &val : arr)
            sidebar->addItem(val.toString());
        reply->deleteLater();
    });
}

void MainWindow::closeEvent(QCloseEvent *event) {
    UserSession::username = "";
    QMainWindow::closeEvent(event);
}
