#ifndef RECORDLISTDIALOG_H
#define RECORDLISTDIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QGroupBox>
#include <QFormLayout>
#include "TransactionManager.h"
#include "QueryService.h"

class RecordListDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RecordListDialog(int userId, QWidget *parent = nullptr);

signals:  // 添加信号
    void dataChanged();  // 数据变化信号

private slots:
    void refreshRecords();
    void addRecord();
    void editRecord();
    void deleteRecord();
    void searchRecords();
    void onRecordDoubleClicked(QListWidgetItem *item);
    void showRecordContextMenu(const QPoint &pos);
    void applySorting();

private:
    void setupUI();
    void loadRecords();
    void updateSummary();

    TransactionManager m_transactionManager;
    QueryService m_queryService;
    int m_userId;

    // UI组件
    QListWidget *m_recordList;
    QPushButton *m_addButton;
    QPushButton *m_editButton;
    QPushButton *m_deleteButton;
    QPushButton *m_refreshButton;
    QLineEdit *m_searchEdit;
    QComboBox *m_typeFilter;
    QDateEdit *m_startDateEdit;
    QDateEdit *m_endDateEdit;
    QLabel *m_summaryLabel;
    QComboBox *m_sortFieldCombo;
    QComboBox *m_sortOrderCombo;
};

#endif // RECORDLISTDIALOG_H
