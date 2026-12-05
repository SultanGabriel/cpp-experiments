#pragma once

#include "domain/catalog/product_record.h"
#include "ui/components/page_view.h"

#include <QHash>
#include <QVector>

class QAction;
class ApplicationState;
class CatalogFilterProxyModel;
class CatalogTableModel;
class EnvironmentStore;
class ProductCatalogGateway;
class QComboBox;
class QLabel;
class QLineEdit;
class QMenu;
class QModelIndex;
class QPushButton;
class QTableView;
class QToolButton;

class CatalogView final : public PageView {
public:
    explicit CatalogView(ApplicationState* state,
                         EnvironmentStore* environmentStore,
                         ProductCatalogGateway* catalogGateway,
                         QWidget* parent = nullptr);

private:
    void showProducts(const QVector<ProductRecord>& products);
    void showLoadFailure(const QString& message);
    void setLoading(bool loading);
    void rebuildFilterOptions(const QVector<ProductRecord>& products);
    void applyFilters();
    void clearFilters();
    void updateResultStatus();
    void openProduct(const QModelIndex& proxyIndex);
    void openSelectedProduct();

    void buildColumnsMenu();
    void restoreColumnVisibility();
    void resetColumnVisibility();
    void persistColumnVisibility();
    void updateColumnsButton();

    ApplicationState* m_state = nullptr;
    EnvironmentStore* m_environmentStore = nullptr;
    ProductCatalogGateway* m_catalogGateway = nullptr;
    CatalogTableModel* m_model = nullptr;
    CatalogFilterProxyModel* m_proxy = nullptr;
    QLineEdit* m_search = nullptr;
    QComboBox* m_statusFilter = nullptr;
    QComboBox* m_categoryFilter = nullptr;
    QComboBox* m_supplierFilter = nullptr;
    QComboBox* m_brandFilter = nullptr;
    QComboBox* m_productGroupFilter = nullptr;
    QComboBox* m_batchGroupFilter = nullptr;
    QComboBox* m_countryFilter = nullptr;
    QTableView* m_table = nullptr;
    QPushButton* m_refresh = nullptr;
    QPushButton* m_viewDetails = nullptr;
    QLabel* m_status = nullptr;
    QToolButton* m_columnsButton = nullptr;
    QMenu* m_columnsMenu = nullptr;
    QHash<int, QAction*> m_columnActions;
    bool m_restoringColumns = false;
};
