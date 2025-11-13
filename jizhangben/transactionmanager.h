#ifndef TRANSACTIONMANAGER_H
#define TRANSACTIONMANAGER_H

#include "Transaction.h"
#include "DatabaseManager.h"
#include <QVector>

class TransactionManager
{
public:
    TransactionManager(int userId);

    bool addTransaction(const Transaction& transaction);
    bool editTransaction(const Transaction& transaction);
    bool deleteTransaction(int transactionId);
    QVector<Transaction> getUserTransactions() const;
    Transaction getTransactionById(int transactionId) const;
    bool validateTransaction(const Transaction& transaction) const;

private:
    int m_userId;
    DatabaseManager& m_dbManager;
};

#endif // TRANSACTIONMANAGER_H
