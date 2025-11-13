#ifndef STATSDIALOG_H
#define STATSDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QProgressBar>
#include "StatisticsService.h"

class StatsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit StatsDialog(int userId, QWidget *parent = nullptr);

private slots:
    void updateStats();

private:
    void setupUI();
    void updateSummary(const QDate& startDate, const QDate& endDate);
    void updateIncomeTable(const QDate& startDate, const QDate& endDate);
    void updateExpenseTable(const QDate& startDate, const QDate& endDate);

    StatisticsService m_statsService;
    int m_userId;

    // UI组件
    QComboBox *m_timeRangeCombo;
    QDateEdit *m_startDateEdit;
    QDateEdit *m_endDateEdit;
    QPushButton *m_updateButton;

    QLabel *m_incomeLabel;
    QLabel *m_expenseLabel;
    QLabel *m_balanceLabel;
    QProgressBar *m_ratioBar;
    QLabel *m_ratioLabel;

    QTableWidget *m_incomeTable;
    QTableWidget *m_expenseTable;
};

#endif // STATSDIALOG_H
