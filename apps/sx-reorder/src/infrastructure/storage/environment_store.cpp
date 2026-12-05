#include "environment_store.h"

#include <QDir>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QUuid>
#include <QVariant>

EnvironmentStore::EnvironmentStore()
    : m_connectionName(
          QStringLiteral("sx_reorder_environment_store_%1")
              .arg(reinterpret_cast<quintptr>(this)))
{
}

EnvironmentStore::~EnvironmentStore()
{
    if (m_database.isValid()) {
        m_database.close();
        m_database = {};
    }
    QSqlDatabase::removeDatabase(m_connectionName);
}

bool EnvironmentStore::open()
{
    if (m_database.isOpen()) {
        return true;
    }

    const QString applicationData =
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (applicationData.isEmpty() || !QDir().mkpath(applicationData)) {
        setError(QStringLiteral("Could not create the application data directory."));
        return false;
    }

    m_databasePath = QDir(applicationData).filePath(QStringLiteral("sx-reorder.db"));
    m_database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
    m_database.setDatabaseName(m_databasePath);
    if (!m_database.open()) {
        setError(m_database.lastError().text());
        return false;
    }

    QSqlQuery pragmas(m_database);
    pragmas.exec(QStringLiteral("PRAGMA busy_timeout = 5000"));
    pragmas.exec(QStringLiteral("PRAGMA foreign_keys = ON"));
    return createSchema();
}

bool EnvironmentStore::isOpen() const noexcept
{
    return m_database.isOpen();
}

QString EnvironmentStore::databasePath() const
{
    return m_databasePath;
}

QString EnvironmentStore::lastError() const
{
    return m_lastError;
}

QVector<ApiEnvironment> EnvironmentStore::environments()
{
    QVector<ApiEnvironment> result;
    if (!isOpen()) {
        return result;
    }

    QSqlQuery query(m_database);
    if (!query.exec(QStringLiteral(
            "SELECT id, name, reorder_base_url, logify_base_url, country_code "
            "FROM environments ORDER BY name COLLATE NOCASE"))) {
        setError(query.lastError().text());
        return result;
    }

    while (query.next()) {
        ApiEnvironment environment;
        environment.id = query.value(0).toLongLong();
        environment.name = query.value(1).toString();
        environment.reorderBaseUrl = QUrl(query.value(2).toString());
        environment.logifyBaseUrl = QUrl(query.value(3).toString());
        environment.countryCode = query.value(4).toString();
        result.append(environment);
    }
    return result;
}

std::optional<ApiEnvironment> EnvironmentStore::environment(qint64 id)
{
    if (!isOpen() || id <= 0) {
        return std::nullopt;
    }

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "SELECT id, name, reorder_base_url, logify_base_url, country_code "
        "FROM environments WHERE id = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        setError(query.lastError().text());
        return std::nullopt;
    }
    if (!query.next()) {
        return std::nullopt;
    }

    ApiEnvironment result;
    result.id = query.value(0).toLongLong();
    result.name = query.value(1).toString();
    result.reorderBaseUrl = QUrl(query.value(2).toString());
    result.logifyBaseUrl = QUrl(query.value(3).toString());
    result.countryCode = query.value(4).toString();
    return result;
}

bool EnvironmentStore::saveEnvironment(ApiEnvironment* environment)
{
    if (!isOpen() || !environment) {
        return false;
    }

    QSqlQuery query(m_database);
    if (environment->id > 0) {
        query.prepare(QStringLiteral(
            "UPDATE environments SET name = ?, reorder_base_url = ?, "
            "logify_base_url = ?, country_code = ? WHERE id = ?"));
        query.addBindValue(environment->name.trimmed());
        query.addBindValue(environment->reorderBaseUrl.toString(QUrl::RemovePath));
        query.addBindValue(environment->logifyBaseUrl.toString(QUrl::RemovePath));
        query.addBindValue(environment->countryCode.trimmed().toUpper());
        query.addBindValue(environment->id);
    } else {
        query.prepare(QStringLiteral(
            "INSERT INTO environments "
            "(name, reorder_base_url, logify_base_url, country_code) "
            "VALUES (?, ?, ?, ?)"));
        query.addBindValue(environment->name.trimmed());
        query.addBindValue(environment->reorderBaseUrl.toString(QUrl::RemovePath));
        query.addBindValue(environment->logifyBaseUrl.toString(QUrl::RemovePath));
        query.addBindValue(environment->countryCode.trimmed().toUpper());
    }

    if (!query.exec()) {
        setError(query.lastError().text());
        return false;
    }
    if (environment->id <= 0) {
        environment->id = query.lastInsertId().toLongLong();
    }
    return true;
}

bool EnvironmentStore::removeEnvironment(qint64 id)
{
    if (!isOpen() || id <= 0) {
        return false;
    }

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral("DELETE FROM environments WHERE id = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        setError(query.lastError().text());
        return false;
    }
    if (selectedEnvironmentId() == id) {
        setSetting(QStringLiteral("selected_environment_id"), QString());
    }
    return true;
}

qint64 EnvironmentStore::selectedEnvironmentId()
{
    return setting(QStringLiteral("selected_environment_id")).toLongLong();
}

bool EnvironmentStore::setSelectedEnvironmentId(qint64 id)
{
    if (id > 0 && !environment(id).has_value()) {
        setError(QStringLiteral("The selected environment no longer exists."));
        return false;
    }
    return setSetting(QStringLiteral("selected_environment_id"),
                      id > 0 ? QString::number(id) : QString());
}

QString EnvironmentStore::deviceId()
{
    QString value = setting(QStringLiteral("device_id"));
    if (!value.isEmpty()) {
        return value;
    }
    value = QUuid::createUuid().toString(QUuid::WithoutBraces);
    return setSetting(QStringLiteral("device_id"), value) ? value : QString();
}

QString EnvironmentStore::preference(const QString& key)
{
    return setting(QStringLiteral("preference.%1").arg(key));
}

bool EnvironmentStore::setPreference(const QString& key, const QString& value)
{
    return setSetting(QStringLiteral("preference.%1").arg(key), value);
}

bool EnvironmentStore::createSchema()
{
    QSqlQuery query(m_database);
    if (!query.exec(QStringLiteral(
            "CREATE TABLE IF NOT EXISTS environments ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "name TEXT NOT NULL COLLATE NOCASE UNIQUE,"
            "reorder_base_url TEXT NOT NULL,"
            "logify_base_url TEXT NOT NULL,"
            "country_code TEXT NOT NULL DEFAULT ''"
            ")"))) {
        setError(query.lastError().text());
        return false;
    }
    if (!query.exec(QStringLiteral(
            "CREATE TABLE IF NOT EXISTS settings ("
            "key TEXT PRIMARY KEY,"
            "value TEXT NOT NULL"
            ")"))) {
        setError(query.lastError().text());
        return false;
    }
    return true;
}

QString EnvironmentStore::setting(const QString& key)
{
    if (!isOpen()) {
        return {};
    }
    QSqlQuery query(m_database);
    query.prepare(QStringLiteral("SELECT value FROM settings WHERE key = ?"));
    query.addBindValue(key);
    if (!query.exec()) {
        setError(query.lastError().text());
        return {};
    }
    return query.next() ? query.value(0).toString() : QString();
}

bool EnvironmentStore::setSetting(const QString& key, const QString& value)
{
    if (!isOpen()) {
        return false;
    }
    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "INSERT INTO settings (key, value) VALUES (?, ?) "
        "ON CONFLICT(key) DO UPDATE SET value = excluded.value"));
    query.addBindValue(key);
    query.addBindValue(value);
    if (!query.exec()) {
        setError(query.lastError().text());
        return false;
    }
    return true;
}

void EnvironmentStore::setError(const QString& message)
{
    m_lastError = message;
}
