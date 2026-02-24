#pragma once
#include <QWidget>

class QComboBox;
class QVBoxLayout;
class QLabel;
class QPushButton;
class QSpinBox;

class StockInfoWidget : public QWidget {
    Q_OBJECT
public:
    StockInfoWidget(const QString &symbol, QWidget *parent = nullptr);

private slots:
    void updateChart();
    void trackStock();        
    void predictStock();      

private:
    QString stockSymbol;
    QComboBox *rangeSelector;
    QVBoxLayout *chartLayout;
    QLabel *infoLabel;         
    QPushButton *saveButton;   
    QPushButton *predictButton;
    QSpinBox *stepInput;       
    QLabel *predictionLabel;   
};
