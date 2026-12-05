#pragma once

#include "domain/catalog/product_record.h"

#include <QObject>
#include <QVector>

class ProductCatalogGateway : public QObject {
    Q_OBJECT

public:
    explicit ProductCatalogGateway(QObject* parent = nullptr)
        : QObject(parent)
    {
    }

    ~ProductCatalogGateway() override = default;

public slots:
    virtual void refreshProducts() = 0;
    virtual void loadProductDetails(const QString& productId) = 0;

signals:
    void loadingChanged(bool loading);
    void productsLoaded(const QVector<ProductRecord>& products);
    void loadingFailed(const QString& message);
    void productDetailsLoadingChanged(bool loading);
    void productDetailsLoaded(const ProductRecord& product);
    void productDetailsFailed(const QString& message);
};
