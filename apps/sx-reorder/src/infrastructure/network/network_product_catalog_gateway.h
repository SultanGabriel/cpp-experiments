#pragma once

#include "product_catalog_gateway.h"

#include <QPointer>

class ApiSession;
class QNetworkAccessManager;
class QNetworkReply;

class NetworkProductCatalogGateway final : public ProductCatalogGateway {
    Q_OBJECT

public:
    explicit NetworkProductCatalogGateway(ApiSession* session,
                                          QObject* parent = nullptr);

public slots:
    void refreshProducts() override;
    void loadProductDetails(const QString& productId) override;

private:
    ApiSession* m_session = nullptr;
    QNetworkAccessManager* m_network = nullptr;
    QPointer<QNetworkReply> m_activeReply;
    QPointer<QNetworkReply> m_activeDetailsReply;
};
