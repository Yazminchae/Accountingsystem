#include "authservice.h"
#include <QCryptographicHash>

AuthService::AuthService()
    : m_dbManager(DatabaseManager::instance())
{
}

bool AuthService::login(const QString& username, const QString& password)
{
    QSqlQuery query(m_dbManager.getDatabase());
    query.prepare("SELECT user_id, username, email, password FROM users WHERE username = ?");
    query.addBindValue(username);

    if (!query.exec() || !query.next()) {
        return false;
    }

    // 在实际应用中应该使用更安全的密码哈希
    QString storedPassword = query.value(3).toString();
    if (storedPassword != password) { // 简化验证，实际应用应该使用哈希
        return false;
    }

    m_currentUser = User(
        query.value(0).toInt(),
        query.value(1).toString(),
        query.value(2).toString(),
        query.value(3).toString()
        );

    return true;
}

bool AuthService::registerUser(const QString& username, const QString& email, const QString& password)
{
    QSqlQuery query(m_dbManager.getDatabase());
    query.prepare("INSERT INTO users (username, email, password) VALUES (?, ?, ?)");
    query.addBindValue(username);
    query.addBindValue(email);
    query.addBindValue(password); // 在实际应用中应该哈希密码

    return query.exec();
}

void AuthService::logout()
{
    m_currentUser = User();
}

bool AuthService::resetPassword(const QString& email)
{
    // 实现密码重置逻辑
    QSqlQuery query(m_dbManager.getDatabase());
    query.prepare("SELECT user_id FROM users WHERE email = ?");
    query.addBindValue(email);

    if (query.exec() && query.next()) {
        return true;
    }

    return false;
}
