#pragma once

#include <QDateTime>
#include <QJsonObject>
#include <QMetaType>
#include <QString>
#include <QStringList>

enum class ProductStatus {
    Active,
    Disabled,
};

struct ProductRecord {
    QString id;
    QString articleNumber;
    QString ean;
    QString cartonEan;
    QString name;
    QString description;
    QString category;
    QString productGroup;
    QString batchGroup;
    QString brandName;
    QString producerGroup;
    QString producerAddress;
    QString supplier;
    QString supplierId;
    QString countryCode;
    QString packaging;
    QString weightPerCarton;
    QString weightStandard;
    double pricePerCarton = 0.0;
    double depositPerPiece = 0.0;
    double supplierFullPalletPrice = 0.0;
    double thirtySecondPalletPrice = 0.0;
    double sixteenthPalletPrice = 0.0;
    double eighthPalletPrice = 0.0;
    double quarterPalletPrice = 0.0;
    double halfPalletPrice = 0.0;
    double fullPalletPrice = 0.0;
    int minimumOrderQuantity = 0;
    int batchMinimumOrderQuantity = 0;
    int cartonsPerPallet = 0;
    int piecesPerCarton = 0;
    int serverVersion = 0;
    bool onlyFullPallets = false;
    bool showcaseDisplay = false;
    QStringList imageUrls;
    ProductStatus status = ProductStatus::Active;
    QDateTime createdAt;
    QDateTime updatedAt;
    QJsonObject rawData;
};

Q_DECLARE_METATYPE(ProductRecord)
