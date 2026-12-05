#include "application_controller.h"

#include "application/application_state.h"
#include "infrastructure/auth/authentication_gateway.h"
#include "infrastructure/storage/environment_store.h"

ApplicationController::ApplicationController(
    ApplicationState* state,
    AuthenticationGateway* authenticationGateway,
    EnvironmentStore* environmentStore,
    QObject* parent)
    : QObject(parent)
    , m_state(state)
    , m_authenticationGateway(authenticationGateway)
    , m_environmentStore(environmentStore)
{
    if (!m_state || !m_authenticationGateway) {
        return;
    }

    connect(m_authenticationGateway, &AuthenticationGateway::signInSucceeded,
            m_state, &ApplicationState::completeAuthentication);
    connect(m_authenticationGateway, &AuthenticationGateway::signInFailed,
            m_state, &ApplicationState::failAuthentication);
    connect(m_authenticationGateway, &AuthenticationGateway::signedOut,
            m_state, &ApplicationState::clearSession);
}

void ApplicationController::authenticate(const QString& email,
                                         const QString& password,
                                         qint64 environmentId)
{
    if (!m_state || !m_authenticationGateway || !m_environmentStore
        || m_state->authenticationStatus()
            == ApplicationState::AuthenticationStatus::Authenticating) {
        return;
    }

    const auto environment = m_environmentStore->environment(environmentId);
    if (!environment.has_value()) {
        m_state->failAuthentication(
            QStringLiteral("Choose a configured environment before signing in."));
        return;
    }
    const QString deviceId = m_environmentStore->deviceId();
    if (deviceId.isEmpty()) {
        m_state->failAuthentication(
            QStringLiteral("Could not create the persistent device identifier."));
        return;
    }

    m_environmentStore->setSelectedEnvironmentId(environmentId);
    m_state->beginAuthentication();
    m_authenticationGateway->signIn(email, password, *environment, deviceId);
}

void ApplicationController::signOut()
{
    if (m_authenticationGateway) {
        m_authenticationGateway->signOut();
    }
}
