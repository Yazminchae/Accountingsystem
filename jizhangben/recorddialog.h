#ifndef RECORDDIALOG_H
#define RECORDDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QTimeEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QMessageBox>
#include "TransactionManager.h"
#include "Transaction.h"

class RecordDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RecordDialog(int userId, QWidget *parent = nullptr);
    explicit RecordDialog(int userId, const Transaction& transaction, QWidget *parent = nullptr);

signals:  // 添加信号
    void dataChanged();  // 数据变化信号

private slots:
    void saveTransaction();
    void deleteTransaction();
    void validateForm();

private:
    void setupUI();
    void loadCategories();
    void populateForm(const Transaction& transaction);

    TransactionManager m_transactionManager;
    Transaction m_currentTransaction;
    bool m_isEditMode;
    int m_userId;

    // UI组件
    QRadioButton *m_incomeRadio;
    QRadioButton *m_expenseRadio;
    QLineEdit *m_amountEdit;
    QComboBox *m_categoryCombo;
    QDateEdit *m_dateEdit;
    QTimeEdit *m_timeEdit;
    QTextEdit *m_remarkEdit;
    QPushButton *m_saveButton;
    QPushButton *m_deleteButton;
    QPushButton *m_cancelButton;
};

#endif // RECORDDIALOG_H
