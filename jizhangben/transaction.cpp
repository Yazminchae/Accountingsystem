#include "transaction.h"

Transaction::Transaction()
    : m_transactionId(0)
    , m_userId(0)
    , m_amount(0.0)
    , m_type(Type::Expense)
{
}

Transaction::Transaction(int transactionId, int userId, double amount, Type type,
                         const QString& category, const QDate& date, const QTime& time,
                         const QString& remark)
    : m_transactionId(transactionId)
    , m_userId(userId)
    , m_amount(amount)
    , m_type(type)
    , m_category(category)
    , m_date(date)
    , m_time(time)
    , m_remark(remark)
{
}
