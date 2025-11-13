#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include "AuthService.h"
#include "StatisticsService.h"

// 前向声明
class RecordListDialog;
class StatsDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(int userId, QWidget *parent = nullptr);
    ~MainWindow();

public slots:  // 添加公共槽函数
    void refreshData();

private slots:
    void showRecords();
    void showStatistics();
    void exportData();
    void logout();

private:
    void setupUI();
    void updateBalance();

    AuthService m_authService;
    StatisticsService m_statsService;
    int m_userId;

    // UI组件
    QWidget *m_centralWidget;
    QLabel *m_balanceLabel;
    QPushButton *m_recordsButton;
    QPushButton *m_statsButton;
    QPushButton *m_exportButton;
    QPushButton *m_logoutButton;
};

#endif // MAINWINDOW_H
