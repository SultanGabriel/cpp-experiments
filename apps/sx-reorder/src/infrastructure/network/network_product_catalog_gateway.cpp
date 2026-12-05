#include "network_product_catalog_gateway.h"

#include "infrastructure/network/api_session.h"
#include "infrastructure/network/product_json_mapper.h"

#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrlQuery>

namespace {

QUrl apiUrl(const ApiEnvironment& environment, const QString& endpoint)
{
    QUrl url = environment.reorderBaseUrl;
    QString path = url.path();
    if (path.endsWith('/')) {
        path.chop(1);
    }
    if (!path.endsWith(QStringLiteral("/api"))) {
        path += QStringLiteral("/api");
    }
    QString suffix = endpoint;
    if (!suffix.startsWith('/')) {
        suffix.prepend('/');
    }
    url.setPath(path + suffix);
    QUrlQuery query;
    if (!environment.countryCode.trimmed().isEmpty()) {
        query.addQueryItem(QStringLiteral("country_code"),
                           environment.countryCode.trimmed().toUpper());
    }
    url.setQuery(query);
    return url;
}

QNetworkRequest authenticatedRequest(const ApiSession& session,
                                     const QUrl& url)
{
    QNetworkRequest request(url);
    request.setRawHeader("Accept", "application/json");
    request.setRawHeader("Authorization",
                         QByteArrayLiteral("Bearer ")
                             + session.reorderToken().toUtf8());
    request.setTransferTimeout(30000);
    return request;
}

QString responseError(QNetworkReply* reply, const QJsonDocument& document)
{
    QString message;
    if (document.isObject()) {
        message = document.object().value(QStringLiteral("message")).toString();
        if (message.isEmpty()) {
            message = document.object().value(QStringLiteral("error")).toString();
        }
    }
    return message.isEmpty() ? reply->errorString() : message;
}

bool isSuccessful(QNetworkReply* reply)
{
    const int status = reply->attribute(
        QNetworkRequest::HttpStatusCodeAttribute).toInt();
    return reply->error() == QNetworkReply::NoError
        && status >= 200 && status < 300;
}

} // namespace

NetworkProductCatalogGateway::NetworkProductCatalogGateway(ApiSession* session,
                                                             QObject* parent)
    : ProductCatalogGateway(parent)
    , m_session(session)
    , m_network(new QNetworkAccessManager(this))
{
}

void NetworkProductCatalogGateway::refreshProducts()
{
    if (m_activeReply) {
        return;
    }
    if (!m_session || !m_session->isAuthenticated()) {
        emit loadingFailed(QStringLiteral("Sign in before loading the server catalog."));
        return;
    }

    emit loadingChanged(true);
    m_activeReply = m_network->get(authenticatedRequest(
        *m_session,
        apiUrl(m_session->environment(), QStringLiteral("/products"))));
    connect(m_activeReply, &QNetworkReply::finished, this, [this]() {
        QNetworkReply* reply = m_activeReply;
        m_activeReply = nullptr;
        emit loadingChanged(false);
        if (!reply) {
            emit loadingFailed(QStringLiteral("The product request was cancelled."));
            return;
        }

        const QJsonDocument document = QJsonDocument::fromJson(reply->readAll());
        if (!isSuccessful(reply)) {
            const QString message = responseError(reply, document);
            reply->deleteLater();
            emit loadingFailed(message);
            return;
        }

        const QVector<ProductRecord> products =
            ProductJsonMapper::listFromDocument(document);
        reply->deleteLater();
        emit productsLoaded(products);
    });
}

void NetworkProductCatalogGateway::loadProductDetails(const QString& productId)
{
    if (productId.trimmed().isEmpty()) {
        return;
    }
    if (m_activeDetailsReply) {
        m_activeDetailsReply->disconnect(this);
        m_activeDetailsReply->abort();
        m_activeDetailsReply->deleteLater();
        m_activeDetailsReply = nullptr;
    }
    if (!m_session || !m_session->isAuthenticated()) {
        emit productDetailsFailed(
            QStringLiteral("Sign in before loading product details."));
        return;
    }

    const QString encodedId = QString::fromUtf8(
        QUrl::toPercentEncoding(productId.trimmed()));
    emit productDetailsLoadingChanged(true);
    m_activeDetailsReply = m_network->get(authenticatedRequest(
        *m_session,
        apiUrl(m_session->environment(),
               QStringLiteral("/products/getproductbyid/%1").arg(encodedId))));
    connect(m_activeDetailsReply, &QNetworkReply::finished, this, [this]() {
        QNetworkReply* reply = m_activeDetailsReply;
        m_activeDetailsReply = nullptr;
        emit productDetailsLoadingChanged(false);
        if (!reply) {
            emit productDetailsFailed(
                QStringLiteral("The product-details request was cancelled."));
            return;
        }

        const QJsonDocument document = QJsonDocument::fromJson(reply->readAll());
        if (!isSuccessful(reply)) {
            const QString message = responseError(reply, document);
            reply->deleteLater();
            emit productDetailsFailed(message);
            return;
        }

        const auto product = ProductJsonMapper::singleFromDocument(document);
        reply->deleteLater();
        if (!product.has_value()) {
            emit productDetailsFailed(
                QStringLiteral("The server returned no product object."));
            return;
        }
        emit productDetailsLoaded(*product);
    });
}
