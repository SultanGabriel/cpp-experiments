#include "page_host.h"

#include "application/application_state.h"
#include "ui/views/activity_view.h"
#include "ui/views/catalog_view.h"
#include "ui/views/changes_view.h"
#include "ui/views/dashboard_view.h"
#include "ui/views/draft_items_view.h"
#include "ui/views/imports_view.h"
#include "ui/views/product_details_view.h"
#include "ui/views/settings_view.h"
#include "ui/views/suppliers_view.h"

PageHost::PageHost(ApplicationState* state,
                   EnvironmentStore* environmentStore,
                   ProductCatalogGateway* catalogGateway,
                   QWidget* parent)
    : QStackedWidget(parent)
{
    setObjectName(QStringLiteral("reorderPageHost"));

    registerPage(PageId::Dashboard, new DashboardView(state, this));
    registerPage(PageId::ServerCatalog,
                 new CatalogView(state, environmentStore, catalogGateway, this));
    registerPage(PageId::ProductDetails,
                 new ProductDetailsView(state, catalogGateway, this));
    registerPage(PageId::Imports, new ImportsView(this));
    registerPage(PageId::DraftItems, new DraftItemsView(this));
    registerPage(PageId::Changes, new ChangesView(this));
    registerPage(PageId::Suppliers, new SuppliersView(this));
    registerPage(PageId::Activity, new ActivityView(this));

    auto* settings = new SettingsView(state, environmentStore, this);
    registerPage(PageId::Settings, settings);
    connect(settings, &SettingsView::signOutRequested,
            this, &PageHost::signOutRequested);

    if (state) {
        connect(state, &ApplicationState::currentPageChanged,
                this, &PageHost::showPage);
        showPage(state->currentPage());
    }
}

void PageHost::registerPage(PageId page, QWidget* view)
{
    if (!view) {
        return;
    }
    m_pageIndexes.insert(static_cast<int>(page), addWidget(view));
}

void PageHost::showPage(PageId page)
{
    const auto pageIndex = m_pageIndexes.constFind(static_cast<int>(page));
    if (pageIndex != m_pageIndexes.cend()) {
        setCurrentIndex(*pageIndex);
    }
}
