#include "statisticsservice.h"

StatisticsService::StatisticsService(int userId)
    : m_transactionManager(userId)
{
}

QMap<QString, double> StatisticsService::getTimeRangeStats(const QDate& startDate, const QDate& endDate) const
{
    QMap<QString, double> stats;
    double totalIncome = 0.0;
    double totalExpense = 0.0;

    auto transactions = m_transactionManager.getUserTransactions();
    for (const auto& transaction : transactions) {
        if (transaction.getDate() >= startDate && transaction.getDate() <= endDate) {
            if (transaction.getType() == Transaction::Type::Income) {
                totalIncome += transaction.getAmount();
            } else {
                totalExpense += transaction.getAmount();
            }
        }
    }

    stats["income"] = totalIncome;
    stats["expense"] = totalExpense;
    stats["balance"] = totalIncome - totalExpense;

    return stats;
}

QMap<QString, double> StatisticsService::getCategoryStats(const QDate& startDate, const QDate& endDate) const
{
    QMap<QString, double> categoryStats;

    auto transactions = m_transactionManager.getUserTransactions();
    for (const auto& transaction : transactions) {
        if (transaction.getDate() >= startDate && transaction.getDate() <= endDate &&
            transaction.getType() == Transaction::Type::Expense) {
            categoryStats[transaction.getCategory()] += transaction.getAmount();
        }
    }

    return categoryStats;
}
QMap<QString, double> StatisticsService::getincomeCategoryStats(const QDate& startDate, const QDate& endDate) const
{
    QMap<QString, double> categoryStats;

    auto transactions = m_transactionManager.getUserTransactions();
    for (const auto& transaction : transactions) {
        if (transaction.getDate() >= startDate && transaction.getDate() <= endDate &&
            transaction.getType() == Transaction::Type::Income) {
            categoryStats[transaction.getCategory()] += transaction.getAmount();
        }
    }

    return categoryStats;
}

QPair<double, double> StatisticsService::calculateBalanceRatio(const QDate& startDate, const QDate& endDate) const
{
    auto stats = getTimeRangeStats(startDate, endDate);
    double income = stats["income"];
    double expense = stats["expense"];
    double total = income + expense;

    if (total == 0) {
        return {0, 0};
    }

    return {(income / total) * 100, (expense / total) * 100};
}

double StatisticsService::getCurrentBalance() const
{
    auto stats = getTimeRangeStats(QDate(1900, 1, 1), QDate::currentDate());
    return stats["balance"];
}
