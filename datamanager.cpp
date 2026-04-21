#include "datamanager.h"
DataManager::DataManager(QObject *parent) : QObject(parent),m_currentValue(0.0)
{
    m_timer = new QTimer(this);
    connect(m_timer,&QTimer::timeout,this,&DataManager::generateData);
    m_timer->start(100);
}

void DataManager::generateData()
{
    static bool seeded = false;
    if(!seeded)
    {
        qsrand(QTime::currentTime().msec());
        seeded = true;
    }
    double newData = 10.0 + (qrand() % 800) / 10.0;
    m_currentValue = newData;
    emit valueChanged(m_currentValue);
    QDateTime now = QDateTime::currentDateTime();
    m_dataHistory.append(qMakePair(now,newData));
    emit dateUpdated(now,newData);
}
