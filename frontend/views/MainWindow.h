

#pragma once
#include <QMainWindow>
#include <QLineEdit>


class QListWidget;
class QStackedWidget;
class QPushButton;


class MainWindow : public QMainWindow {
     Q_OBJECT
    public:
        MainWindow();
    protected:
        void closeEvent(QCloseEvent *event) override;
    private slots:
        void showSearchScreen();
        void loadTrackedStocks();
    private:
        QListWidget *sidebar;
        QStackedWidget *stack;
        QPushButton *searchButton;
        QLineEdit *searchBar; 

};