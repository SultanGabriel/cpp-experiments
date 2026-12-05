#pragma once

#include <QDateTime>
#include <QString>

struct AuthSession {
    qint64 environmentId = 0;
    QString email;
    QString displayName;
    QString environment;
    QDateTime authenticatedAt;

    bool isValid() const noexcept
    {
        return !email.trimmed().isEmpty() && authenticatedAt.isValid();
    }
};
