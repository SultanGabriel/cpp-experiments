#pragma once

#include "domain/catalog/product_record.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QVector>

#include <optional>

namespace ProductJsonMapper {

ProductRecord fromObject(const QJsonObject& object);
QVector<ProductRecord> listFromDocument(const QJsonDocument& document);
std::optional<ProductRecord> singleFromDocument(const QJsonDocument& document);

} // namespace ProductJsonMapper
