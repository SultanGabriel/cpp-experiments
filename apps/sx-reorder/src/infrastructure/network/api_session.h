#pragma once

#include "domain/environment/api_environment.h"

#include <QString>

class ApiSession final {
public:
    bool isAuthenticated() const noexcept;
    const ApiEnvironment& environment() const noexcept;
    QString reorderToken() const;
    QString logifySessionToken() const;
    QString logifyIdToken() const;

    void setAuthenticated(const ApiEnvironment& environment,
                          const QString& reorderToken,
                          const QString& logifySessionToken,
                          const QString& logifyIdToken);
    void clear();

private:
    ApiEnvironment m_environment;
    QString m_reorderToken;
    QString m_logifySessionToken;
    QString m_logifyIdToken;
};
