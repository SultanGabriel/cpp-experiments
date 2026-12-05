#include "catalog_view.h"

#include "application/application_state.h"
#include "infrastructure/network/product_catalog_gateway.h"
#include "infrastructure/storage/environment_store.h"
#include "ui/models/catalog_filter_proxy_model.h"
#include "ui/models/catalog_table_model.h"

#include <QAbstractItemView>
#include <QAction>
#include <QComboBox>
#include <QGridLayout>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPushButton>
#include <QSet>
#include <QSignalBlocker>
#include <QTableView>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

namespace {

void populateFilter(QComboBox* combo,
                    const QString& allLabel,
                    const QSet<QString>& values)
{
    const QString previous = combo->currentData().toString();
    const QSignalBlocker blocker(combo);
    combo->clear();
    combo->addItem(allLabel, QString());
    QStringList sortedValues(values.cbegin(), values.cend());
    std::sort(sortedValues.begin(), sortedValues.end(),
              [](const QString& left, const QString& right) {
        return left.compare(right, Qt::CaseInsensitive) < 0;
    });
    for (const auto& value : sortedValues) {
        if (!value.trimmed().isEmpty()) {
            combo->addItem(value, value);
        }
    }
    const int previousIndex = combo->findData(previous);
    combo->setCurrentIndex(previousIndex >= 0 ? previousIndex : 0);
}

} // namespace

CatalogView::CatalogView(ApplicationState* state,
                         EnvironmentStore* environmentStore,
                         ProductCatalogGateway* catalogGateway,
                         QWidget* parent)
    : PageView(QStringLiteral("Server"),
               QStringLiteral("Server catalog"),
               QStringLiteral("Search, filter, sort, and inspect the complete product catalog for the selected environment."),
               parent)
    , m_state(state)
    , m_environmentStore(environmentStore)
    , m_catalogGateway(catalogGateway)
    , m_model(new CatalogTableModel(this))
    , m_proxy(new CatalogFilterProxyModel(this))
{
    m_viewDetails = new QPushButton(QStringLiteral("View details"), this);
    m_viewDetails->setObjectName(QStringLiteral("secondaryButton"));
    m_viewDetails->setEnabled(false);
    m_columnsButton = new QToolButton(this);
    m_columnsButton->setObjectName(QStringLiteral("secondaryButton"));
    m_columnsButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    m_columnsButton->setPopupMode(QToolButton::InstantPopup);
    m_refresh = new QPushButton(QStringLiteral("Refresh"), this);
    m_refresh->setObjectName(QStringLiteral("secondaryButton"));
    m_refresh->setEnabled(m_catalogGateway != nullptr);
    actionsLayout()->addWidget(m_viewDetails);
    actionsLayout()->addWidget(m_columnsButton);
    actionsLayout()->addWidget(m_refresh);

    auto* filters = new QGridLayout();
    filters->setContentsMargins(0, 0, 0, 0);
    filters->setHorizontalSpacing(8);
    filters->setVerticalSpacing(8);
    m_search = new QLineEdit(this);
    m_search->setPlaceholderText(
        QStringLiteral("Search every product field, including server-only fields…"));
    m_search->setClearButtonEnabled(true);
    m_statusFilter = new QComboBox(this);
    m_statusFilter->addItem(QStringLiteral("All states"), QString());
    m_statusFilter->addItem(QStringLiteral("Active"), QStringLiteral("Active"));
    m_statusFilter->addItem(QStringLiteral("Disabled"), QStringLiteral("Disabled"));
    m_categoryFilter = new QComboBox(this);
    m_supplierFilter = new QComboBox(this);
    m_brandFilter = new QComboBox(this);
    m_productGroupFilter = new QComboBox(this);
    m_batchGroupFilter = new QComboBox(this);
    m_countryFilter = new QComboBox(this);
    auto* clear = new QPushButton(QStringLiteral("Clear filters"), this);
    clear->setObjectName(QStringLiteral("secondaryButton"));
    filters->addWidget(m_search, 0, 0, 1, 6);
    filters->addWidget(m_statusFilter, 0, 6);
    filters->addWidget(m_categoryFilter, 1, 0);
    filters->addWidget(m_supplierFilter, 1, 1);
    filters->addWidget(m_brandFilter, 1, 2);
    filters->addWidget(m_productGroupFilter, 1, 3);
    filters->addWidget(m_batchGroupFilter, 1, 4);
    filters->addWidget(m_countryFilter, 1, 5);
    filters->addWidget(clear, 1, 6);
    filters->setColumnStretch(0, 1);
    filters->setColumnStretch(1, 1);
    filters->setColumnStretch(2, 1);
    filters->setColumnStretch(3, 1);
    filters->setColumnStretch(4, 1);
    filters->setColumnStretch(5, 1);

    m_status = new QLabel(QStringLiteral("Sign in to load the server catalog."), this);
    m_status->setObjectName(QStringLiteral("reorderInlineStatus"));
    m_table = new QTableView(this);
    m_table->setObjectName(QStringLiteral("reorderCatalogTable"));
    m_proxy->setSourceModel(m_model);
    m_table->setModel(m_proxy);
    m_table->setSortingEnabled(true);
    m_table->sortByColumn(CatalogTableModel::NameColumn, Qt::AscendingOrder);
    m_table->setAlternatingRowColors(true);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_table->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setSectionsMovable(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    m_table->horizontalHeader()->setDefaultSectionSize(130);
    m_table->setColumnWidth(CatalogTableModel::NameColumn, 280);
    m_table->setColumnWidth(CatalogTableModel::DescriptionColumn, 360);

    contentLayout()->addLayout(filters);
    contentLayout()->addWidget(m_status);
    contentLayout()->addWidget(m_table, 1);

    buildColumnsMenu();
    restoreColumnVisibility();
    rebuildFilterOptions({});

    connect(m_search, &QLineEdit::textChanged,
            this, [this]() { applyFilters(); });
    connect(m_statusFilter, &QComboBox::currentIndexChanged,
            this, [this]() { applyFilters(); });
    connect(m_categoryFilter, &QComboBox::currentIndexChanged,
            this, [this]() { applyFilters(); });
    connect(m_supplierFilter, &QComboBox::currentIndexChanged,
            this, [this]() { applyFilters(); });
    connect(m_brandFilter, &QComboBox::currentIndexChanged,
            this, [this]() { applyFilters(); });
    connect(m_productGroupFilter, &QComboBox::currentIndexChanged,
            this, [this]() { applyFilters(); });
    connect(m_batchGroupFilter, &QComboBox::currentIndexChanged,
            this, [this]() { applyFilters(); });
    connect(m_countryFilter, &QComboBox::currentIndexChanged,
            this, [this]() { applyFilters(); });
    connect(clear, &QPushButton::clicked,
            this, &CatalogView::clearFilters);
    connect(m_table, &QTableView::doubleClicked,
            this, &CatalogView::openProduct);
    connect(m_viewDetails, &QPushButton::clicked,
            this, &CatalogView::openSelectedProduct);
    connect(m_table->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, [this]() {
        m_viewDetails->setEnabled(m_table->selectionModel()->hasSelection());
    });

    if (m_catalogGateway) {
        connect(m_refresh, &QPushButton::clicked,
                m_catalogGateway, &ProductCatalogGateway::refreshProducts);
        connect(m_catalogGateway, &ProductCatalogGateway::loadingChanged,
                this, &CatalogView::setLoading);
        connect(m_catalogGateway, &ProductCatalogGateway::productsLoaded,
                this, &CatalogView::showProducts);
        connect(m_catalogGateway, &ProductCatalogGateway::loadingFailed,
                this, &CatalogView::showLoadFailure);
    }
}

void CatalogView::showProducts(const QVector<ProductRecord>& products)
{
    m_model->setProducts(products);
    rebuildFilterOptions(products);
    applyFilters();
}

void CatalogView::showLoadFailure(const QString& message)
{
    m_status->setText(QStringLiteral("Catalog load failed: %1").arg(message));
}

void CatalogView::setLoading(bool loading)
{
    m_refresh->setEnabled(!loading);
    m_refresh->setText(loading ? QStringLiteral("Loading…")
                               : QStringLiteral("Refresh"));
    if (loading) {
        m_status->setText(QStringLiteral("Loading the selected environment…"));
    }
}

void CatalogView::rebuildFilterOptions(const QVector<ProductRecord>& products)
{
    QSet<QString> categories;
    QSet<QString> suppliers;
    QSet<QString> brands;
    QSet<QString> productGroups;
    QSet<QString> batchGroups;
    QSet<QString> countries;
    for (const auto& product : products) {
        if (!product.category.trimmed().isEmpty()) {
            categories.insert(product.category.trimmed());
        }
        if (!product.supplier.trimmed().isEmpty()) {
            suppliers.insert(product.supplier.trimmed());
        }
        if (!product.brandName.trimmed().isEmpty()) {
            brands.insert(product.brandName.trimmed());
        }
        if (!product.productGroup.trimmed().isEmpty()) {
            productGroups.insert(product.productGroup.trimmed());
        }
        if (!product.batchGroup.trimmed().isEmpty()) {
            batchGroups.insert(product.batchGroup.trimmed());
        }
        if (!product.countryCode.trimmed().isEmpty()) {
            countries.insert(product.countryCode.trimmed());
        }
    }
    populateFilter(m_categoryFilter, QStringLiteral("All categories"), categories);
    populateFilter(m_supplierFilter, QStringLiteral("All suppliers"), suppliers);
    populateFilter(m_brandFilter, QStringLiteral("All brands"), brands);
    populateFilter(m_productGroupFilter, QStringLiteral("All product groups"), productGroups);
    populateFilter(m_batchGroupFilter, QStringLiteral("All batch groups"), batchGroups);
    populateFilter(m_countryFilter, QStringLiteral("All countries"), countries);
}

void CatalogView::applyFilters()
{
    m_proxy->setSearchText(m_search->text());
    m_proxy->setStatus(m_statusFilter->currentData().toString());
    m_proxy->setCategory(m_categoryFilter->currentData().toString());
    m_proxy->setSupplier(m_supplierFilter->currentData().toString());
    m_proxy->setBrand(m_brandFilter->currentData().toString());
    m_proxy->setProductGroup(m_productGroupFilter->currentData().toString());
    m_proxy->setBatchGroup(m_batchGroupFilter->currentData().toString());
    m_proxy->setCountry(m_countryFilter->currentData().toString());
    updateResultStatus();
}

void CatalogView::clearFilters()
{
    m_search->clear();
    m_statusFilter->setCurrentIndex(0);
    m_categoryFilter->setCurrentIndex(0);
    m_supplierFilter->setCurrentIndex(0);
    m_brandFilter->setCurrentIndex(0);
    m_productGroupFilter->setCurrentIndex(0);
    m_batchGroupFilter->setCurrentIndex(0);
    m_countryFilter->setCurrentIndex(0);
    applyFilters();
}

void CatalogView::updateResultStatus()
{
    const int total = m_model->productCount();
    const int visible = m_proxy->rowCount();
    m_status->setText(visible == total
        ? QStringLiteral("%1 server products · double-click a row for complete details")
              .arg(total)
        : QStringLiteral("Showing %1 of %2 server products")
              .arg(visible).arg(total));
}

void CatalogView::openProduct(const QModelIndex& proxyIndex)
{
    if (!m_state || !proxyIndex.isValid()) {
        return;
    }
    const QModelIndex sourceIndex = m_proxy->mapToSource(proxyIndex);
    const ProductRecord* product = m_model->productAt(sourceIndex.row());
    if (!product) {
        return;
    }
    m_state->selectProduct(*product);
    m_state->setCurrentPage(PageId::ProductDetails);
}

void CatalogView::openSelectedProduct()
{
    openProduct(m_table->currentIndex());
}

void CatalogView::buildColumnsMenu()
{
    m_columnsMenu = new QMenu(m_columnsButton);
    for (int column = 0; column < CatalogTableModel::ColumnCount; ++column) {
        auto* action = m_columnsMenu->addAction(
            CatalogTableModel::columnTitle(column));
        action->setCheckable(true);
        m_columnActions.insert(column, action);
        connect(action, &QAction::toggled, this,
                [this, column, action](bool visible) {
            if (!visible) {
                int visibleCount = 0;
                for (auto* candidate : m_columnActions) {
                    visibleCount += candidate->isChecked() ? 1 : 0;
                }
                if (visibleCount == 0) {
                    const QSignalBlocker blocker(action);
                    action->setChecked(true);
                    return;
                }
            }
            m_table->setColumnHidden(column, !visible);
            updateColumnsButton();
            if (!m_restoringColumns) {
                persistColumnVisibility();
            }
        });
    }
    m_columnsMenu->addSeparator();
    auto* showAll = m_columnsMenu->addAction(QStringLiteral("Show all columns"));
    connect(showAll, &QAction::triggered, this, [this]() {
        m_restoringColumns = true;
        for (int column = 0; column < CatalogTableModel::ColumnCount; ++column) {
            m_columnActions.value(column)->setChecked(true);
            m_table->setColumnHidden(column, false);
        }
        m_restoringColumns = false;
        updateColumnsButton();
        persistColumnVisibility();
    });
    auto* reset = m_columnsMenu->addAction(QStringLiteral("Reset visible columns"));
    connect(reset, &QAction::triggered,
            this, &CatalogView::resetColumnVisibility);
    m_columnsButton->setMenu(m_columnsMenu);
}

void CatalogView::restoreColumnVisibility()
{
    const QString stored = m_environmentStore
        ? m_environmentStore->preference(QStringLiteral("catalog.visible_columns"))
        : QString();
    const QStringList storedKeys = stored.split(',', Qt::SkipEmptyParts);
    const QSet<QString> visibleKeys(storedKeys.cbegin(), storedKeys.cend());
    bool hasStoredPreference = false;
    for (const auto& key : storedKeys) {
        if (CatalogTableModel::columnForKey(key).has_value()) {
            hasStoredPreference = true;
            break;
        }
    }

    m_restoringColumns = true;
    for (int column = 0; column < CatalogTableModel::ColumnCount; ++column) {
        const bool visible = hasStoredPreference
            ? visibleKeys.contains(CatalogTableModel::columnKey(column))
            : CatalogTableModel::isDefaultVisible(column);
        m_columnActions.value(column)->setChecked(visible);
        m_table->setColumnHidden(column, !visible);
    }
    m_restoringColumns = false;
    updateColumnsButton();
}

void CatalogView::resetColumnVisibility()
{
    m_restoringColumns = true;
    for (int column = 0; column < CatalogTableModel::ColumnCount; ++column) {
        const bool visible = CatalogTableModel::isDefaultVisible(column);
        m_columnActions.value(column)->setChecked(visible);
        m_table->setColumnHidden(column, !visible);
    }
    m_restoringColumns = false;
    updateColumnsButton();
    persistColumnVisibility();
}

void CatalogView::persistColumnVisibility()
{
    if (!m_environmentStore || !m_environmentStore->isOpen()) {
        return;
    }
    QStringList keys;
    for (int column = 0; column < CatalogTableModel::ColumnCount; ++column) {
        if (m_columnActions.value(column)->isChecked()) {
            keys.append(CatalogTableModel::columnKey(column));
        }
    }
    m_environmentStore->setPreference(
        QStringLiteral("catalog.visible_columns"), keys.join(','));
}

void CatalogView::updateColumnsButton()
{
    int visible = 0;
    for (auto* action : m_columnActions) {
        visible += action->isChecked() ? 1 : 0;
    }
    m_columnsButton->setText(
        QStringLiteral("Columns (%1/%2)")
            .arg(visible).arg(CatalogTableModel::ColumnCount));
}
