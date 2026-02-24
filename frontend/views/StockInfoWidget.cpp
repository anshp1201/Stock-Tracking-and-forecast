#include "StockInfoWidget.h"
#include "../helpers/ChartHelper.h"
#include "../models/UserSession.h"
#include "../config.h"
#include <QVBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include <QMessageBox>
#include <QSpinBox>
#include <QLabel>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

StockInfoWidget::StockInfoWidget(const QString &symbol, QWidget *parent) 
    : QWidget(parent), stockSymbol(symbol) 
{
    auto *layout = new QVBoxLayout(this);

    rangeSelector = new QComboBox();
    rangeSelector->addItems({"1w", "1m", "3m", "6m", "1y", "3y"});
    chartLayout = new QVBoxLayout();

    layout->addWidget(rangeSelector);
    layout->addLayout(chartLayout);

    infoLabel = new QLabel("Loading stock info...");
    infoLabel->setWordWrap(true);
    layout->addWidget(infoLabel);

    stepInput = new QSpinBox();
    stepInput->setRange(1, 100);
    stepInput->setValue(10);
    layout->addWidget(stepInput);

    predictButton = new QPushButton("Predict");
    saveButton = new QPushButton("Save");
    layout->addWidget(predictButton);
    layout->addWidget(saveButton);

    predictionLabel = new QLabel();
    predictionLabel->setWordWrap(true);
    layout->addWidget(predictionLabel);

    connect(rangeSelector, &QComboBox::currentTextChanged, this, &StockInfoWidget::updateChart);
    connect(saveButton, &QPushButton::clicked, this, &StockInfoWidget::trackStock);
    connect(predictButton, &QPushButton::clicked, this, &StockInfoWidget::predictStock);

    updateChart();

    QNetworkAccessManager *infoMgr = new QNetworkAccessManager(this);
    QString infoUrl = API_BASE_URL + "/stock_info?symbol=" + stockSymbol;
    QNetworkReply *infoReply = infoMgr->get(QNetworkRequest(QUrl(infoUrl)));

    connect(infoReply, &QNetworkReply::finished, this, [=]() {
        QJsonObject info = QJsonDocument::fromJson(infoReply->readAll()).object();

        if (info.contains("error")) {
            infoLabel->setText("Stock info could not be fetched.");
        } else {
            QString details = QString("Name: %1\nSector: %2\nIndustry: %3\nMarket Cap: %4")
                .arg(info["Name"].toString())
                .arg(info["Sector"].toString())
                .arg(info["Industry"].toString())
                .arg(info["MarketCapitalization"].toString());
            infoLabel->setText(details);
        }
        infoReply->deleteLater();
    });
}

void StockInfoWidget::updateChart() {
    QString url = API_BASE_URL + "/chart?symbol=" + stockSymbol + "&range=" + rangeSelector->currentText();
    QNetworkAccessManager *mgr = new QNetworkAccessManager(this);
    QNetworkReply *reply = mgr->get(QNetworkRequest(QUrl(url)));

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QJsonObject data = QJsonDocument::fromJson(reply->readAll()).object();

        QLayoutItem *item;
        while ((item = chartLayout->takeAt(0))) {
            delete item->widget();
            delete item;
        }

        if (data.contains("dates") && data.contains("prices")) {
            chartLayout->addWidget(ChartHelper::createChart(data, this));
        } else {
            chartLayout->addWidget(new QLabel("Chart data not available."));
        }

        reply->deleteLater();
    });
}

void StockInfoWidget::trackStock() {
    QJsonObject payload;
    payload["username"] = UserSession::username;
    payload["symbol"] = stockSymbol;

    QNetworkRequest req(QUrl(API_BASE_URL + "/track"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkAccessManager *mgr = new QNetworkAccessManager(this);
    QNetworkReply *reply = mgr->post(req, QJsonDocument(payload).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {
        auto json = QJsonDocument::fromJson(reply->readAll()).object();
        QString msg = json.contains("message") ? json["message"].toString() : "Failed to save.";
        QMessageBox::information(this, "Save", msg);
        reply->deleteLater();
    });
}

void StockInfoWidget::predictStock() {
    int steps = stepInput->value();
    QString url = API_BASE_URL + "/predict?symbol=" + stockSymbol + "&steps=" + QString::number(steps);
    QNetworkAccessManager *mgr = new QNetworkAccessManager(this);
    QNetworkReply *reply = mgr->get(QNetworkRequest(QUrl(url)));

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QJsonObject result = QJsonDocument::fromJson(reply->readAll()).object();
        QJsonArray preds = result["predictions"].toArray();
        QString predText = "Predictions:\n";
        for (const auto &val : preds)
            predText += QString::number(val.toDouble()) + "\n";
        predictionLabel->setText(predText);
        reply->deleteLater();
    });
}
