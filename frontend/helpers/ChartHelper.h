
#pragma once
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>
#include <QJsonObject>



class ChartHelper {
public:
    static QChartView* createChart(const QJsonObject& chartData, QWidget* parent = nullptr);
};
