#include "LoginDialog.h"
#include <QMessageBox>
#include <QStackedWidget>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , m_loggedIn(false)
{
    setWindowTitle("登录 - 智能记账本");
    setFixedSize(400, 300);
    setModal(true);

    m_mainLayout = new QVBoxLayout(this);

    setupLoginUI();
    setupRegisterUI();

    // 默认显示登录界面
    m_loginWidget->setVisible(true);
    m_registerWidget->setVisible(false);
}

void LoginDialog::setupLoginUI()
{
    m_loginWidget = new QWidget(this);
    QVBoxLayout *loginLayout = new QVBoxLayout(m_loginWidget);

    QLabel *titleLabel = new QLabel("智能记账本", m_loginWidget);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #333; text-align: center;");

    QLabel *subtitleLabel = new QLabel("请登录您的账户", m_loginWidget);
    subtitleLabel->setStyleSheet("font-size: 14px; color: #666; text-align: center; margin-bottom: 20px;");

    QFormLayout *formLayout = new QFormLayout();

    m_usernameEdit = new QLineEdit(m_loginWidget);
    m_usernameEdit->setPlaceholderText("请输入用户名");
    m_usernameEdit->setStyleSheet("padding: 10px; border: 1px solid #ddd; border-radius: 5px;");

    m_passwordEdit = new QLineEdit(m_loginWidget);
    m_passwordEdit->setPlaceholderText("请输入密码");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setStyleSheet("padding: 10px; border: 1px solid #ddd; border-radius: 5px;");

    formLayout->addRow("用户名:", m_usernameEdit);
    formLayout->addRow("密码:", m_passwordEdit);

    m_loginButton = new QPushButton("登录", m_loginWidget);
    m_loginButton->setStyleSheet(R"(
        QPushButton {
            background-color: #4CAF50;
            color: white;
            border: none;
            padding: 12px;
            border-radius: 5px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #45a049;
        }
    )");

    m_registerButton = new QPushButton("注册新账户", m_loginWidget);
    m_registerButton->setStyleSheet(R"(
        QPushButton {
            background-color: transparent;
            color: #2196F3;
            border: 1px solid #2196F3;
            padding: 12px;
            border-radius: 5px;
        }
        QPushButton:hover {
            background-color: #2196F3;
            color: white;
        }
    )");

    loginLayout->addWidget(titleLabel);
    loginLayout->addWidget(subtitleLabel);
    loginLayout->addLayout(formLayout);
    loginLayout->addWidget(m_loginButton);
    loginLayout->addWidget(m_registerButton);

    m_mainLayout->addWidget(m_loginWidget);

    connect(m_loginButton, &QPushButton::clicked, this, &LoginDialog::attemptLogin);
    connect(m_registerButton, &QPushButton::clicked, this, &LoginDialog::showRegister);
    connect(m_usernameEdit, &QLineEdit::returnPressed, this, &LoginDialog::attemptLogin);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::attemptLogin);
}

void LoginDialog::setupRegisterUI()
{
    m_registerWidget = new QWidget(this);
    QVBoxLayout *registerLayout = new QVBoxLayout(m_registerWidget);

    QLabel *titleLabel = new QLabel("注册新账户", m_registerWidget);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #333; text-align: center;");

    QFormLayout *formLayout = new QFormLayout();

    m_regUsernameEdit = new QLineEdit(m_registerWidget);
    m_regUsernameEdit->setPlaceholderText("请输入用户名");
    m_regUsernameEdit->setStyleSheet("padding: 20px; border: 1px solid #ddd; border-radius: 5px;");

    m_regEmailEdit = new QLineEdit(m_registerWidget);
    m_regEmailEdit->setPlaceholderText("请输入邮箱");
    m_regEmailEdit->setStyleSheet("padding: 20px; border: 1px solid #ddd; border-radius: 5px;");

    m_regPasswordEdit = new QLineEdit(m_registerWidget);
    m_regPasswordEdit->setPlaceholderText("请输入密码");
    m_regPasswordEdit->setEchoMode(QLineEdit::Password);
    m_regPasswordEdit->setStyleSheet("padding: 20px; border: 1px solid #ddd; border-radius: 5px;");

    m_regConfirmPasswordEdit = new QLineEdit(m_registerWidget);
    m_regConfirmPasswordEdit->setPlaceholderText("请确认密码");
    m_regConfirmPasswordEdit->setEchoMode(QLineEdit::Password);
    m_regConfirmPasswordEdit->setStyleSheet("padding: 20px; border: 1px solid #ddd; border-radius: 5px;");

    formLayout->addRow("用户名:", m_regUsernameEdit);
    formLayout->addRow("邮箱:", m_regEmailEdit);
    formLayout->addRow("密码:", m_regPasswordEdit);
    formLayout->addRow("确认密码:", m_regConfirmPasswordEdit);

    m_confirmRegisterButton = new QPushButton("注册", m_registerWidget);
    m_confirmRegisterButton->setStyleSheet(R"(
        QPushButton {
            background-color: #4CAF50;
            color: white;
            border: none;
            padding: 12px;
            border-radius: 5px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #45a049;
        }
    )");

    m_backToLoginButton = new QPushButton("返回登录", m_registerWidget);
    m_backToLoginButton->setStyleSheet(R"(
        QPushButton {
            background-color: transparent;
            color: #666;
            border: 1px solid #ddd;
            padding: 12px;
            border-radius: 5px;
        }
        QPushButton:hover {
            background-color: #f5f5f5;
        }
    )");

    registerLayout->addWidget(titleLabel);
    registerLayout->addLayout(formLayout);
    registerLayout->addWidget(m_confirmRegisterButton);
    registerLayout->addWidget(m_backToLoginButton);

    m_mainLayout->addWidget(m_registerWidget);

    connect(m_confirmRegisterButton, &QPushButton::clicked, this, &LoginDialog::registerUser);
    connect(m_backToLoginButton, &QPushButton::clicked, this, [this]() {
        m_loginWidget->setVisible(true);
        m_registerWidget->setVisible(false);
    });
}

void LoginDialog::attemptLogin()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请输入用户名和密码");
        return;
    }

    if (m_authService.login(username, password)) {
        m_currentUser = m_authService.getCurrentUser();
        m_loggedIn = true;
        accept();
    } else {
        QMessageBox::warning(this, "登录失败", "用户名或密码错误");
    }
}

void LoginDialog::showRegister()
{
    m_loginWidget->setVisible(false);
    m_registerWidget->setVisible(true);

    // 清空注册表单
    m_regUsernameEdit->clear();
    m_regEmailEdit->clear();
    m_regPasswordEdit->clear();
    m_regConfirmPasswordEdit->clear();
}

void LoginDialog::registerUser()
{
    QString username = m_regUsernameEdit->text().trimmed();
    QString email = m_regEmailEdit->text().trimmed();
    QString password = m_regPasswordEdit->text();
    QString confirmPassword = m_regConfirmPasswordEdit->text();

    if (username.isEmpty() || email.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请填写所有字段");
        return;
    }

    if (password != confirmPassword) {
        QMessageBox::warning(this, "输入错误", "两次输入的密码不一致");
        return;
    }

    if (password.length() < 6) {
        QMessageBox::warning(this, "输入错误", "密码长度至少为6位");
        return;
    }

    if (m_authService.registerUser(username, email, password)) {
        QMessageBox::information(this, "注册成功", "账户注册成功，请使用新账户登录");
        m_loginWidget->setVisible(true);
        m_registerWidget->setVisible(false);

        // 自动填充登录表单
        m_usernameEdit->setText(username);
        m_passwordEdit->clear();
        m_passwordEdit->setFocus();
    } else {
        QMessageBox::warning(this, "注册失败", "用户名或邮箱已存在");
    }
}
