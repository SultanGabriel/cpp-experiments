#pragma once

#include "domain/auth/auth_session.h"
#include "domain/environment/api_environment.h"

#include <QObject>
#include <QString>

class AuthenticationGateway : public QObject {
    Q_OBJECT

public:
    explicit AuthenticationGateway(QObject* parent = nullptr)
        : QObject(parent)
    {
    }

    ~AuthenticationGateway() override = default;

public slots:
    virtual void signIn(const QString& email,
                        const QString& password,
                        const ApiEnvironment& environment,
                        const QString& deviceId) = 0;
    virtual void signOut() = 0;

signals:
    void signInSucceeded(const AuthSession& session);
    void signInFailed(const QString& message);
    void signedOut();
};
