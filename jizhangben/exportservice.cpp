#include "exportservice.h"

#include <QFile>
#include <QTextStream>
#include <QDebug>

ExportService::ExportService(int userId)
    : m_transactionManager(userId)
{
}

bool ExportService::exportToCSV(const QString& filePath) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << "\uFEFF";
    out << "日期,时间,类型,分类,金额,备注\n";

    auto transactions = m_transactionManager.getUserTransactions();

    for (const auto& transaction : transactions) {
        out << transaction.getDate().toString("yyyy-MM-dd") << ","
            << transaction.getTime().toString("hh:mm") << ","
            << transaction.getTypeString() << ","
            << transaction.getCategory() << ","
            << transaction.getDisplayAmount() << ","
            << transaction.getRemark() << "\n";
    }
    file.close();
    return true;
}
