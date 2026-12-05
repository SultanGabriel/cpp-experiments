#pragma once

#include "domain/catalog/product_record.h"

#include <QAbstractTableModel>
#include <QVector>

#include <optional>

class CatalogTableModel final : public QAbstractTableModel {
    Q_OBJECT

public:
    enum Column {
        StatusColumn,
        NameColumn,
        ArticleNumberColumn,
        EanColumn,
        CartonEanColumn,
        CategoryColumn,
        BrandColumn,
        ProducerGroupColumn,
        ProducerAddressColumn,
        SupplierColumn,
        SupplierIdColumn,
        CountryColumn,
        PricePerCartonColumn,
        SupplierFullPalletPriceColumn,
        MinimumOrderQuantityColumn,
        ProductGroupColumn,
        BatchGroupColumn,
        BatchMinimumOrderQuantityColumn,
        PackagingColumn,
        WeightPerCartonColumn,
        WeightStandardColumn,
        PiecesPerCartonColumn,
        CartonsPerPalletColumn,
        DepositPerPieceColumn,
        ThirtySecondPalletPriceColumn,
        SixteenthPalletPriceColumn,
        EighthPalletPriceColumn,
        QuarterPalletPriceColumn,
        HalfPalletPriceColumn,
        FullPalletPriceColumn,
        OnlyFullPalletsColumn,
        ShowcaseDisplayColumn,
        ImageCountColumn,
        CreatedAtColumn,
        UpdatedAtColumn,
        ServerVersionColumn,
        IdColumn,
        DescriptionColumn,
        ColumnCount,
    };

    enum Role {
        SortRole = Qt::UserRole + 1,
        SearchRole,
    };

    explicit CatalogTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index,
                  int role = Qt::DisplayRole) const override;
    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    void setProducts(const QVector<ProductRecord>& products);
    const ProductRecord* productAt(int row) const;
    int productCount() const noexcept;

    static QString columnKey(int column);
    static QString columnTitle(int column);
    static bool isDefaultVisible(int column);
    static std::optional<int> columnForKey(const QString& key);

private:
    QVariant displayValue(const ProductRecord& product, int column) const;
    QVariant sortValue(const ProductRecord& product, int column) const;
    QString buildSearchValue(const ProductRecord& product) const;

    QVector<ProductRecord> m_products;
    QVector<QString> m_searchValues;
};
