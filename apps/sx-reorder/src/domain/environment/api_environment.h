#pragma once

#include <QMetaType>
#include <QString>
#include <QUrl>

struct ApiEnvironment {
    qint64 id = 0;
    QString name;
    QUrl reorderBaseUrl;
    QUrl logifyBaseUrl;
    QString countryCode;

    bool isValid() const noexcept
    {
        const auto validHttpUrl = [](const QUrl& url) {
            return url.isValid()
                && (url.scheme() == QStringLiteral("http")
                    || url.scheme() == QStringLiteral("https"))
                && !url.host().isEmpty();
        };
        return id > 0 && !name.trimmed().isEmpty()
            && validHttpUrl(reorderBaseUrl)
            && validHttpUrl(logifyBaseUrl);
    }
};

Q_DECLARE_METATYPE(ApiEnvironment)
