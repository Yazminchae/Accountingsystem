#include "queryservice.h"

#include <algorithm>

QueryService::QueryService(int userId)
    : m_transactionManager(userId)
{
}

QVector<Transaction> QueryService::searchRecords(const QString& keyword,
                                                 const QDate& startDate,
                                                 const QDate& endDate,
                                                 Transaction::Type type) const
{
    auto allTransactions = m_transactionManager.getUserTransactions();
    QVector<Transaction> results;

    for (const auto& transaction : allTransactions) {
        bool matches = true;

        // 关键词搜索
        if (!keyword.isEmpty()) {
            matches = transaction.getCategory().contains(keyword, Qt::CaseInsensitive) ||
                      transaction.getRemark().contains(keyword, Qt::CaseInsensitive);
        }

        // 日期范围过滤
        if (startDate.isValid() && transaction.getDate() < startDate) {
            matches = false;
        }
        if (endDate.isValid() && transaction.getDate() > endDate) {
            matches = false;
        }

        // 类型过滤
        if (transaction.getType() != type && type != Transaction::Type::All) {
            matches = false;
        }

        if (matches) {
            results.append(transaction);
        }
    }

    return results;
}

QVector<Transaction> QueryService::getPaginatedResults(int page, int pageSize) const
{
    auto allTransactions = m_transactionManager.getUserTransactions();

    int startIndex = (page - 1) * pageSize;
    if (startIndex >= allTransactions.size()) {
        return QVector<Transaction>();
    }

    int endIndex = qMin(startIndex + pageSize, allTransactions.size());
    return allTransactions.mid(startIndex, endIndex - startIndex);
}

QVector<Transaction> QueryService::sortResults(const QVector<Transaction>& transactions,
                                               const QString& sortBy, bool ascending) const
{
    QVector<Transaction> sorted = transactions;

    if (sortBy == "date") {
        std::sort(sorted.begin(), sorted.end(), [ascending](const Transaction& a, const Transaction& b) {
            if (a.getDate() == b.getDate()) {
                return ascending ? a.getTime() < b.getTime() : a.getTime() > b.getTime();
            }
            return ascending ? a.getDate() < b.getDate() : a.getDate() > b.getDate();
        });
    } else if (sortBy == "amount") {
        std::sort(sorted.begin(), sorted.end(), [ascending](const Transaction& a, const Transaction& b) {
            return ascending ? a.getAmount() < b.getAmount() : a.getAmount() > b.getAmount();
        });
    } else if (sortBy == "category") {
        std::sort(sorted.begin(), sorted.end(), [ascending](const Transaction& a, const Transaction& b) {
            return ascending ? a.getCategory() < b.getCategory() : a.getCategory() > b.getCategory();
        });
    }

    return sorted;
}
