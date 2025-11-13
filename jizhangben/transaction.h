#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <QString>
#include <QDate>
#include <QTime>
#include <QDateTime>

class Transaction
{
public:
    enum class Type { Income, Expense, All };

    Transaction();
    Transaction(int transactionId, int userId, double amount, Type type,
                const QString& category, const QDate& date, const QTime& time,
                const QString& remark = "");

    // Getters
    int getTransactionId() const { return m_transactionId; }
    int getUserId() const { return m_userId; }
    double getAmount() const { return m_amount; }
    Type getType() const { return m_type; }
    QString getCategory() const { return m_category; }
    QDate getDate() const { return m_date; }
    QTime getTime() const { return m_time; }
    QString getRemark() const { return m_remark; }
    QDateTime getCreatedAt() const { return m_createdAt; }

    QString getTypeString() const { return m_type == Type::Income ? "收入" : "支出"; }
    QString getDisplayAmount() const {
        return QString("%1%2").arg(m_type == Type::Income ? "+" : "-").arg(m_amount, 0, 'f', 2);
    }

    // Setters
    void setTransactionId(int id) { m_transactionId = id; }
    void setUserId(int userId) { m_userId = userId; }
    void setAmount(double amount) { m_amount = amount; }
    void setType(Type type) { m_type = type; }
    void setCategory(const QString& category) { m_category = category; }
    void setDate(const QDate& date) { m_date = date; }
    void setTime(const QTime& time) { m_time = time; }
    void setRemark(const QString& remark) { m_remark = remark; }

    bool isValid() const { return m_transactionId > 0 && m_amount > 0; }

private:
    int m_transactionId;
    int m_userId;
    double m_amount;
    Type m_type;
    QString m_category;
    QDate m_date;
    QTime m_time;
    QString m_remark;
    QDateTime m_createdAt;
};

#endif // TRANSACTION_H
