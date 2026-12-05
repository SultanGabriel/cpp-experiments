#include "catalog_table_model.h"

#include <QJsonDocument>
#include <QLocale>

namespace {

QString displayNumber(double value, int precision = 2)
{
    return value == 0.0
        ? QStringLiteral("—")
        : QLocale().toString(value, 'f', precision);
}

QString displayInteger(int value)
{
    return value == 0 ? QStringLiteral("—") : QLocale().toString(value);
}

QString displayDate(const QDateTime& value)
{
    return value.isValid()
        ? QLocale().toString(value.toLocalTime(), QLocale::ShortFormat)
        : QStringLiteral("—");
}

} // namespace

CatalogTableModel::CatalogTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{
}

int CatalogTableModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : m_products.size();
}

int CatalogTableModel::columnCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : ColumnCount;
}

QVariant CatalogTableModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_products.size()
        || index.column() < 0 || index.column() >= ColumnCount) {
        return {};
    }
    const auto& product = m_products.at(index.row());
    if (role == Qt::DisplayRole) {
        return displayValue(product, index.column());
    }
    if (role == SortRole) {
        return sortValue(product, index.column());
    }
    if (role == SearchRole) {
        return m_searchValues.value(index.row());
    }
    if (role == Qt::ToolTipRole) {
        if (index.column() == DescriptionColumn) {
            return product.description;
        }
        if (index.column() == NameColumn) {
            return QStringLiteral("%1\n%2").arg(product.name, product.id);
        }
    }
    if (role == Qt::TextAlignmentRole) {
        switch (index.column()) {
        case PricePerCartonColumn:
        case SupplierFullPalletPriceColumn:
        case MinimumOrderQuantityColumn:
        case BatchMinimumOrderQuantityColumn:
        case PiecesPerCartonColumn:
        case CartonsPerPalletColumn:
        case DepositPerPieceColumn:
        case ThirtySecondPalletPriceColumn:
        case SixteenthPalletPriceColumn:
        case EighthPalletPriceColumn:
        case QuarterPalletPriceColumn:
        case HalfPalletPriceColumn:
        case FullPalletPriceColumn:
        case ImageCountColumn:
        case ServerVersionColumn:
            return static_cast<int>(Qt::AlignRight | Qt::AlignVCenter);
        default:
            return static_cast<int>(Qt::AlignLeft | Qt::AlignVCenter);
        }
    }
    return {};
}

QVariant CatalogTableModel::headerData(int section,
                                       Qt::Orientation orientation,
                                       int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole
        && section >= 0 && section < ColumnCount) {
        return columnTitle(section);
    }
    if (orientation == Qt::Vertical && role == Qt::DisplayRole) {
        return section + 1;
    }
    return {};
}

void CatalogTableModel::setProducts(const QVector<ProductRecord>& products)
{
    beginResetModel();
    m_products = products;
    m_searchValues.clear();
    m_searchValues.reserve(products.size());
    for (const auto& product : products) {
        m_searchValues.append(buildSearchValue(product));
    }
    endResetModel();
}

const ProductRecord* CatalogTableModel::productAt(int row) const
{
    return row >= 0 && row < m_products.size() ? &m_products.at(row) : nullptr;
}

int CatalogTableModel::productCount() const noexcept
{
    return m_products.size();
}

QString CatalogTableModel::columnKey(int column)
{
    static const QStringList keys = {
        QStringLiteral("status"), QStringLiteral("name"),
        QStringLiteral("article_number"), QStringLiteral("ean"),
        QStringLiteral("carton_ean"), QStringLiteral("category"),
        QStringLiteral("brand"), QStringLiteral("producer_group"),
        QStringLiteral("producer_address"), QStringLiteral("supplier"),
        QStringLiteral("supplier_id"), QStringLiteral("country"),
        QStringLiteral("price_per_carton"),
        QStringLiteral("supplier_full_pallet_price"), QStringLiteral("moq"),
        QStringLiteral("product_group"), QStringLiteral("batch_group"),
        QStringLiteral("batch_moq"), QStringLiteral("packaging"),
        QStringLiteral("weight_per_carton"), QStringLiteral("weight_standard"),
        QStringLiteral("pieces_per_carton"), QStringLiteral("cartons_per_pallet"),
        QStringLiteral("deposit_per_piece"),
        QStringLiteral("thirty_second_pallet_price"),
        QStringLiteral("sixteenth_pallet_price"),
        QStringLiteral("eighth_pallet_price"),
        QStringLiteral("quarter_pallet_price"),
        QStringLiteral("half_pallet_price"),
        QStringLiteral("full_pallet_price"),
        QStringLiteral("only_full_pallets"),
        QStringLiteral("showcase_display"), QStringLiteral("image_count"),
        QStringLiteral("created_at"),
        QStringLiteral("updated_at"), QStringLiteral("server_version"),
        QStringLiteral("id"),
        QStringLiteral("description"),
    };
    Q_ASSERT(keys.size() == ColumnCount);
    return column >= 0 && column < keys.size() ? keys.at(column) : QString();
}

QString CatalogTableModel::columnTitle(int column)
{
    static const QStringList titles = {
        QStringLiteral("State"), QStringLiteral("Product"),
        QStringLiteral("Article"), QStringLiteral("EAN"),
        QStringLiteral("Carton EAN"), QStringLiteral("Category"),
        QStringLiteral("Brand"), QStringLiteral("Producer group"),
        QStringLiteral("Producer address"), QStringLiteral("Supplier"),
        QStringLiteral("Supplier ID"), QStringLiteral("Country"),
        QStringLiteral("Price / carton"),
        QStringLiteral("Supplier full pallet"), QStringLiteral("MOQ"),
        QStringLiteral("Product group"), QStringLiteral("Batch group"),
        QStringLiteral("Batch MOQ"), QStringLiteral("Packaging"),
        QStringLiteral("Weight / carton"), QStringLiteral("Weight standard"),
        QStringLiteral("Pieces / carton"), QStringLiteral("Cartons / pallet"),
        QStringLiteral("Deposit / piece"),
        QStringLiteral("Price / 1/32 pallet"),
        QStringLiteral("Price / 1/16 pallet"),
        QStringLiteral("Price / 1/8 pallet"),
        QStringLiteral("Price / 1/4 pallet"),
        QStringLiteral("Price / 1/2 pallet"),
        QStringLiteral("Price / full pallet"),
        QStringLiteral("Full pallets only"),
        QStringLiteral("Display item"), QStringLiteral("Images"),
        QStringLiteral("Created"),
        QStringLiteral("Updated"), QStringLiteral("Server version"),
        QStringLiteral("Server ID"),
        QStringLiteral("Description"),
    };
    Q_ASSERT(titles.size() == ColumnCount);
    return column >= 0 && column < titles.size() ? titles.at(column) : QString();
}

bool CatalogTableModel::isDefaultVisible(int column)
{
    switch (column) {
    case StatusColumn:
    case NameColumn:
    case ArticleNumberColumn:
    case EanColumn:
    case CategoryColumn:
    case BrandColumn:
    case SupplierColumn:
    case CountryColumn:
    case PricePerCartonColumn:
    case MinimumOrderQuantityColumn:
    case ProductGroupColumn:
    case BatchGroupColumn:
    case BatchMinimumOrderQuantityColumn:
    case UpdatedAtColumn:
        return true;
    default:
        return false;
    }
}

std::optional<int> CatalogTableModel::columnForKey(const QString& key)
{
    for (int column = 0; column < ColumnCount; ++column) {
        if (columnKey(column) == key) {
            return column;
        }
    }
    return std::nullopt;
}

QVariant CatalogTableModel::displayValue(const ProductRecord& product,
                                         int column) const
{
    switch (column) {
    case StatusColumn: return product.status == ProductStatus::Disabled
            ? QStringLiteral("Disabled") : QStringLiteral("Active");
    case NameColumn: return product.name;
    case ArticleNumberColumn: return product.articleNumber;
    case EanColumn: return product.ean;
    case CartonEanColumn: return product.cartonEan;
    case CategoryColumn: return product.category;
    case BrandColumn: return product.brandName;
    case ProducerGroupColumn: return product.producerGroup;
    case ProducerAddressColumn: return product.producerAddress;
    case SupplierColumn: return product.supplier;
    case SupplierIdColumn: return product.supplierId;
    case CountryColumn: return product.countryCode;
    case PricePerCartonColumn: return displayNumber(product.pricePerCarton, 4);
    case SupplierFullPalletPriceColumn: return displayNumber(product.supplierFullPalletPrice, 4);
    case MinimumOrderQuantityColumn: return displayInteger(product.minimumOrderQuantity);
    case ProductGroupColumn: return product.productGroup;
    case BatchGroupColumn: return product.batchGroup;
    case BatchMinimumOrderQuantityColumn: return displayInteger(product.batchMinimumOrderQuantity);
    case PackagingColumn: return product.packaging;
    case WeightPerCartonColumn: return product.weightPerCarton;
    case WeightStandardColumn: return product.weightStandard;
    case PiecesPerCartonColumn: return displayInteger(product.piecesPerCarton);
    case CartonsPerPalletColumn: return displayInteger(product.cartonsPerPallet);
    case DepositPerPieceColumn: return displayNumber(product.depositPerPiece, 4);
    case ThirtySecondPalletPriceColumn: return displayNumber(product.thirtySecondPalletPrice, 4);
    case SixteenthPalletPriceColumn: return displayNumber(product.sixteenthPalletPrice, 4);
    case EighthPalletPriceColumn: return displayNumber(product.eighthPalletPrice, 4);
    case QuarterPalletPriceColumn: return displayNumber(product.quarterPalletPrice, 4);
    case HalfPalletPriceColumn: return displayNumber(product.halfPalletPrice, 4);
    case FullPalletPriceColumn: return displayNumber(product.fullPalletPrice, 4);
    case OnlyFullPalletsColumn: return product.onlyFullPallets ? QStringLiteral("Yes") : QStringLiteral("No");
    case ShowcaseDisplayColumn: return product.showcaseDisplay ? QStringLiteral("Yes") : QStringLiteral("No");
    case ImageCountColumn: return product.imageUrls.size();
    case CreatedAtColumn: return displayDate(product.createdAt);
    case UpdatedAtColumn: return displayDate(product.updatedAt);
    case ServerVersionColumn: return displayInteger(product.serverVersion);
    case IdColumn: return product.id;
    case DescriptionColumn: return product.description;
    default: return {};
    }
}

QVariant CatalogTableModel::sortValue(const ProductRecord& product,
                                      int column) const
{
    switch (column) {
    case PricePerCartonColumn: return product.pricePerCarton;
    case SupplierFullPalletPriceColumn: return product.supplierFullPalletPrice;
    case MinimumOrderQuantityColumn: return product.minimumOrderQuantity;
    case BatchMinimumOrderQuantityColumn: return product.batchMinimumOrderQuantity;
    case PiecesPerCartonColumn: return product.piecesPerCarton;
    case CartonsPerPalletColumn: return product.cartonsPerPallet;
    case DepositPerPieceColumn: return product.depositPerPiece;
    case ThirtySecondPalletPriceColumn: return product.thirtySecondPalletPrice;
    case SixteenthPalletPriceColumn: return product.sixteenthPalletPrice;
    case EighthPalletPriceColumn: return product.eighthPalletPrice;
    case QuarterPalletPriceColumn: return product.quarterPalletPrice;
    case HalfPalletPriceColumn: return product.halfPalletPrice;
    case FullPalletPriceColumn: return product.fullPalletPrice;
    case ServerVersionColumn: return product.serverVersion;
    case ImageCountColumn: return product.imageUrls.size();
    case CreatedAtColumn: return product.createdAt;
    case UpdatedAtColumn: return product.updatedAt;
    default: return displayValue(product, column).toString().toLower();
    }
}

QString CatalogTableModel::buildSearchValue(const ProductRecord& product) const
{
    QStringList values = {
        product.id, product.articleNumber, product.ean, product.cartonEan,
        product.name, product.description, product.category,
        product.productGroup, product.batchGroup, product.brandName,
        product.producerGroup, product.producerAddress, product.supplier,
        product.supplierId, product.countryCode, product.packaging,
    };
    values.append(QString::fromUtf8(
        QJsonDocument(product.rawData).toJson(QJsonDocument::Compact)));
    return values.join(QChar(' '));
}
