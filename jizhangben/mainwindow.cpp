#include "MainWindow.h"
#include "RecordListDialog.h"
#include "StatsDialog.h"
#include "exportservice.h"
#include <QMessageBox>
#include <QStyle>

MainWindow::MainWindow(int userId, QWidget *parent)
    : QMainWindow(parent)
    , m_statsService(userId)
    , m_userId(userId)
{
    setupUI();
    updateBalance();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    setWindowTitle("智能记账本");
    setFixedSize(400, 500);

    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(m_centralWidget);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    // 应用标题
    QLabel *titleLabel = new QLabel("智能记账本", this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #333;");
    titleLabel->setAlignment(Qt::AlignCenter);

    QVBoxLayout *titleLayout = new QVBoxLayout();
    titleLayout->addWidget(titleLabel);
    titleLayout->setSpacing(5);

    // 余额卡片
    QWidget *balanceCard = new QWidget(this);
    balanceCard->setStyleSheet(
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #4CAF50, stop:1 #45a049);"
        "border-radius: 16px;"
        "padding: 25px;"
        );

    QLabel *balanceTitle = new QLabel("当前余额", balanceCard);
    balanceTitle->setStyleSheet("color: rgba(255,255,255,0.9); font-size: 16px;");

    m_balanceLabel = new QLabel("¥0.00", balanceCard);
    m_balanceLabel->setStyleSheet("color: white; font-size: 36px; font-weight: bold;");

    QVBoxLayout *balanceLayout = new QVBoxLayout(balanceCard);
    balanceLayout->addWidget(balanceTitle);
    balanceLayout->addWidget(m_balanceLabel);
    balanceLayout->setAlignment(Qt::AlignCenter);

    // 功能按钮网格
    QGridLayout *gridLayout = new QGridLayout();
    gridLayout->setSpacing(15);

    m_recordsButton = new QPushButton("💰 收支记录", this);
    m_statsButton = new QPushButton("📊 收支统计", this);

    QString buttonStyle = R"(
        QPushButton {
            background-color: white;
            border: 2px solid #f0f0f0;
            border-radius: 12px;
            font-weight: bold;
            font-size: 16px;
            padding: 25px 15px;
        }
        QPushButton:hover {
            border-color: #4CAF50;
        }
    )";

    m_recordsButton->setStyleSheet(buttonStyle);
    m_statsButton->setStyleSheet(buttonStyle);

    gridLayout->addWidget(m_recordsButton, 0, 0);
    gridLayout->addWidget(m_statsButton, 0, 1);

    // 操作按钮
    QHBoxLayout *actionLayout = new QHBoxLayout();
    actionLayout->setSpacing(10);

    m_exportButton = new QPushButton("💾 导出数据", this);
    m_logoutButton = new QPushButton("🚪 退出登录", this);

    QString actionButtonStyle = R"(
        QPushButton {
            background-color: white;
            border: 2px solid %1;
            border-radius: 10px;
            font-weight: bold;
            padding: 12px;
            color: %1;
        }
        QPushButton:hover {
            background-color: %1;
            color: white;
        }
    )";

    m_exportButton->setStyleSheet(actionButtonStyle.arg("#2196F3"));
    m_logoutButton->setStyleSheet(actionButtonStyle.arg("#f44336"));

    actionLayout->addWidget(m_exportButton);
    actionLayout->addWidget(m_logoutButton);

    // 组装主布局
    mainLayout->addLayout(titleLayout);
    mainLayout->addWidget(balanceCard);
    mainLayout->addLayout(gridLayout);
    mainLayout->addLayout(actionLayout);
    mainLayout->addStretch();

    // 连接信号槽
    connect(m_recordsButton, &QPushButton::clicked, this, &MainWindow::showRecords);
    connect(m_statsButton, &QPushButton::clicked, this, &MainWindow::showStatistics);
    connect(m_exportButton, &QPushButton::clicked, this, &MainWindow::exportData);
    connect(m_logoutButton, &QPushButton::clicked, this, &MainWindow::logout);
}

void MainWindow::updateBalance()
{
    double balance = m_statsService.getCurrentBalance();
    m_balanceLabel->setText(QString("¥%1").arg(balance, 0, 'f', 2));
}

// 新增的刷新数据函数
void MainWindow::refreshData()
{
    updateBalance();
}

void MainWindow::showRecords()
{
    // 创建并显示记录列表对话框
    RecordListDialog *recordDialog = new RecordListDialog(m_userId, this);
    recordDialog->setAttribute(Qt::WA_DeleteOnClose); // 关闭时自动删除

    // 连接RecordListDialog的数据变化信号到MainWindow的刷新函数
    connect(recordDialog, &RecordListDialog::dataChanged, this, &MainWindow::refreshData);

    recordDialog->exec(); // 模态显示
}

void MainWindow::showStatistics()
{

    StatsDialog *statsDialog = new StatsDialog(m_userId, this);
    statsDialog->setAttribute(Qt::WA_DeleteOnClose);
    statsDialog->exec();
}

void MainWindow::exportData()
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "导出数据",
        "是否导出所有账本数据？",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        ExportService exportService(m_userId); // 使用当前用户ID
        if (exportService.exportToCSV("C:/Users/DELL/Desktop/code/软工/project/jizhangben/账本数据.csv")) {
            QMessageBox::information(this, "导出成功", "数据已成功导出！");
        } else {
            QMessageBox::warning(this, "导出失败", "数据导出失败，请重试");
        }
    }
}

void MainWindow::logout()
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "退出登录",
        "确定要退出登录吗？",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        m_authService.logout();
        QMessageBox::information(this, "退出成功", "已成功退出登录！");
        close();
    }
}
