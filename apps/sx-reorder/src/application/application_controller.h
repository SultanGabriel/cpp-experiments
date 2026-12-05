#pragma once

#include <QObject>
#include <QString>

class ApplicationState;
class AuthenticationGateway;
class EnvironmentStore;

class ApplicationController final : public QObject {
    Q_OBJECT

public:
    explicit ApplicationController(ApplicationState* state,
                                   AuthenticationGateway* authenticationGateway,
                                   EnvironmentStore* environmentStore,
                                   QObject* parent = nullptr);

public slots:
    void authenticate(const QString& email,
                      const QString& password,
                      qint64 environmentId);
    void signOut();

private:
    ApplicationState* m_state = nullptr;
    AuthenticationGateway* m_authenticationGateway = nullptr;
    EnvironmentStore* m_environmentStore = nullptr;
};
