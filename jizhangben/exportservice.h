#ifndef EXPORTSERVICE_H
#define EXPORTSERVICE_H

#include "TransactionManager.h"
#include <QString>

class ExportService
{
public:
    ExportService(int userId);

    bool exportToCSV(const QString& filePath) const;

private:
    TransactionManager m_transactionManager;
};

#endif // EXPORTSERVICE_H
