#ifndef USER_H
#define USER_H

#include <QString>
#include <QDateTime>

class User
{
public:
    User();
    User(int userId, const QString& username, const QString& email, const QString& password);

    // Getters
    int getUserId() const { return m_userId; }
    QString getUsername() const { return m_username; }
    QString getEmail() const { return m_email; }
    QString getPassword() const { return m_password; }
    QDateTime getCreatedAt() const { return m_createdAt; }

    // Setters
    void setUserId(int userId) { m_userId = userId; }
    void setUsername(const QString& username) { m_username = username; }
    void setEmail(const QString& email) { m_email = email; }
    void setPassword(const QString& password) { m_password = password; }
    void setCreatedAt(const QDateTime& createdAt) { m_createdAt = createdAt; }

    bool isValid() const { return m_userId > 0 && !m_username.isEmpty(); }

private:
    int m_userId;
    QString m_username;
    QString m_email;
    QString m_password;
    QDateTime m_createdAt;
};

#endif // USER_H
