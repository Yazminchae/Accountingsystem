#ifndef QUERYSERVICE_H
#define QUERYSERVICE_H

#include "TransactionManager.h"
#include "Transaction.h"
#include <QVector>

class QueryService
{
public:
    QueryService(int userId);

    QVector<Transaction> searchRecords(const QString& keyword,
                                       const QDate& startDate = QDate(),
                                       const QDate& endDate = QDate(),
                                       Transaction::Type type = Transaction::Type::Expense) const;
    QVector<Transaction> getPaginatedResults(int page, int pageSize) const;
    QVector<Transaction> sortResults(const QVector<Transaction>& transactions,
                                     const QString& sortBy, bool ascending = true) const;

private:
    TransactionManager m_transactionManager;
};

#endif // QUERYSERVICE_H
