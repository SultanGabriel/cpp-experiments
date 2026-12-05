#include "product_json_mapper.h"

#include <QJsonArray>
#include <QJsonValue>
#include <QUrl>
#include <QtMath>

namespace {

QString stringValue(const QJsonObject& object,
                    std::initializer_list<QString> keys)
{
    for (const auto& key : keys) {
        const QString value = object.value(key).toVariant().toString();
        if (!value.isEmpty()) {
            return value;
        }
    }
    return {};
}

QJsonObject objectValue(const QJsonObject& object,
                        std::initializer_list<QString> keys)
{
    for (const auto& key : keys) {
        if (object.value(key).isObject()) {
            return object.value(key).toObject();
        }
    }
    return {};
}

double doubleValue(const QJsonObject& object,
                   std::initializer_list<QString> keys)
{
    for (const auto& key : keys) {
        const QJsonValue value = object.value(key);
        if (value.isDouble()) {
            return value.toDouble();
        }
        if (value.isString()) {
            bool ok = false;
            const double parsed = value.toString().toDouble(&ok);
            if (ok) {
                return parsed;
            }
        }
    }
    return 0.0;
}

int intValue(const QJsonObject& object,
             std::initializer_list<QString> keys)
{
    return static_cast<int>(qRound64(doubleValue(object, keys)));
}

QJsonObject supplierObject(const QJsonObject& product)
{
    const QJsonValue supplierValue = product.value(QStringLiteral("supplier"));
    if (supplierValue.isObject()) {
        return supplierValue.toObject();
    }
    const QJsonValue suppliersValue = product.value(QStringLiteral("suppliers"));
    if (suppliersValue.isArray() && !suppliersValue.toArray().isEmpty()) {
        const QJsonValue first = suppliersValue.toArray().first();
        if (first.isObject()) {
            return first.toObject();
        }
    }
    return {};
}

QString supplierName(const QJsonObject& product)
{
    const QJsonValue supplierValue = product.value(QStringLiteral("supplier"));
    if (supplierValue.isString()) {
        return supplierValue.toString();
    }
    return stringValue(
        supplierObject(product),
        {QStringLiteral("name"), QStringLiteral("supplierName")});
}

void collectImageUrls(const QJsonValue& value,
                      QStringList* result,
                      bool imageContext = false)
{
    if (!result) {
        return;
    }
    if (value.isString() && imageContext) {
        const QString candidate = value.toString().trimmed();
        const QUrl url(candidate);
        const bool remoteUrl = url.scheme() == QStringLiteral("http")
            || url.scheme() == QStringLiteral("https");
        const bool relativeAsset = url.isRelative()
            && (candidate.contains('/') || candidate.contains('.'));
        if (url.isValid() && (remoteUrl || relativeAsset)) {
            result->append(candidate);
        }
        return;
    }
    if (value.isArray()) {
        for (const auto& child : value.toArray()) {
            collectImageUrls(child, result, imageContext);
        }
        return;
    }
    if (value.isObject()) {
        const QJsonObject object = value.toObject();
        for (auto it = object.cbegin(); it != object.cend(); ++it) {
            const QString key = it.key().toLower();
            const bool childImageContext = imageContext
                || key.contains(QStringLiteral("image"))
                || key.contains(QStringLiteral("img"))
                || key.contains(QStringLiteral("photo"))
                || key.contains(QStringLiteral("logo"))
                || key.contains(QStringLiteral("thumbnail"));
            collectImageUrls(it.value(), result, childImageContext);
        }
    }
}

QJsonArray productArray(const QJsonDocument& document)
{
    if (document.isArray()) {
        return document.array();
    }
    if (!document.isObject()) {
        return {};
    }
    const QJsonObject object = document.object();
    for (const auto& key : {QStringLiteral("products"),
                            QStringLiteral("data"),
                            QStringLiteral("items")}) {
        if (object.value(key).isArray()) {
            return object.value(key).toArray();
        }
    }
    return {};
}

} // namespace

ProductRecord ProductJsonMapper::fromObject(const QJsonObject& object)
{
    ProductRecord product;
    product.rawData = object;
    product.id = stringValue(object,
                             {QStringLiteral("_id"), QStringLiteral("id")});
    product.articleNumber = stringValue(
        object, {QStringLiteral("articleNumber"),
                 QStringLiteral("article_number"),
                 QStringLiteral("article")});
    product.ean = stringValue(object,
                              {QStringLiteral("ean"), QStringLiteral("EAN")});
    product.cartonEan = stringValue(
        object, {QStringLiteral("cartonEan"),
                 QStringLiteral("boxEan"),
                 QStringLiteral("carton_ean")});
    product.name = stringValue(
        object, {QStringLiteral("productName"),
                 QStringLiteral("product_name"),
                 QStringLiteral("name")});
    product.description = stringValue(object, {QStringLiteral("description")});
    product.category = stringValue(object, {QStringLiteral("category")});
    product.productGroup = stringValue(
        object, {QStringLiteral("productGroup"),
                 QStringLiteral("product_group")});

    const QJsonObject batchGroup = objectValue(
        object, {QStringLiteral("batchGroup"), QStringLiteral("batch_group")});
    product.batchGroup = batchGroup.isEmpty()
        ? stringValue(object, {QStringLiteral("batchGroup"),
                               QStringLiteral("batch_group")})
        : stringValue(batchGroup, {QStringLiteral("name")});
    product.batchMinimumOrderQuantity = intValue(
        batchGroup, {QStringLiteral("truckMOQ"), QStringLiteral("batchMOQ"),
                     QStringLiteral("minimumOrderQuantity")});
    if (product.batchMinimumOrderQuantity == 0) {
        product.batchMinimumOrderQuantity = intValue(
            object, {QStringLiteral("batchMOQ"), QStringLiteral("batch_moq")});
    }

    const QJsonObject producer = objectValue(
        object, {QStringLiteral("producer"), QStringLiteral("brand")});
    product.brandName = producer.isEmpty()
        ? stringValue(object, {QStringLiteral("brandName"),
                               QStringLiteral("brand")})
        : stringValue(producer, {QStringLiteral("name")});
    product.producerGroup = stringValue(
        producer, {QStringLiteral("groupName"), QStringLiteral("group_name")});
    product.producerAddress = stringValue(
        producer, {QStringLiteral("address"), QStringLiteral("addressName")});
    product.supplier = supplierName(object);
    const QJsonObject supplier = supplierObject(object);
    product.supplierId = stringValue(
        supplier, {QStringLiteral("_id"), QStringLiteral("id")});
    if (product.supplier.isEmpty()) {
        product.supplier = stringValue(
            object, {QStringLiteral("supplierName"),
                     QStringLiteral("supplier_name")});
    }
    product.countryCode = stringValue(
        object, {QStringLiteral("country_code"), QStringLiteral("countryCode")});
    product.packaging = stringValue(
        object, {QStringLiteral("packaging"), QStringLiteral("packagingType")});
    product.pricePerCarton = doubleValue(
        object, {QStringLiteral("pricePerCarton"),
                 QStringLiteral("price_per_carton")});
    product.minimumOrderQuantity = intValue(
        object, {QStringLiteral("minOrderQuantity"),
                 QStringLiteral("minimumOrderQuantity"), QStringLiteral("MOQ")});

    const QJsonObject pallet = objectValue(object, {QStringLiteral("pallet")});
    product.cartonsPerPallet = intValue(
        pallet, {QStringLiteral("cartonPerPallet"),
                 QStringLiteral("cartonsPerPallet")});
    if (product.cartonsPerPallet == 0) {
        product.cartonsPerPallet = intValue(
            object, {QStringLiteral("cartonPerPallet"),
                     QStringLiteral("cartonsPerPallet")});
    }
    product.piecesPerCarton = intValue(
        pallet, {QStringLiteral("piecesPerCarton")});
    if (product.piecesPerCarton == 0) {
        product.piecesPerCarton = intValue(
            object, {QStringLiteral("piecesPerCarton")});
    }
    product.depositPerPiece = doubleValue(
        pallet, {QStringLiteral("pfandPerPiece"),
                 QStringLiteral("depositPerPiece")});
    if (product.depositPerPiece == 0.0) {
        product.depositPerPiece = doubleValue(
            object, {QStringLiteral("pfandPerPiece"),
                     QStringLiteral("depositPerPiece")});
    }
    const QJsonObject palletPrices = objectValue(
        pallet, {QStringLiteral("prices"), QStringLiteral("price")});
    product.thirtySecondPalletPrice = doubleValue(
        palletPrices, {QStringLiteral("thirtyTwoPallet"),
                       QStringLiteral("thirtySecondPallet")});
    product.sixteenthPalletPrice = doubleValue(
        palletPrices, {QStringLiteral("sixteenthPallet")});
    product.eighthPalletPrice = doubleValue(
        palletPrices, {QStringLiteral("eightPallet"),
                       QStringLiteral("eighthPallet")});
    product.quarterPalletPrice = doubleValue(
        palletPrices, {QStringLiteral("quarterPallet")});
    product.halfPalletPrice = doubleValue(
        palletPrices, {QStringLiteral("halfPallet")});
    product.fullPalletPrice = doubleValue(
        palletPrices, {QStringLiteral("fullPallet")});
    const QJsonObject supplierInfo = objectValue(
        object, {QStringLiteral("supplierInfo"),
                 QStringLiteral("supplier_info")});
    product.supplierFullPalletPrice = doubleValue(
        supplierInfo, {QStringLiteral("fullPalletPrice"),
                       QStringLiteral("full_pallet_price")});

    const QJsonObject weight = objectValue(
        object, {QStringLiteral("weightOrVolume")});
    product.weightPerCarton = stringValue(weight, {QStringLiteral("perCarton")});
    product.weightStandard = stringValue(weight, {QStringLiteral("standard")});
    const QJsonObject flags = object.value(QStringLiteral("flags")).toObject();
    const bool disabled = flags.value(QStringLiteral("disabled")).toBool(
        object.value(QStringLiteral("disabled")).toBool(false));
    product.onlyFullPallets = flags.value(
        QStringLiteral("onlyFullPallets")).toBool(false);
    product.showcaseDisplay = flags.value(
        QStringLiteral("showcaseDisplay")).toBool(false);
    product.status = disabled ? ProductStatus::Disabled : ProductStatus::Active;
    product.createdAt = QDateTime::fromString(
        stringValue(object,
                    {QStringLiteral("createdAt"), QStringLiteral("created_at")}),
        Qt::ISODate);
    product.updatedAt = QDateTime::fromString(
        stringValue(object,
                    {QStringLiteral("updatedAt"), QStringLiteral("updated_at")}),
        Qt::ISODate);
    product.serverVersion = intValue(
        object, {QStringLiteral("__v"), QStringLiteral("version")});
    collectImageUrls(object, &product.imageUrls);
    product.imageUrls.removeDuplicates();
    return product;
}

QVector<ProductRecord> ProductJsonMapper::listFromDocument(
    const QJsonDocument& document)
{
    QVector<ProductRecord> products;
    const QJsonArray items = productArray(document);
    products.reserve(items.size());
    for (const auto& value : items) {
        if (value.isObject()) {
            products.append(fromObject(value.toObject()));
        }
    }
    return products;
}

std::optional<ProductRecord> ProductJsonMapper::singleFromDocument(
    const QJsonDocument& document)
{
    if (!document.isObject()) {
        return std::nullopt;
    }
    QJsonObject object = document.object();
    for (const auto& key : {QStringLiteral("product"), QStringLiteral("data"),
                            QStringLiteral("item")}) {
        if (object.value(key).isObject()) {
            object = object.value(key).toObject();
            break;
        }
    }
    return fromObject(object);
}
