#pragma once

#include "authentication_gateway.h"

#include <QPointer>

class ApiSession;
class QJsonObject;
class QNetworkAccessManager;
class QNetworkReply;

class NetworkAuthenticationGateway final : public AuthenticationGateway {
    Q_OBJECT

public:
    explicit NetworkAuthenticationGateway(ApiSession* session,
                                          QObject* parent = nullptr);

public slots:
    void signIn(const QString& email,
                const QString& password,
                const ApiEnvironment& environment,
                const QString& deviceId) override;
    void signOut() override;

private:
    void authenticateWithReorder(const ApiEnvironment& environment,
                                 const QString& email,
                                 const QString& logifySessionToken,
                                 const QString& logifyIdToken);
    void finishWithError(const QString& message);

    ApiSession* m_session = nullptr;
    QNetworkAccessManager* m_network = nullptr;
    QPointer<QNetworkReply> m_activeReply;
};
