#include "TransactionManager.h"

TransactionManager::TransactionManager(int userId)
    : m_userId(userId)
    , m_dbManager(DatabaseManager::instance())
{
}

bool TransactionManager::addTransaction(const Transaction& transaction)
{
    if (!validateTransaction(transaction)) {
        return false;
    }

    QSqlQuery query(m_dbManager.getDatabase());
    query.prepare(R"(
        INSERT INTO transactions (user_id, amount, type, category, date, time, remark)
        VALUES (?, ?, ?, ?, ?, ?, ?)
    )");

    query.addBindValue(m_userId);
    query.addBindValue(transaction.getAmount());
    query.addBindValue(transaction.getType() == Transaction::Type::Income ? "income" : "expense");
    query.addBindValue(transaction.getCategory());
    query.addBindValue(transaction.getDate());
    query.addBindValue(transaction.getTime());
    query.addBindValue(transaction.getRemark());

    return query.exec();
}

bool TransactionManager::editTransaction(const Transaction& transaction)
{
    if (!validateTransaction(transaction)) {
        return false;
    }

    QSqlQuery query(m_dbManager.getDatabase());
    query.prepare(R"(
        UPDATE transactions
        SET amount = ?, type = ?, category = ?, date = ?, time = ?, remark = ?
        WHERE transaction_id = ? AND user_id = ?
    )");

    query.addBindValue(transaction.getAmount());
    query.addBindValue(transaction.getType() == Transaction::Type::Income ? "income" : "expense");
    query.addBindValue(transaction.getCategory());
    query.addBindValue(transaction.getDate());
    query.addBindValue(transaction.getTime());
    query.addBindValue(transaction.getRemark());
    query.addBindValue(transaction.getTransactionId());
    query.addBindValue(m_userId);

    return query.exec();
}

bool TransactionManager::deleteTransaction(int transactionId)
{
    QSqlQuery query(m_dbManager.getDatabase());
    query.prepare("DELETE FROM transactions WHERE transaction_id = ? AND user_id = ?");
    query.addBindValue(transactionId);
    query.addBindValue(m_userId);

    return query.exec();
}

QVector<Transaction> TransactionManager::getUserTransactions() const
{
    QVector<Transaction> transactions;

    QSqlQuery query(m_dbManager.getDatabase());
    query.prepare(R"(
        SELECT transaction_id, amount, type, category, date, time, remark, created_at
        FROM transactions
        WHERE user_id = ?
        ORDER BY date DESC, time DESC
    )");
    query.addBindValue(m_userId);

    if (query.exec()) {
        while (query.next()) {
            Transaction transaction(
                query.value(0).toInt(),
                m_userId,
                query.value(1).toDouble(),
                query.value(2).toString() == "income" ? Transaction::Type::Income : Transaction::Type::Expense,
                query.value(3).toString(),
                query.value(4).toDate(),
                query.value(5).toTime(),
                query.value(6).toString()
                );
            transactions.append(transaction);
        }
    } else {
        qDebug() << "Failed to get user transactions:" << query.lastError().text();
    }

    return transactions;
}

Transaction TransactionManager::getTransactionById(int transactionId) const
{
    QSqlQuery query(m_dbManager.getDatabase());
    query.prepare("SELECT * FROM transactions WHERE transaction_id = ? AND user_id = ?");
    query.addBindValue(transactionId);
    query.addBindValue(m_userId);

    if (query.exec() && query.next()) {
        return Transaction(
            query.value(0).toInt(),
            m_userId,
            query.value(2).toDouble(),
            query.value(3).toString() == "income" ? Transaction::Type::Income : Transaction::Type::Expense,
            query.value(4).toString(),
            query.value(5).toDate(),
            query.value(6).toTime(),
            query.value(7).toString()
            );
    }

    return Transaction();
}

bool TransactionManager::validateTransaction(const Transaction& transaction) const
{
    return transaction.getAmount() > 0 &&
           !transaction.getCategory().isEmpty() &&
           transaction.getDate().isValid();
}
