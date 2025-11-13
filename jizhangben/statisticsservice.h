#ifndef STATISTICSSERVICE_H
#define STATISTICSSERVICE_H

#include "TransactionManager.h"
#include <QMap>
#include <QDate>

class StatisticsService
{
public:
    StatisticsService(int userId);

    QMap<QString, double> getTimeRangeStats(const QDate& startDate, const QDate& endDate) const;
    QMap<QString, double> getCategoryStats(const QDate& startDate, const QDate& endDate) const;
    QMap<QString, double> getincomeCategoryStats(const QDate& startDate, const QDate& endDate) const;
    QPair<double, double> calculateBalanceRatio(const QDate& startDate, const QDate& endDate) const;
    double getCurrentBalance() const;

private:
    TransactionManager m_transactionManager;
};
#endif // STATISTICSSERVICE_H
