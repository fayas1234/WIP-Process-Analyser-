#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QtCharts>

#include "usagemonitor.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void loadProcessList();
    void on_processListWidget_doubleClicked(const QModelIndex &index);
    void updateCPU();
    void onCpuPoint(double value);

private:
    Ui::MainWindow *ui;

    UsageMon usageMon;
    QString currentPid;
    QTimer *timer;

    QChart *chart;
    QLineSeries *series;
    QValueAxis *axisX;
    QValueAxis *axisY;
    int timeIndex = 0;
};

#endif
