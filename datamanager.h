#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <QObject>
#include<QVector>
#include<QTimer>
#include<QDateTime>
class DataManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double currentValue READ getCurrentValue NOTIFY valueChanged)

public:
    explicit DataManager(QObject *parent = nullptr);
    double getCurrentValue()const{
        return m_currentValue;
    }
signals:
    void valueChanged(double newValue);
    void dateUpdated(const QDateTime xtamp,double value);
public slots:
    void generateData();

private:
    double m_currentValue;
    QVector<QPair<QDateTime,double>> m_dataHistory;
    QTimer* m_timer;
};

#endif // DATAMANAGER_H
