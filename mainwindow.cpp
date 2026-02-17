#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QProcess>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow),
    timer(new QTimer(this))
{
    ui->setupUi(this);
    loadProcessList();

    series = new QLineSeries();
    chart = new QChart();
    chart->addSeries(series);
    chart->legend()->hide();

    axisX = new QValueAxis();
    axisX->setRange(0, 60);
    axisX->setLabelFormat("%d");

    axisY = new QValueAxis();
    axisY->setRange(0,1);
    axisY->setTitleText("CPU usage");
    axisY->setLabelFormat("%.2f");

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    ui->verticalLayout->addWidget(chartView);

    connect(timer, &QTimer::timeout,
            this, &MainWindow::updateCPU);

    connect(&usageMon, &UsageMon::cpuPointReady,
            this, &MainWindow::onCpuPoint);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadProcessList()
{
    ui->processListWidget->clear();

    QProcess ps;
    ps.start("ps", {"aux"});
    ps.waitForFinished();

    QString output = ps.readAllStandardOutput();
    QStringList lines = output.split('\n', Qt::SkipEmptyParts);

    for (int i = 1; i < lines.size(); ++i)
        ui->processListWidget->addItem(lines[i]);
}

void MainWindow::on_processListWidget_doubleClicked(
    const QModelIndex &index)
{
    QString text = index.data().toString();
    QStringList parts = text.split(' ', Qt::SkipEmptyParts);
    if (parts.size() < 2)
        return;

    currentPid = parts[1];

    series->clear();
    timeIndex = 0;

    timer->start(1000);
}

void MainWindow::updateCPU()
{
    if (!currentPid.isEmpty())
        usageMon.monitorCPU(currentPid.toStdString().c_str());
}

void MainWindow::onCpuPoint(double value)
{
    series->append(timeIndex++, value);

    if (timeIndex > 60)
        axisX->setRange(timeIndex - 60, timeIndex);
}
