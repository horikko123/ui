#include <QApplication>
#include <QMainWindow>
#include <QPainter>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    auto *series = new QLineSeries();
    series->setName("Measurements");
    series->append(1, 3);
    series->append(2, 7);
    series->append(3, 4);
    series->append(4, 9);
    series->append(5, 6);
    series->append(6, 10);

    auto *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Sample Chart");
    chart->createDefaultAxes();
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    if (auto *axisX = qobject_cast<QValueAxis *>(chart->axes(Qt::Horizontal).first()))
        axisX->setTitleText("X axis");
    if (auto *axisY = qobject_cast<QValueAxis *>(chart->axes(Qt::Vertical).first()))
        axisY->setTitleText("Y axis");

    auto *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    QMainWindow window;
    window.setWindowTitle("Chart App");
    window.setCentralWidget(chartView);
    window.resize(800, 600);
    window.show();

    return app.exec();
}
