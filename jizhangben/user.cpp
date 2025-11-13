#include "user.h"

User::User()
    : m_userId(0)
{
}

User::User(int userId, const QString& username, const QString& email, const QString& password)
    : m_userId(userId)
    , m_username(username)
    , m_email(email)
    , m_password(password)
{
}
