#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include "User.h"
#include "DatabaseManager.h"
#include <QString>

class AuthService
{
public:
    AuthService();

    bool login(const QString& username, const QString& password);
    bool registerUser(const QString& username, const QString& email, const QString& password);
    void logout();
    bool isLoggedIn() const { return m_currentUser.isValid(); }
    User getCurrentUser() const { return m_currentUser; }
    bool resetPassword(const QString& email);

private:
    User m_currentUser;
    DatabaseManager& m_dbManager;
};
#endif // AUTHSERVICE_H
