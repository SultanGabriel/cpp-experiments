#pragma once

#include <QSortFilterProxyModel>
#include <QString>

class CatalogFilterProxyModel final : public QSortFilterProxyModel {
public:
    explicit CatalogFilterProxyModel(QObject* parent = nullptr);

    void setSearchText(const QString& value);
    void setStatus(const QString& value);
    void setCategory(const QString& value);
    void setSupplier(const QString& value);
    void setBrand(const QString& value);
    void setProductGroup(const QString& value);
    void setBatchGroup(const QString& value);
    void setCountry(const QString& value);

protected:
    bool filterAcceptsRow(int sourceRow,
                          const QModelIndex& sourceParent) const override;

private:
    QString m_searchText;
    QString m_status;
    QString m_category;
    QString m_supplier;
    QString m_brand;
    QString m_productGroup;
    QString m_batchGroup;
    QString m_country;
};
