#pragma once

#include "domain/environment/api_environment.h"

#include <QSqlDatabase>
#include <QString>
#include <QVector>

#include <optional>

class EnvironmentStore final {
public:
    EnvironmentStore();
    ~EnvironmentStore();

    EnvironmentStore(const EnvironmentStore&) = delete;
    EnvironmentStore& operator=(const EnvironmentStore&) = delete;

    bool open();
    bool isOpen() const noexcept;
    QString databasePath() const;
    QString lastError() const;

    QVector<ApiEnvironment> environments();
    std::optional<ApiEnvironment> environment(qint64 id);
    bool saveEnvironment(ApiEnvironment* environment);
    bool removeEnvironment(qint64 id);

    qint64 selectedEnvironmentId();
    bool setSelectedEnvironmentId(qint64 id);
    QString deviceId();
    QString preference(const QString& key);
    bool setPreference(const QString& key, const QString& value);

private:
    bool createSchema();
    QString setting(const QString& key);
    bool setSetting(const QString& key, const QString& value);
    void setError(const QString& message);

    QString m_connectionName;
    QString m_databasePath;
    QString m_lastError;
    QSqlDatabase m_database;
};
