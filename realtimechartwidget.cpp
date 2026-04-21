#include "realtimechartwidget.h"
#include<QDateTime>
RealTimeChartWidget::RealTimeChartWidget(QWidget *parent) : QWidget(parent) , m_maxPoints(100)
{
    // 创建图表和序列
        m_chart = new QChart();
        m_series = new QLineSeries();
        m_chart->addSeries(m_series);

        // 配置 X 轴（时间轴）
        m_axisX = new QDateTimeAxis();
        m_axisX->setFormat("hh:mm:ss");
        m_axisX->setTitleText("时间");
        m_chart->addAxis(m_axisX, Qt::AlignBottom);
        m_series->attachAxis(m_axisX);

        // 配置 Y 轴（数值轴）
        m_axisY = new QValueAxis();
        m_axisY->setRange(0, 100);
        m_axisY->setTitleText("数值");
        m_chart->addAxis(m_axisY, Qt::AlignLeft);
        m_series->attachAxis(m_axisY);

        // 设置图表标题和主题
        m_chart->setTitle("实时数据曲线");
        m_chart->setAnimationOptions(QChart::SeriesAnimations);

        // 将图表放入 QChartView
        m_chartView = new QChartView(m_chart);
        m_chartView->setRenderHint(QPainter::Antialiasing);

        // 布局
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->addWidget(m_chartView);
        setLayout(layout);
}

void RealTimeChartWidget::appendDataPoint(const QDateTime timestamp, double value)
{
    qint64 timestampMs = timestamp.toMSecsSinceEpoch();   // 将 timestamp 转为毫秒
        m_series->append(timestampMs, value);

    QDateTime maxTime = timestamp;
    QDateTime minTime = maxTime.addSecs(-10);
    //m_axisY->setMin(minTime.toMSecsSinceEpoch());
    //m_axisY->setMax(maxTime.toMSecsSinceEpoch());


   m_axisX->setRange(minTime, maxTime);   // ✅ 注意：这里是 m_axisX，不是 m_axisY

    if(m_series->count() > m_maxPoints)
    {
        m_series->removePoints(0,m_series->count()-m_maxPoints);
    }


    // 自动调整 Y 轴范围
        double minY = m_axisY->min();
        double maxY = m_axisY->max();
        if (value < minY) m_axisY->setMin(value - 5);
        if (value > maxY) m_axisY->setMax(value + 5);


}

void RealTimeChartWidget::updateChart()
{
    // 空实现，或刷新视图
    if (m_chartView)
        m_chartView->repaint();

}


