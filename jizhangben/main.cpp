#include <QApplication>
#include <QMessageBox>
#include "MainWindow.h"
#include "LoginDialog.h"
#include "DatabaseManager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 设置应用信息
    app.setApplicationName("智能记账本");
    app.setApplicationVersion("1.0.0");

    // 初始化数据库
    if (!DatabaseManager::instance().initializeDatabase()) {
        QMessageBox::critical(nullptr, "错误", "无法初始化数据库");
        return -1;
    }

    // 显示登录对话框
    LoginDialog loginDialog;
    if (loginDialog.exec() == QDialog::Accepted && loginDialog.isLoggedIn()) {
        // 获取登录的用户ID
        int userId = loginDialog.getCurrentUser().getUserId();

        // 创建并显示主窗口，传入用户ID
        MainWindow mainWindow(userId);
        mainWindow.show();

        return app.exec();
    }

    return 0;
}
