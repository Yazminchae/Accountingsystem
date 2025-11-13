#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include "AuthService.h"

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    LoginDialog(QWidget *parent = nullptr);
    bool isLoggedIn() const { return m_loggedIn; }
    User getCurrentUser() const { return m_currentUser; }

private slots:
    void attemptLogin();
    void showRegister();
    void registerUser();

private:
    void setupLoginUI();
    void setupRegisterUI();

    AuthService m_authService;
    User m_currentUser;
    bool m_loggedIn;

    // 登录界面组件
    QWidget *m_loginWidget;
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QPushButton *m_loginButton;
    QPushButton *m_registerButton;

    // 注册界面组件
    QWidget *m_registerWidget;
    QLineEdit *m_regUsernameEdit;
    QLineEdit *m_regEmailEdit;
    QLineEdit *m_regPasswordEdit;
    QLineEdit *m_regConfirmPasswordEdit;
    QPushButton *m_confirmRegisterButton;
    QPushButton *m_backToLoginButton;

    QVBoxLayout *m_mainLayout;
};

#endif // LOGINDIALOG_H
