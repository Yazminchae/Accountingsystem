#include "RecordListDialog.h"
#include "RecordDialog.h"
#include <QMenu>
#include <QContextMenuEvent>

RecordListDialog::RecordListDialog(int userId, QWidget *parent)
    : QDialog(parent)
    , m_transactionManager(userId)
    , m_queryService(userId)
    , m_userId(userId)
{
    setupUI();
    loadRecords();
    setWindowTitle("收支记录管理");
}

void RecordListDialog::setupUI()
{
    setMinimumSize(900, 650);  // 增加高度以容纳排序控件

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 搜索和过滤区域
    QGroupBox *filterGroup = new QGroupBox("搜索和过滤", this);
    QHBoxLayout *filterLayout = new QHBoxLayout(filterGroup);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("搜索分类或备注...");
    m_searchEdit->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    m_typeFilter = new QComboBox(this);
    m_typeFilter->addItems({"所有类型", "仅收入", "仅支出"});
    m_typeFilter->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    m_startDateEdit = new QDateEdit(this);
    m_startDateEdit->setDate(QDate::currentDate().addMonths(-1));
    m_startDateEdit->setCalendarPopup(true);
    m_startDateEdit->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    m_endDateEdit = new QDateEdit(this);
    m_endDateEdit->setDate(QDate::currentDate());
    m_endDateEdit->setCalendarPopup(true);
    m_endDateEdit->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    QPushButton *searchButton = new QPushButton("搜索", this);
    searchButton->setStyleSheet(R"(
        QPushButton {
            background-color: #2196F3;
            color: white;
            border: none;
            padding: 8px 16px;
            border-radius: 4px;
        }
        QPushButton:hover {
            background-color: #1976D2;
        }
    )");

    filterLayout->addWidget(new QLabel("关键词:", this));
    filterLayout->addWidget(m_searchEdit);
    filterLayout->addWidget(new QLabel("类型:", this));
    filterLayout->addWidget(m_typeFilter);
    filterLayout->addWidget(new QLabel("开始日期:", this));
    filterLayout->addWidget(m_startDateEdit);
    filterLayout->addWidget(new QLabel("结束日期:", this));
    filterLayout->addWidget(m_endDateEdit);
    filterLayout->addWidget(searchButton);
    filterLayout->addStretch();

    QGroupBox *sortGroup = new QGroupBox("排序设置", this);
    QHBoxLayout *sortLayout = new QHBoxLayout(sortGroup);

    m_sortFieldCombo = new QComboBox(this);
    m_sortFieldCombo->addItems({"按日期排序", "按金额排序", "按分类排序"});
    m_sortFieldCombo->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    m_sortOrderCombo = new QComboBox(this);
    m_sortOrderCombo->addItems({"降序 (最新/最大)", "升序 (最早/最小)"});
    m_sortOrderCombo->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    QPushButton *sortButton = new QPushButton("应用排序", this);
    sortButton->setStyleSheet(R"(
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

    sortLayout->addWidget(new QLabel("排序字段:", this));
    sortLayout->addWidget(m_sortFieldCombo);
    sortLayout->addWidget(new QLabel("排序顺序:", this));
    sortLayout->addWidget(m_sortOrderCombo);
    sortLayout->addWidget(sortButton);
    sortLayout->addStretch();

    // 操作按钮区域
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    m_addButton = new QPushButton("➕ 添加记录", this);
    m_editButton = new QPushButton("✏️ 编辑", this);
    m_deleteButton = new QPushButton("🗑️ 删除", this);
    m_refreshButton = new QPushButton("🔄 刷新", this);

    QString buttonStyle = R"(
        QPushButton {
            padding: 8px 16px;
            border: 1px solid #ddd;
            border-radius: 4px;
            background-color: white;
        }
        QPushButton:hover {
            background-color: #f5f5f5;
        }
    )";

    m_addButton->setStyleSheet(buttonStyle + "color: #4CAF50; border-color: #4CAF50;");
    m_editButton->setStyleSheet(buttonStyle + "color: #2196F3; border-color: #2196F3;");
    m_deleteButton->setStyleSheet(buttonStyle + "color: #f44336; border-color: #f44336;");
    m_refreshButton->setStyleSheet(buttonStyle + "color: #FF9800; border-color: #FF9800;");

    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addWidget(m_refreshButton);
    buttonLayout->addStretch();

    m_summaryLabel = new QLabel(this);
    m_summaryLabel->setStyleSheet("font-weight: bold; color: #333; padding: 10px;");

    // 记录列表
    m_recordList = new QListWidget(this);
    m_recordList->setStyleSheet(R"(
        QListWidget {
            border: 1px solid #ddd;
            border-radius: 4px;
            background-color: white;
            outline: none;
        }
        QListWidget::item {
            border-bottom: 1px solid #f0f0f0;
        }
        QListWidget::item:selected {
            background-color: #e3f2fd;
        }
        QListWidget::item:hover {
            background-color: #f8f9fa;
        }
    )");

    // 启用富文本显示
    m_recordList->setTextElideMode(Qt::ElideNone);

    // 设置选择模式
    m_recordList->setSelectionMode(QAbstractItemView::SingleSelection);

    // 组装主布局
    mainLayout->addWidget(filterGroup);
    mainLayout->addWidget(sortGroup);  // 新增排序区域
    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(m_summaryLabel);
    mainLayout->addWidget(m_recordList);

    // 连接信号槽
    connect(m_addButton, &QPushButton::clicked, this, &RecordListDialog::addRecord);
    connect(m_editButton, &QPushButton::clicked, this, &RecordListDialog::editRecord);
    connect(m_deleteButton, &QPushButton::clicked, this, &RecordListDialog::deleteRecord);
    connect(m_refreshButton, &QPushButton::clicked, this, &RecordListDialog::refreshRecords);
    connect(searchButton, &QPushButton::clicked, this, &RecordListDialog::searchRecords);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &RecordListDialog::searchRecords);
    connect(m_recordList, &QListWidget::itemDoubleClicked, this, &RecordListDialog::onRecordDoubleClicked);
    connect(m_recordList, &QListWidget::customContextMenuRequested, this, &RecordListDialog::showRecordContextMenu);
    connect(sortButton, &QPushButton::clicked, this, &RecordListDialog::applySorting);

    m_recordList->setContextMenuPolicy(Qt::CustomContextMenu);
}

void RecordListDialog::loadRecords()
{
    m_recordList->clear();

    auto transactions = m_transactionManager.getUserTransactions();

    // 应用排序
    QString sortField = "";
    bool ascending = false;

    // 根据UI选择确定排序字段
    switch (m_sortFieldCombo->currentIndex()) {
    case 0: sortField = "date"; break;     // 按日期排序
    case 1: sortField = "amount"; break;   // 按金额排序
    case 2: sortField = "category"; break; // 按分类排序
    }

    // 根据UI选择确定排序顺序
    ascending = (m_sortOrderCombo->currentIndex() == 1); // 0=降序, 1=升序

    // 应用排序
    if (!sortField.isEmpty()) {
        transactions = m_queryService.sortResults(transactions, sortField, ascending);
    }

    double totalIncome = 0.0;
    double totalExpense = 0.0;

    for (const auto& transaction : transactions) {
        // 统计总额
        if (transaction.getType() == Transaction::Type::Income) {
            totalIncome += transaction.getAmount();
        } else {
            totalExpense += transaction.getAmount();
        }

        // 创建列表项
        QListWidgetItem *item = new QListWidgetItem();

        QString icon = transaction.getType() == Transaction::Type::Income ? "💰" : "💸";
        QString amountColor = transaction.getType() == Transaction::Type::Income ? "#4CAF50" : "#f44336";
        QString amountSign = transaction.getType() == Transaction::Type::Income ? "+" : "-";
        QString remarkText = transaction.getRemark();

        // 创建富文本内容 - 增强版，包含更多信息
        QString richText;

        if (remarkText.isEmpty()) {
            // 没有备注的简洁版本
            richText = QString(
                           "<table width='100%' cellpadding='8'>"
                           "<tr>"
                           "<td width='45' align='center' valign='middle' style='font-size: 20px;'>%1</td>"
                           "<td>"
                           "<div style='font-weight: bold; font-size: 15px; color: #333;'>%2</div>"
                           "<div style='font-size: 13px; color: #666; margin-top: 3px;'>%3 %4</div>"
                           "</td>"
                           "<td width='100' align='right' valign='middle'>"
                           "<div style='font-weight: bold; font-size: 16px; color: %5;'>%6%7</div>"
                           "</td>"
                           "</tr>"
                           "</table>"
                           ).arg(icon)
                           .arg(transaction.getCategory())
                           .arg(transaction.getDate().toString("MM/dd"))
                           .arg(transaction.getTime().toString("hh:mm"))
                           .arg(amountColor)
                           .arg(amountSign)
                           .arg(transaction.getAmount(), 0, 'f', 2);
        } else {
            // 有备注的详细版本
            richText = QString(
                           "<table width='100%' cellpadding='8'>"
                           "<tr>"
                           "<td width='45' align='center' valign='top' style='font-size: 20px; padding-top: 12px;'>%1</td>"
                           "<td>"
                           "<div style='font-weight: bold; font-size: 15px; color: #333;'>%2</div>"
                           "<div style='font-size: 13px; color: #666; margin-top: 3px;'>%3 %4</div>"
                           "<div style='font-size: 13px; color: #888; font-style: italic; margin-top: 5px;'>%5</div>"
                           "</td>"
                           "<td width='100' align='right' valign='top' style='padding-top: 12px;'>"
                           "<div style='font-weight: bold; font-size: 16px; color: %6;'>%7%8</div>"
                           "</td>"
                           "</tr>"
                           "</table>"
                           ).arg(icon)
                           .arg(transaction.getCategory())
                           .arg(transaction.getDate().toString("MM/dd"))
                           .arg(transaction.getTime().toString("hh:mm"))
                           .arg(remarkText)
                           .arg(amountColor)
                           .arg(amountSign)
                           .arg(transaction.getAmount(), 0, 'f', 2);
        }

        // 使用QTextDocument创建富文本
        QTextDocument doc;
        doc.setHtml(richText);

        // 创建自定义widget
        QWidget *widget = new QWidget();
        QHBoxLayout *layout = new QHBoxLayout(widget);
        layout->setContentsMargins(0, 0, 0, 0);

        QLabel *label = new QLabel();
        label->setTextFormat(Qt::RichText);
        label->setText(richText);
        label->setWordWrap(true);

        layout->addWidget(label);

        // 根据是否有备注设置不同高度
        int itemHeight = remarkText.isEmpty() ? 70 : 90;
        item->setSizeHint(QSize(widget->width(), itemHeight));

        m_recordList->addItem(item);
        m_recordList->setItemWidget(item, widget);

        // 保存transaction ID
        item->setData(Qt::UserRole, transaction.getTransactionId());
    }

    updateSummary();
}

void RecordListDialog::updateSummary()
{
    auto transactions = m_transactionManager.getUserTransactions();
    double totalIncome = 0.0;
    double totalExpense = 0.0;

    for (const auto& transaction : transactions) {
        if (transaction.getType() == Transaction::Type::Income) {
            totalIncome += transaction.getAmount();
        } else {
            totalExpense += transaction.getAmount();
        }
    }

    double balance = totalIncome - totalExpense;

    QString summaryText = QString("总计: 收入 <span style='color: #4CAF50;'>¥%1</span> | "
                                  "支出 <span style='color: #f44336;'>¥%2</span> | "
                                  "余额 <span style='color: #2196F3;'>¥%3</span> | "
                                  "记录数: %4")
                              .arg(totalIncome, 0, 'f', 2)
                              .arg(totalExpense, 0, 'f', 2)
                              .arg(balance, 0, 'f', 2)
                              .arg(transactions.size());

    m_summaryLabel->setText(summaryText);
}

void RecordListDialog::refreshRecords()
{
    loadRecords();
}

void RecordListDialog::addRecord()
{
    RecordDialog dialog(m_userId, this);
    connect(&dialog, &RecordDialog::dataChanged, this, [this]() {
        loadRecords();
        emit dataChanged();
    });
    dialog.exec();
}


void RecordListDialog::editRecord()
{
    QListWidgetItem *currentItem = m_recordList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "提示", "请选择要编辑的记录");
        return;
    }

    int transactionId = currentItem->data(Qt::UserRole).toInt();
    Transaction transaction = m_transactionManager.getTransactionById(transactionId);

    if (transaction.isValid()) {
        RecordDialog dialog(m_userId, transaction, this);

        connect(&dialog, &RecordDialog::dataChanged, this, [this]() {
            loadRecords();
            emit dataChanged();
        });

        dialog.exec();
    }
}

void RecordListDialog::deleteRecord()
{
    QListWidgetItem *currentItem = m_recordList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "提示", "请选择要删除的记录");
        return;
    }

    int transactionId = currentItem->data(Qt::UserRole).toInt();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "确认删除",
        "确定要删除这条记录吗？此操作不可撤销。",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        if (m_transactionManager.deleteTransaction(transactionId)) {
            delete currentItem;
            updateSummary();
            emit dataChanged();  // 发出数据变化信号
            QMessageBox::information(this, "成功", "记录删除成功！");
        } else {
            QMessageBox::warning(this, "错误", "删除失败，请重试");
        }
    }
}

void RecordListDialog::searchRecords()
{
    QString keyword = m_searchEdit->text().trimmed();
    QDate startDate = m_startDateEdit->date();
    QDate endDate = m_endDateEdit->date();

    Transaction::Type type = Transaction::Type::Expense;
    if (m_typeFilter->currentText() == "仅收入") {
        type = Transaction::Type::Income;
    } else if (m_typeFilter->currentText() == "仅支出") {
        type = Transaction::Type::Expense;
    } else if (m_typeFilter->currentText() == "所有类型") {
        type = Transaction::Type::All;
    }

    auto transactions = m_queryService.searchRecords(keyword, startDate, endDate, type);

    // 应用排序
    QString sortField = "";
    bool ascending = false;

    // 根据UI选择确定排序字段
    switch (m_sortFieldCombo->currentIndex()) {
    case 0: sortField = "date"; break;     // 按日期排序
    case 1: sortField = "amount"; break;   // 按金额排序
    case 2: sortField = "category"; break; // 按分类排序
    }

    // 根据UI选择确定排序顺序
    ascending = (m_sortOrderCombo->currentIndex() == 1); // 0=降序, 1=升序

    // 应用排序
    if (!sortField.isEmpty()) {
        transactions = m_queryService.sortResults(transactions, sortField, ascending);
    }

    m_recordList->clear();
    double totalIncome = 0.0;
    double totalExpense = 0.0;

    for (const auto& transaction : transactions) {
        // 统计总额
        if (transaction.getType() == Transaction::Type::Income) {
            totalIncome += transaction.getAmount();
        } else {
            totalExpense += transaction.getAmount();
        }

        // 创建列表项
        QListWidgetItem *item = new QListWidgetItem();

        QString icon = transaction.getType() == Transaction::Type::Income ? "💰" : "💸";
        QString amountColor = transaction.getType() == Transaction::Type::Income ? "#4CAF50" : "#f44336";
        QString amountSign = transaction.getType() == Transaction::Type::Income ? "+" : "-";
        QString remarkText = transaction.getRemark();

        // 创建富文本内容 - 增强版，包含更多信息
        QString richText;

        if (remarkText.isEmpty()) {
            // 没有备注的简洁版本
            richText = QString(
                           "<table width='100%' cellpadding='8'>"
                           "<tr>"
                           "<td width='45' align='center' valign='middle' style='font-size: 20px;'>%1</td>"
                           "<td>"
                           "<div style='font-weight: bold; font-size: 15px; color: #333;'>%2</div>"
                           "<div style='font-size: 13px; color: #666; margin-top: 3px;'>%3 %4</div>"
                           "</td>"
                           "<td width='100' align='right' valign='middle'>"
                           "<div style='font-weight: bold; font-size: 16px; color: %5;'>%6%7</div>"
                           "</td>"
                           "</tr>"
                           "</table>"
                           ).arg(icon)
                           .arg(transaction.getCategory())
                           .arg(transaction.getDate().toString("MM/dd"))
                           .arg(transaction.getTime().toString("hh:mm"))
                           .arg(amountColor)
                           .arg(amountSign)
                           .arg(transaction.getAmount(), 0, 'f', 2);
        } else {
            // 有备注的详细版本
            richText = QString(
                           "<table width='100%' cellpadding='8'>"
                           "<tr>"
                           "<td width='45' align='center' valign='top' style='font-size: 20px; padding-top: 12px;'>%1</td>"
                           "<td>"
                           "<div style='font-weight: bold; font-size: 15px; color: #333;'>%2</div>"
                           "<div style='font-size: 13px; color: #666; margin-top: 3px;'>%3 %4</div>"
                           "<div style='font-size: 13px; color: #888; font-style: italic; margin-top: 5px;'>%5</div>"
                           "</td>"
                           "<td width='100' align='right' valign='top' style='padding-top: 12px;'>"
                           "<div style='font-weight: bold; font-size: 16px; color: %6;'>%7%8</div>"
                           "</td>"
                           "</tr>"
                           "</table>"
                           ).arg(icon)
                           .arg(transaction.getCategory())
                           .arg(transaction.getDate().toString("MM/dd"))
                           .arg(transaction.getTime().toString("hh:mm"))
                           .arg(remarkText)
                           .arg(amountColor)
                           .arg(amountSign)
                           .arg(transaction.getAmount(), 0, 'f', 2);
        }

        // 使用QTextDocument创建富文本
        QTextDocument doc;
        doc.setHtml(richText);

        // 创建自定义widget
        QWidget *widget = new QWidget();
        QHBoxLayout *layout = new QHBoxLayout(widget);
        layout->setContentsMargins(0, 0, 0, 0);

        QLabel *label = new QLabel();
        label->setTextFormat(Qt::RichText);
        label->setText(richText);
        label->setWordWrap(true);

        layout->addWidget(label);

        // 根据是否有备注设置不同高度
        int itemHeight = remarkText.isEmpty() ? 70 : 90;
        item->setSizeHint(QSize(widget->width(), itemHeight));

        m_recordList->addItem(item);
        m_recordList->setItemWidget(item, widget);

        // 保存transaction ID
        item->setData(Qt::UserRole, transaction.getTransactionId());
    }

    double balance = totalIncome - totalExpense;
    QString summaryText = QString("搜索结果: 收入 <span style='color: #4CAF50;'>¥%1</span> | "
                                  "支出 <span style='color: #f44336;'>¥%2</span> | "
                                  "余额 <span style='color: #2196F3;'>¥%3</span> | "
                                  "记录数: %4")
                              .arg(totalIncome, 0, 'f', 2)
                              .arg(totalExpense, 0, 'f', 2)
                              .arg(balance, 0, 'f', 2)
                              .arg(transactions.size());

    m_summaryLabel->setText(summaryText);
}
void RecordListDialog::applySorting()
{
    if (m_searchEdit->text().trimmed().isEmpty() &&
        m_typeFilter->currentIndex() == 0 &&
        m_startDateEdit->date() == QDate::currentDate().addMonths(-1) &&
        m_endDateEdit->date() == QDate::currentDate()) {
        loadRecords();
    } else {
        searchRecords();
    }
}

void RecordListDialog::onRecordDoubleClicked(QListWidgetItem *item)
{
    editRecord();
}

void RecordListDialog::showRecordContextMenu(const QPoint &pos)
{
    QListWidgetItem *item = m_recordList->itemAt(pos);
    if (!item) return;

    QMenu contextMenu(this);

    QAction *editAction = contextMenu.addAction("✏️ 编辑");
    QAction *deleteAction = contextMenu.addAction("🗑️ 删除");

    connect(editAction, &QAction::triggered, this, &RecordListDialog::editRecord);
    connect(deleteAction, &QAction::triggered, this, &RecordListDialog::deleteRecord);

    contextMenu.exec(m_recordList->mapToGlobal(pos));
}
