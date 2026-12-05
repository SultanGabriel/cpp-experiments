#include "catalog_filter_proxy_model.h"

#include "ui/models/catalog_table_model.h"

CatalogFilterProxyModel::CatalogFilterProxyModel(QObject* parent)
    : QSortFilterProxyModel(parent)
{
    setDynamicSortFilter(true);
    setSortCaseSensitivity(Qt::CaseInsensitive);
    setSortRole(CatalogTableModel::SortRole);
}

void CatalogFilterProxyModel::setSearchText(const QString& value)
{
    const QString normalized = value.trimmed();
    if (m_searchText == normalized) {
        return;
    }
    beginFilterChange();
    m_searchText = normalized;
    endFilterChange(Direction::Rows);
}

void CatalogFilterProxyModel::setStatus(const QString& value)
{
    if (m_status == value) {
        return;
    }
    beginFilterChange();
    m_status = value;
    endFilterChange(Direction::Rows);
}

void CatalogFilterProxyModel::setCategory(const QString& value)
{
    if (m_category == value) {
        return;
    }
    beginFilterChange();
    m_category = value;
    endFilterChange(Direction::Rows);
}

void CatalogFilterProxyModel::setSupplier(const QString& value)
{
    if (m_supplier == value) {
        return;
    }
    beginFilterChange();
    m_supplier = value;
    endFilterChange(Direction::Rows);
}

void CatalogFilterProxyModel::setBrand(const QString& value)
{
    if (m_brand == value) {
        return;
    }
    beginFilterChange();
    m_brand = value;
    endFilterChange(Direction::Rows);
}

void CatalogFilterProxyModel::setProductGroup(const QString& value)
{
    if (m_productGroup == value) {
        return;
    }
    beginFilterChange();
    m_productGroup = value;
    endFilterChange(Direction::Rows);
}

void CatalogFilterProxyModel::setBatchGroup(const QString& value)
{
    if (m_batchGroup == value) {
        return;
    }
    beginFilterChange();
    m_batchGroup = value;
    endFilterChange(Direction::Rows);
}

void CatalogFilterProxyModel::setCountry(const QString& value)
{
    if (m_country == value) {
        return;
    }
    beginFilterChange();
    m_country = value;
    endFilterChange(Direction::Rows);
}

bool CatalogFilterProxyModel::filterAcceptsRow(
    int sourceRow, const QModelIndex& sourceParent) const
{
    const auto* model = qobject_cast<const CatalogTableModel*>(sourceModel());
    if (!model) {
        return true;
    }
    const ProductRecord* product = model->productAt(sourceRow);
    if (!product) {
        return false;
    }

    if (!m_searchText.isEmpty()) {
        const QModelIndex searchIndex = model->index(
            sourceRow, CatalogTableModel::NameColumn, sourceParent);
        if (!model->data(searchIndex, CatalogTableModel::SearchRole)
                 .toString().contains(m_searchText, Qt::CaseInsensitive)) {
            return false;
        }
    }
    if (!m_status.isEmpty()) {
        const bool disabled = product->status == ProductStatus::Disabled;
        if ((m_status == QStringLiteral("Active") && disabled)
            || (m_status == QStringLiteral("Disabled") && !disabled)) {
            return false;
        }
    }
    if (!m_category.isEmpty()
        && product->category.compare(m_category, Qt::CaseInsensitive) != 0) {
        return false;
    }
    if (!m_supplier.isEmpty()
        && product->supplier.compare(m_supplier, Qt::CaseInsensitive) != 0) {
        return false;
    }
    if (!m_brand.isEmpty()
        && product->brandName.compare(m_brand, Qt::CaseInsensitive) != 0) {
        return false;
    }
    if (!m_productGroup.isEmpty()
        && product->productGroup.compare(m_productGroup, Qt::CaseInsensitive) != 0) {
        return false;
    }
    if (!m_batchGroup.isEmpty()
        && product->batchGroup.compare(m_batchGroup, Qt::CaseInsensitive) != 0) {
        return false;
    }
    if (!m_country.isEmpty()
        && product->countryCode.compare(m_country, Qt::CaseInsensitive) != 0) {
        return false;
    }
    return true;
}
