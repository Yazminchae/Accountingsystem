#include "StatsDialog.h"
#include <QHeaderView>

StatsDialog::StatsDialog(int userId, QWidget *parent)
    : QDialog(parent)
    , m_statsService(userId)
    , m_userId(userId)
{
    setupUI();
    updateStats();
    setWindowTitle("收支统计");
}

void StatsDialog::setupUI()
{
    setMinimumSize(800, 600);  // 增加窗口大小以容纳两个表格

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 控制区域（保持不变）
    QGroupBox *controlGroup = new QGroupBox("统计设置", this);
    QHBoxLayout *controlLayout = new QHBoxLayout(controlGroup);

    m_timeRangeCombo = new QComboBox(this);
    m_timeRangeCombo->addItems({"本月", "上月", "本季度", "本年", "自定义"});
    m_timeRangeCombo->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    m_startDateEdit = new QDateEdit(this);
    m_startDateEdit->setDate(QDate::currentDate().addMonths(-1));
    m_startDateEdit->setCalendarPopup(true);
    m_startDateEdit->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");
    m_startDateEdit->setVisible(false);

    m_endDateEdit = new QDateEdit(this);
    m_endDateEdit->setDate(QDate::currentDate());
    m_endDateEdit->setCalendarPopup(true);
    m_endDateEdit->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");
    m_endDateEdit->setVisible(false);

    m_updateButton = new QPushButton("更新统计", this);
    m_updateButton->setStyleSheet(R"(
        QPushButton {
            background-color: #4CAF50;
            color: white;
            border: none;
            padding: 8px 16px;
            border-radius: 4px;
        }
        QPushButton:hover {
            background-color: #45a049;
        }
    )");

    controlLayout->addWidget(new QLabel("时间范围:", this));
    controlLayout->addWidget(m_timeRangeCombo);
    controlLayout->addWidget(new QLabel("开始日期:", this));
    controlLayout->addWidget(m_startDateEdit);
    controlLayout->addWidget(new QLabel("结束日期:", this));
    controlLayout->addWidget(m_endDateEdit);
    controlLayout->addWidget(m_updateButton);
    controlLayout->addStretch();

    // 摘要信息（保持不变）
    QGroupBox *summaryGroup = new QGroupBox("统计摘要", this);
    QGridLayout *summaryLayout = new QGridLayout(summaryGroup);

    m_incomeLabel = new QLabel("收入: ¥0.00", this);
    m_expenseLabel = new QLabel("支出: ¥0.00", this);
    m_balanceLabel = new QLabel("结余: ¥0.00", this);
    m_ratioBar = new QProgressBar(this);
    m_ratioLabel = new QLabel("收支比例: 0% / 0%", this);

    m_incomeLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #4CAF50; padding: 5px;");
    m_expenseLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #f44336; padding: 5px;");
    m_balanceLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2196F3; padding: 5px;");
    m_ratioLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #FF9800; padding: 5px;");

    m_ratioBar->setStyleSheet(R"(
        QProgressBar {
            border: 1px solid #ddd;
            border-radius: 4px;
            text-align: center;
            background-color: #f44336;
        }
        QProgressBar::chunk {
            background-color: #4CAF50;
            border-radius: 3px;
        }
    )");
    m_ratioBar->setFormat("%p%");

    summaryLayout->addWidget(m_incomeLabel, 0, 0);
    summaryLayout->addWidget(m_expenseLabel, 0, 1);
    summaryLayout->addWidget(m_balanceLabel, 1, 0);
    summaryLayout->addWidget(m_ratioLabel, 1, 1);
    summaryLayout->addWidget(m_ratioBar, 2, 0, 1, 2);

    // 分类统计区域 - 使用选项卡显示收入和支出
    QGroupBox *tableGroup = new QGroupBox("分类统计", this);
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroup);

    // 创建选项卡
    QTabWidget *tabWidget = new QTabWidget(this);

    // 收入表格
    QWidget *incomeTab = new QWidget();
    QVBoxLayout *incomeLayout = new QVBoxLayout(incomeTab);
    m_incomeTable = new QTableWidget(this);
    m_incomeTable->setColumnCount(3);
    m_incomeTable->setHorizontalHeaderLabels({"收入分类", "金额", "占比"});
    m_incomeTable->horizontalHeader()->setStretchLastSection(true);
    incomeLayout->addWidget(m_incomeTable);

    // 支出表格
    QWidget *expenseTab = new QWidget();
    QVBoxLayout *expenseLayout = new QVBoxLayout(expenseTab);
    m_expenseTable = new QTableWidget(this);
    m_expenseTable->setColumnCount(3);
    m_expenseTable->setHorizontalHeaderLabels({"支出分类", "金额", "占比"});
    m_expenseTable->horizontalHeader()->setStretchLastSection(true);
    expenseLayout->addWidget(m_expenseTable);

    // 添加选项卡
    tabWidget->addTab(incomeTab, "收入分类");
    tabWidget->addTab(expenseTab, "支出分类");

    // 设置表格样式
    QString tableStyle = R"(
        QTableWidget {
            border: 1px solid #ddd;
            border-radius: 4px;
            background-color: white;
        }
        QHeaderView::section {
            background-color: #f5f5f5;
            padding: 8px;
            border: none;
            font-weight: bold;
        }
    )";

    m_incomeTable->setStyleSheet(tableStyle);
    m_expenseTable->setStyleSheet(tableStyle);

    // 设置选项卡样式
    tabWidget->setStyleSheet(R"(
        QTabWidget::pane {
            border: 1px solid #ddd;
            border-radius: 4px;
        }
        QTabBar::tab {
            background-color: #f0f0f0;
            padding: 8px 16px;
            margin-right: 2px;
            border: 1px solid #ddd;
            border-bottom: none;
            border-top-left-radius: 4px;
            border-top-right-radius: 4px;
        }
        QTabBar::tab:selected {
            background-color: white;
            border-bottom: 1px solid white;
        }
        QTabBar::tab:!selected {
            margin-top: 2px;
        }
    )");

    tableLayout->addWidget(tabWidget);

    // 组装主布局
    mainLayout->addWidget(controlGroup);
    mainLayout->addWidget(summaryGroup);
    mainLayout->addWidget(tableGroup);

    // 连接信号槽（保持不变）
    connect(m_updateButton, &QPushButton::clicked, this, &StatsDialog::updateStats);
    connect(m_timeRangeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index) {
        bool isCustom = (index == 4); // 自定义
        m_startDateEdit->setVisible(isCustom);
        m_endDateEdit->setVisible(isCustom);
    });
}

void StatsDialog::updateStats()
{
    QDate startDate, endDate;
    QDate currentDate = QDate::currentDate();

    switch (m_timeRangeCombo->currentIndex()) {
    case 0: // 本月
        startDate = QDate(currentDate.year(), currentDate.month(), 1);
        endDate = currentDate;
        break;
    case 1: // 上月
        startDate = QDate(currentDate.year(), currentDate.month(), 1).addMonths(-1);
        endDate = QDate(currentDate.year(), currentDate.month(), 1).addDays(-1);
        break;
    case 2: // 本季度
    {
        int quarter = (currentDate.month() - 1) / 3;
        startDate = QDate(currentDate.year(), quarter * 3 + 1, 1);
        endDate = currentDate;
        break;
    }
    case 3: // 本年
        startDate = QDate(currentDate.year(), 1, 1);
        endDate = currentDate;
        break;
    case 4: // 自定义
        startDate = m_startDateEdit->date();
        endDate = m_endDateEdit->date();
        break;
    default:
        startDate = QDate::currentDate().addMonths(-1);
        endDate = QDate::currentDate();
        break;
    }

    updateSummary(startDate, endDate);
    updateIncomeTable(startDate, endDate);
    updateExpenseTable(startDate, endDate);
}

void StatsDialog::updateSummary(const QDate& startDate, const QDate& endDate)
{
    auto stats = m_statsService.getTimeRangeStats(startDate, endDate);
    auto ratio = m_statsService.calculateBalanceRatio(startDate, endDate);

    m_incomeLabel->setText(QString("收入: ¥%1").arg(stats["income"], 0, 'f', 2));
    m_expenseLabel->setText(QString("支出: ¥%1").arg(stats["expense"], 0, 'f', 2));
    m_balanceLabel->setText(QString("结余: ¥%1").arg(stats["balance"], 0, 'f', 2));
    m_ratioLabel->setText(QString("收支比例: %1% / %2%").arg(ratio.first, 0, 'f', 1).arg(ratio.second, 0, 'f', 1));

    m_ratioBar->setValue(static_cast<int>(ratio.first));
}

void StatsDialog::updateIncomeTable(const QDate& startDate, const QDate& endDate)
{
    m_incomeTable->setRowCount(0);

    auto incomeStats = m_statsService.getincomeCategoryStats(startDate, endDate);

    double totalIncome = 0.0;
    for (auto it = incomeStats.begin(); it != incomeStats.end(); ++it) {
        totalIncome += it.value();
    }

    int row = 0;
    for (auto it = incomeStats.begin(); it != incomeStats.end(); ++it) {
        m_incomeTable->insertRow(row);

        double percentage = (totalIncome > 0) ? (it.value() / totalIncome * 100) : 0;

        m_incomeTable->setItem(row, 0, new QTableWidgetItem(it.key()));
        m_incomeTable->setItem(row, 1, new QTableWidgetItem(QString("¥%1").arg(it.value(), 0, 'f', 2)));
        m_incomeTable->setItem(row, 2, new QTableWidgetItem(QString("%1%").arg(percentage, 0, 'f', 1)));

        // 设置收入行的颜色为绿色
        for (int col = 0; col < 3; col++) {
            QTableWidgetItem *item = m_incomeTable->item(row, col);
            if (item) {
                item->setForeground(QBrush(QColor(76, 175, 80))); // 绿色
            }
        }

        row++;
    }

    m_incomeTable->resizeColumnsToContents();
}

void StatsDialog::updateExpenseTable(const QDate& startDate, const QDate& endDate)
{
    m_expenseTable->setRowCount(0);

    auto expenseStats = m_statsService.getCategoryStats(startDate, endDate);

    double totalExpense = 0.0;
    for (auto it = expenseStats.begin(); it != expenseStats.end(); ++it) {
        totalExpense += it.value();
    }

    int row = 0;
    for (auto it = expenseStats.begin(); it != expenseStats.end(); ++it) {
        m_expenseTable->insertRow(row);

        double percentage = (totalExpense > 0) ? (it.value() / totalExpense * 100) : 0;

        m_expenseTable->setItem(row, 0, new QTableWidgetItem(it.key()));
        m_expenseTable->setItem(row, 1, new QTableWidgetItem(QString("¥%1").arg(it.value(), 0, 'f', 2)));
        m_expenseTable->setItem(row, 2, new QTableWidgetItem(QString("%1%").arg(percentage, 0, 'f', 1)));

        // 设置支出行的颜色为红色
        for (int col = 0; col < 3; col++) {
            QTableWidgetItem *item = m_expenseTable->item(row, col);
            if (item) {
                item->setForeground(QBrush(QColor(244, 67, 54))); // 红色
            }
        }

        row++;
    }

    m_expenseTable->resizeColumnsToContents();
}
