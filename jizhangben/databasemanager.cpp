#include "DatabaseManager.h"

DatabaseManager::DatabaseManager()
{
    m_database = QSqlDatabase::addDatabase("QSQLITE");
    QString dbPath = getDatabasePath();
    m_database.setDatabaseName(dbPath);
}

DatabaseManager::~DatabaseManager()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
}

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

QString DatabaseManager::getDatabasePath()
{
    // 在用户文档目录创建应用数据文件夹
    QString documentsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QDir appDir(documentsPath + "/AccountingSystem");

    if (!appDir.exists()) {
        appDir.mkpath(".");
    }

    return appDir.filePath("accounting.db");
}

bool DatabaseManager::initializeDatabase()
{
    if (!m_database.open()) {
        qDebug() << "Failed to open database:" << m_database.lastError().text();
        return false;
    }

    if (!createTables()) {
        qDebug() << "Failed to create tables";
        return false;
    }

    return true;
}

bool DatabaseManager::createTables()
{
    QSqlQuery query;

    // 启用外键约束
    if (!query.exec("PRAGMA foreign_keys = ON")) {
        qDebug() << "Failed to enable foreign keys:" << query.lastError().text();
    }

    // 创建用户表
    QString userTable = R"(
        CREATE TABLE IF NOT EXISTS users (
            user_id INTEGER PRIMARY KEY AUTOINCREMENT,
            username VARCHAR(50) NOT NULL UNIQUE,
            email VARCHAR(100) NOT NULL UNIQUE,
            password VARCHAR(255) NOT NULL,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";

    if (!query.exec(userTable)) {
        qDebug() << "Failed to create users table:" << query.lastError().text();
        return false;
    }

    // 创建交易记录表
    QString transactionTable = R"(
        CREATE TABLE IF NOT EXISTS transactions (
            transaction_id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER NOT NULL,
            amount DECIMAL(10,2) NOT NULL,
            type TEXT NOT NULL CHECK(type IN ('income', 'expense')),
            category VARCHAR(50) NOT NULL,
            date DATE NOT NULL,
            time TIME NOT NULL,
            remark TEXT,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE
        )
    )";

    if (!query.exec(transactionTable)) {
        qDebug() << "Failed to create transactions table:" << query.lastError().text();
        return false;
    }

    // 创建索引以提高查询性能
    QString createIndexes = R"(
        CREATE INDEX IF NOT EXISTS idx_transactions_user_date ON transactions(user_id, date);
        CREATE INDEX IF NOT EXISTS idx_transactions_category ON transactions(category);
        CREATE INDEX IF NOT EXISTS idx_transactions_type ON transactions(type);
    )";

    if (!query.exec(createIndexes)) {
        qDebug() << "Failed to create indexes:" << query.lastError().text();
    }

    // 插入默认用户
    QString checkUser = "SELECT COUNT(*) FROM users WHERE username = 'admin'";
    if (query.exec(checkUser) && query.next() && query.value(0).toInt() == 0) {
        QString insertUser = R"(
            INSERT INTO users (username, email, password)
            VALUES ('admin', 'admin@example.com', 'admin123')
        )";
        if (!query.exec(insertUser)) {
            qDebug() << "Failed to insert default user:" << query.lastError().text();
        }

    }

    return true;
}

QSqlDatabase DatabaseManager::getDatabase() const
{
    return m_database;
}
