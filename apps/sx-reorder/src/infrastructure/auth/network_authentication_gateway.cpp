#include "network_authentication_gateway.h"

#include "infrastructure/network/api_session.h"

#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>

namespace {

QUrl appendPath(QUrl baseUrl, const QString& path)
{
    QString basePath = baseUrl.path();
    if (basePath.endsWith('/')) {
        basePath.chop(1);
    }
    QString suffix = path;
    if (!suffix.startsWith('/')) {
        suffix.prepend('/');
    }
    baseUrl.setPath(basePath + suffix);
    baseUrl.setQuery({});
    baseUrl.setFragment({});
    return baseUrl;
}

QUrl reorderApiUrl(const ApiEnvironment& environment, const QString& path)
{
    QUrl baseUrl = environment.reorderBaseUrl;
    QString basePath = baseUrl.path();
    if (basePath.endsWith('/')) {
        basePath.chop(1);
    }
    if (!basePath.endsWith(QStringLiteral("/api"))) {
        basePath += QStringLiteral("/api");
    }
    baseUrl.setPath(basePath);
    return appendPath(baseUrl, path);
}

QNetworkRequest jsonRequest(const QUrl& url)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader,
                      QStringLiteral("application/json"));
    request.setRawHeader("Accept", "application/json");
    request.setTransferTimeout(20000);
    return request;
}

QJsonObject responseObject(QNetworkReply* reply)
{
    const QJsonDocument document = QJsonDocument::fromJson(reply->readAll());
    return document.isObject() ? document.object() : QJsonObject();
}

QString errorMessage(QNetworkReply* reply,
                     const QJsonObject& response,
                     const QString& fallback)
{
    const QString serverMessage = response.value(QStringLiteral("message")).toString();
    if (!serverMessage.trimmed().isEmpty()) {
        return serverMessage;
    }
    const QString serverError = response.value(QStringLiteral("error")).toString();
    if (!serverError.trimmed().isEmpty()) {
        return serverError;
    }
    if (reply->error() != QNetworkReply::NoError) {
        return reply->errorString();
    }
    return fallback;
}

QString objectString(const QJsonObject& object,
                     const QString& first,
                     const QString& second = {})
{
    QString value = object.value(first).toString();
    if (value.isEmpty() && !second.isEmpty()) {
        value = object.value(second).toString();
    }
    return value;
}

} // namespace

NetworkAuthenticationGateway::NetworkAuthenticationGateway(ApiSession* session,
                                                             QObject* parent)
    : AuthenticationGateway(parent)
    , m_session(session)
    , m_network(new QNetworkAccessManager(this))
{
}

void NetworkAuthenticationGateway::signIn(const QString& email,
                                          const QString& password,
                                          const ApiEnvironment& environment,
                                          const QString& deviceId)
{
    if (m_activeReply || !m_session) {
        return;
    }
    if (!environment.isValid()) {
        finishWithError(QStringLiteral("The selected environment is incomplete."));
        return;
    }

    QJsonObject payload;
    payload.insert(QStringLiteral("email"), email.trimmed());
    payload.insert(QStringLiteral("password"), password);
    payload.insert(QStringLiteral("device_id"), deviceId);
    QByteArray requestBody = QJsonDocument(payload).toJson(QJsonDocument::Compact);

    const QUrl loginUrl = appendPath(environment.logifyBaseUrl,
                                     QStringLiteral("/login"));
    m_activeReply = m_network->post(jsonRequest(loginUrl), requestBody);
    requestBody.fill('\0');
    requestBody.clear();

    connect(m_activeReply, &QNetworkReply::finished, this,
            [this, environment, email]() {
        QNetworkReply* reply = m_activeReply;
        m_activeReply = nullptr;
        if (!reply) {
            finishWithError(QStringLiteral("The authentication request was cancelled."));
            return;
        }

        const int status = reply->attribute(
            QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QJsonObject response = responseObject(reply);
        if (reply->error() != QNetworkReply::NoError || status < 200 || status >= 300) {
            const QString message = errorMessage(
                reply, response, QStringLiteral("Logify authentication failed."));
            reply->deleteLater();
            finishWithError(message);
            return;
        }

        const QString sessionToken = response.value(
            QStringLiteral("session_token")).toString();
        const QString idToken = response.value(
            QStringLiteral("id_token")).toString();
        reply->deleteLater();
        if (sessionToken.isEmpty() || idToken.isEmpty()) {
            finishWithError(errorMessage(
                reply, response,
                QStringLiteral("Logify did not return the required credentials.")));
            return;
        }

        authenticateWithReorder(environment, email.trimmed(), sessionToken, idToken);
    });
}

void NetworkAuthenticationGateway::authenticateWithReorder(
    const ApiEnvironment& environment,
    const QString& email,
    const QString& logifySessionToken,
    const QString& logifyIdToken)
{
    QJsonObject payload;
    payload.insert(QStringLiteral("logify_session_token"), logifySessionToken);
    payload.insert(QStringLiteral("logify_id_token"), logifyIdToken);
    QByteArray requestBody = QJsonDocument(payload).toJson(QJsonDocument::Compact);

    m_activeReply = m_network->post(
        jsonRequest(reorderApiUrl(environment, QStringLiteral("/users/login"))),
        requestBody);
    requestBody.fill('\0');
    requestBody.clear();

    connect(m_activeReply, &QNetworkReply::finished, this,
            [this, environment, email, logifySessionToken, logifyIdToken]() {
        QNetworkReply* reply = m_activeReply;
        m_activeReply = nullptr;
        if (!reply) {
            finishWithError(QStringLiteral("The Reorder authentication request was cancelled."));
            return;
        }

        const int status = reply->attribute(
            QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QJsonObject response = responseObject(reply);
        if (reply->error() != QNetworkReply::NoError || status < 200 || status >= 300) {
            const QString message = errorMessage(
                reply, response, QStringLiteral("Reorder authentication failed."));
            reply->deleteLater();
            finishWithError(message);
            return;
        }

        const QString reorderToken = response.value(QStringLiteral("token")).toString();
        const QJsonObject user = response.value(QStringLiteral("user")).toObject();
        reply->deleteLater();
        if (reorderToken.isEmpty()) {
            finishWithError(QStringLiteral("Reorder did not return an access token."));
            return;
        }

        QJsonObject identity = user;
        const QJsonObject general = user.value(QStringLiteral("general")).toObject();
        if (!general.isEmpty()) {
            identity = general;
        }
        QString userEmail = objectString(identity, QStringLiteral("email"));
        if (userEmail.isEmpty()) {
            userEmail = email;
        }
        QString displayName = objectString(identity, QStringLiteral("first_name"),
                                           QStringLiteral("firstName"));
        const QString lastName = objectString(identity, QStringLiteral("last_name"),
                                              QStringLiteral("lastName"));
        if (!lastName.isEmpty()) {
            displayName = QStringLiteral("%1 %2").arg(displayName, lastName).trimmed();
        }
        if (displayName.isEmpty()) {
            displayName = userEmail.section('@', 0, 0);
        }

        m_session->setAuthenticated(environment, reorderToken,
                                    logifySessionToken, logifyIdToken);
        AuthSession session;
        session.environmentId = environment.id;
        session.email = userEmail;
        session.displayName = displayName;
        session.environment = environment.name;
        session.authenticatedAt = QDateTime::currentDateTimeUtc();
        emit signInSucceeded(session);
    });
}

void NetworkAuthenticationGateway::signOut()
{
    if (m_activeReply) {
        m_activeReply->disconnect(this);
        m_activeReply->abort();
        m_activeReply->deleteLater();
        m_activeReply = nullptr;
    }

    if (!m_session || !m_session->isAuthenticated()) {
        if (m_session) {
            m_session->clear();
        }
        emit signedOut();
        return;
    }

    QNetworkRequest request = jsonRequest(
        reorderApiUrl(m_session->environment(), QStringLiteral("/users/logout")));
    request.setRawHeader("Authorization",
                         QByteArrayLiteral("Bearer ")
                             + m_session->reorderToken().toUtf8());
    m_activeReply = m_network->deleteResource(request);
    connect(m_activeReply, &QNetworkReply::finished, this, [this]() {
        if (m_activeReply) {
            m_activeReply->deleteLater();
            m_activeReply = nullptr;
        }
        m_session->clear();
        emit signedOut();
    });
}

void NetworkAuthenticationGateway::finishWithError(const QString& message)
{
    if (m_session) {
        m_session->clear();
    }
    emit signInFailed(message);
}
