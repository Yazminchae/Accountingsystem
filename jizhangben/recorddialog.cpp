#include "RecordDialog.h"
#include <QDoubleValidator>

RecordDialog::RecordDialog(int userId, QWidget *parent)
    : QDialog(parent)
    , m_transactionManager(userId)
    , m_isEditMode(false)
    , m_userId(userId)
{
    setupUI();
    setWindowTitle("添加记录");
}

RecordDialog::RecordDialog(int userId, const Transaction& transaction, QWidget *parent)
    : QDialog(parent)
    , m_transactionManager(userId)
    , m_currentTransaction(transaction)
    , m_isEditMode(true)
    , m_userId(userId)
{
    setupUI();
    populateForm(transaction);
    setWindowTitle("编辑记录");
}

void RecordDialog::setupUI()
{
    setFixedSize(450, 500);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 类型选择
    QGroupBox *typeGroup = new QGroupBox("交易类型", this);
    QHBoxLayout *typeLayout = new QHBoxLayout(typeGroup);

    m_incomeRadio = new QRadioButton("💰 收入", this);
    m_expenseRadio = new QRadioButton("💸 支出", this);
    m_expenseRadio->setChecked(true);

    typeLayout->addWidget(m_incomeRadio);
    typeLayout->addWidget(m_expenseRadio);
    typeLayout->addStretch();

    // 表单
    QGroupBox *formGroup = new QGroupBox("交易信息", this);
    QFormLayout *formLayout = new QFormLayout(formGroup);

    m_amountEdit = new QLineEdit(this);
    m_amountEdit->setPlaceholderText("0.00");
    m_amountEdit->setValidator(new QDoubleValidator(0, 1000000, 2, this));
    m_amountEdit->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    m_categoryCombo = new QComboBox(this);
    m_categoryCombo->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");
    loadCategories();

    m_dateEdit = new QDateEdit(this);
    m_dateEdit->setDate(QDate::currentDate());
    m_dateEdit->setCalendarPopup(true);
    m_dateEdit->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    m_timeEdit = new QTimeEdit(this);
    m_timeEdit->setTime(QTime::currentTime());
    m_timeEdit->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    m_remarkEdit = new QTextEdit(this);
    m_remarkEdit->setPlaceholderText("请输入备注信息（选填）");
    m_remarkEdit->setMaximumHeight(80);
    m_remarkEdit->setStyleSheet("padding: 8px; border: 1px solid #ddd; border-radius: 4px;");

    formLayout->addRow("金额：", m_amountEdit);
    formLayout->addRow("分类：", m_categoryCombo);
    formLayout->addRow("日期：", m_dateEdit);
    formLayout->addRow("时间：", m_timeEdit);
    formLayout->addRow("备注：", m_remarkEdit);

    // 按钮
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    m_saveButton = new QPushButton(m_isEditMode ? "保存修改" : "确认添加", this);
    m_saveButton->setStyleSheet(R"(
        QPushButton {
            background-color: #4CAF50;
            color: white;
            border: none;
            padding: 10px 20px;
            border-radius: 5px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #45a049;
        }
        QPushButton:disabled {
            background-color: #cccccc;
            color: #666666;
        }
    )");

    m_deleteButton = new QPushButton("删除", this);
    m_deleteButton->setVisible(m_isEditMode);
    m_deleteButton->setStyleSheet(R"(
        QPushButton {
            background-color: #f44336;
            color: white;
            border: none;
            padding: 10px 20px;
            border-radius: 5px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #d32f2f;
        }
    )");

    m_cancelButton = new QPushButton("取消", this);
    m_cancelButton->setStyleSheet(R"(
        QPushButton {
            background-color: #6c757d;
            color: white;
            border: none;
            padding: 10px 20px;
            border-radius: 5px;
        }
        QPushButton:hover {
            background-color: #5a6268;
        }
    )");

    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_cancelButton);
    buttonLayout->addWidget(m_saveButton);

    // 组装主布局
    mainLayout->addWidget(typeGroup);
    mainLayout->addWidget(formGroup);
    mainLayout->addLayout(buttonLayout);

    // 连接信号槽
    connect(m_saveButton, &QPushButton::clicked, this, &RecordDialog::saveTransaction);
    connect(m_deleteButton, &QPushButton::clicked, this, &RecordDialog::deleteTransaction);
    connect(m_cancelButton, &QPushButton::clicked, this, &RecordDialog::reject);
    connect(m_amountEdit, &QLineEdit::textChanged, this, &RecordDialog::validateForm);
    connect(m_categoryCombo, &QComboBox::currentTextChanged, this, &RecordDialog::validateForm);

    validateForm(); // 初始验证
}

void RecordDialog::loadCategories()
{
    QStringList expenseCategories = {
        "🍔 餐饮", "🚗 交通", "🏠 住房", "🛍️ 购物",
        "💊 医疗", "🎮 娱乐", "📚 教育", "✈️ 旅行",
        "💼 办公", "📱 数码", "👕 服饰", "🔧 其他"
    };

    QStringList incomeCategories = {
        "💰 工资", "🎁 奖金", "📈 投资", "💼 兼职",
        "🏆 奖金", "🎯 分红", "📦 退款", "🔔 其他"
    };

    m_categoryCombo->clear();

    if (m_expenseRadio->isChecked()) {
        m_categoryCombo->addItems(expenseCategories);
    } else {
        m_categoryCombo->addItems(incomeCategories);
    }

    // 连接类型切换信号
    connect(m_incomeRadio, &QRadioButton::toggled, this, [this](bool checked) {
        loadCategories();
        validateForm();
    });
}

void RecordDialog::populateForm(const Transaction& transaction)
{
    if (transaction.getType() == Transaction::Type::Income) {
        m_incomeRadio->setChecked(true);
    } else {
        m_expenseRadio->setChecked(true);
    }

    m_amountEdit->setText(QString::number(transaction.getAmount(), 'f', 2));
    m_categoryCombo->setCurrentText(transaction.getCategory());
    m_dateEdit->setDate(transaction.getDate());
    m_timeEdit->setTime(transaction.getTime());
    m_remarkEdit->setText(transaction.getRemark());

    loadCategories(); // 确保分类列表正确加载
}

void RecordDialog::validateForm()
{
    bool valid = !m_amountEdit->text().isEmpty() &&
                 !m_categoryCombo->currentText().isEmpty() &&
                 m_amountEdit->text().toDouble() > 0;

    m_saveButton->setEnabled(valid);
}

void RecordDialog::saveTransaction()
{
    Transaction transaction;

    if (m_isEditMode) {
        transaction = m_currentTransaction;
    }

    // 设置交易属性
    transaction.setType(m_incomeRadio->isChecked() ? Transaction::Type::Income : Transaction::Type::Expense);
    transaction.setAmount(m_amountEdit->text().toDouble());
    transaction.setCategory(m_categoryCombo->currentText());
    transaction.setDate(m_dateEdit->date());
    transaction.setTime(m_timeEdit->time());
    transaction.setRemark(m_remarkEdit->toPlainText());

    bool success = false;
    if (m_isEditMode) {
        success = m_transactionManager.editTransaction(transaction);
    } else {
        success = m_transactionManager.addTransaction(transaction);
    }

    if (success) {
        QMessageBox::information(this, "成功", m_isEditMode ? "记录修改成功！" : "记录添加成功！");
        emit dataChanged();  // 发出数据变化信号
        accept();
    } else {
        QMessageBox::warning(this, "错误", "操作失败，请重试");
    }
}

void RecordDialog::deleteTransaction()
{
    if (!m_isEditMode) return;

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "确认删除",
        "确定要删除这条记录吗？此操作不可撤销。",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        if (m_transactionManager.deleteTransaction(m_currentTransaction.getTransactionId())) {
            QMessageBox::information(this, "成功", "记录删除成功！");
            emit dataChanged();  // 发出数据变化信号
            accept();
        } else {
            QMessageBox::warning(this, "错误", "删除失败，请重试");
        }
    }
}
