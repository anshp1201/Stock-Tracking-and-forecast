#include "ChartHelper.h"
#include <QJsonArray>
#include <QJsonObject>
#include <QDateTime>
#include <QtCharts/QValueAxis>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChartView>
#include <QPainter> 

QChartView* ChartHelper::createChart(const QJsonObject& chartData, QWidget* parent) {
    auto* series = new QLineSeries();
    auto dates = chartData["dates"].toArray();
    auto prices = chartData["prices"].toArray();
    
    QVector<QDateTime> xData;
    QVector<double> yData;

    for (int i = 0; i < dates.size(); ++i) {
        QDateTime dt = QDateTime::fromString(dates[i].toString(), "yyyy-MM-dd");  
        series->append(dt.toMSecsSinceEpoch(), prices[i].toDouble());

        xData.append(dt);    // Store dates for X axis range adjustment
        yData.append(prices[i].toDouble());  // Store prices for Y axis range adjustment
    }

    auto* chart = new QChart();
    chart->legend()->hide();
    chart->addSeries(series);

    // Create and set up the X axis (dates)
    auto* axisX = new QDateTimeAxis();
    axisX->setFormat("dd MMM");  // Format for the dates on the X axis

    // Adjust the range of the X axis based on the actual data
    axisX->setRange(xData.first(), xData.last());

    // Create and set up the Y axis (prices)
    auto* axisY = new QValueAxis();
    
    // Adjust the range of the Y axis based on the min and max prices
    axisY->setRange(*std::min_element(yData.begin(), yData.end()), *std::max_element(yData.begin(), yData.end()));

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    
    series->attachAxis(axisX);
    series->attachAxis(axisY);

    // Create a QChartView to render the chart
    auto* view = new QChartView(chart, parent);
    view->setRenderHint(QPainter::Antialiasing);

    return view;
}
