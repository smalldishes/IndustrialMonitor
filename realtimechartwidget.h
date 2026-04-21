#ifndef REALTIMECHARTWIDGET_H
#define REALTIMECHARTWIDGET_H

#include <QWidget>
#include <QtCharts>
#include<QLineSeries>
#include<QDateTimeAxis>
#include<QChartView>

QT_CHARTS_USE_NAMESPACE
class RealTimeChartWidget : public QWidget
{
    Q_OBJECT
public:
    explicit RealTimeChartWidget(QWidget *parent = nullptr);
    void appendDataPoint(const QDateTime xtamp,double value);

signals:

public slots:
    void updateChart();
private:
    QChartView *m_chartView;
    QChart *m_chart;
    QLineSeries *m_series;

    QDateTimeAxis *m_axisX;   // X轴：时间
    QValueAxis *m_axisY;       // Y轴：数值
    int m_maxPoints;

};

#endif // REALTIMECHARTWIDGET_H
