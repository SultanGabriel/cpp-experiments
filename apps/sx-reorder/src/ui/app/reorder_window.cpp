#include "reorder_window.h"

#include "application/application_controller.h"
#include "application/application_state.h"
#include "infrastructure/auth/network_authentication_gateway.h"
#include "infrastructure/network/api_session.h"
#include "infrastructure/network/network_product_catalog_gateway.h"
#include "infrastructure/storage/environment_store.h"
#include "ui/components/activity_panel.h"
#include "ui/components/context_view.h"
#include "ui/components/navigation_view.h"
#include "ui/components/page_host.h"
#include "ui/views/authentication_view.h"

#include <ui/components/pane_workspace.h>

#include <QDebug>
#include <QApplication>
#include <QEvent>
#include <QMouseEvent>
#include <QStackedWidget>

namespace {

QString pageName(PageId page)
{
    switch (page) {
    case PageId::Dashboard: return QStringLiteral("Dashboard opened");
    case PageId::ServerCatalog: return QStringLiteral("Server catalog opened");
    case PageId::ProductDetails: return QStringLiteral("Product details opened");
    case PageId::Imports: return QStringLiteral("Imports opened");
    case PageId::DraftItems: return QStringLiteral("Draft items opened");
    case PageId::Changes: return QStringLiteral("Planned changes opened");
    case PageId::Suppliers: return QStringLiteral("Suppliers opened");
    case PageId::Activity: return QStringLiteral("Activity opened");
    case PageId::Settings: return QStringLiteral("Settings opened");
    }
    return QStringLiteral("Page opened");
}

} // namespace

ReorderWindow::ReorderWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setObjectName(QStringLiteral("reorderWindow"));
    setWindowTitle(QStringLiteral("SX Reorder"));

    m_state = new ApplicationState(this);
    m_pageHistory.append(m_state->currentPage());
    m_pageHistoryIndex = 0;
    qApp->installEventFilter(this);
    m_apiSession = std::make_unique<ApiSession>();
    m_environmentStore = std::make_unique<EnvironmentStore>();
    if (!m_environmentStore->open()) {
        qWarning() << "Could not open SX Reorder environment database:"
                   << m_environmentStore->lastError();
    }
    m_authenticationGateway = new NetworkAuthenticationGateway(
        m_apiSession.get(), this);
    m_catalogGateway = new NetworkProductCatalogGateway(
        m_apiSession.get(), this);
    m_controller = new ApplicationController(
        m_state, m_authenticationGateway, m_environmentStore.get(), this);

    m_rootStack = new QStackedWidget(this);
    m_rootStack->setObjectName(QStringLiteral("reorderRootStack"));
    m_authenticationView = new AuthenticationView(
        m_state, m_environmentStore.get(), m_rootStack);

    m_workspace = new PaneWorkspace(m_rootStack);
    m_workspace->setWorkspaceTitle(
        QStringLiteral("SX Reorder"),
        QStringLiteral("Controlled imports, product review, and server reconciliation"));

    m_pageHost = new PageHost(
        m_state, m_environmentStore.get(), m_catalogGateway, m_workspace);
    m_navigation = new NavigationView(m_state, m_workspace);
    m_contextView = new ContextView(m_state, m_workspace);
    m_activityPanel = new ActivityPanel(m_workspace);

    m_workspace->addPane(
        QStringLiteral("pages"), QStringLiteral("Pages"), m_pageHost,
        Qt::NoDockWidgetArea, true, false, 0);
    m_workspace->addPane(
        QStringLiteral("navigation"), QStringLiteral("Workspace"), m_navigation,
        Qt::LeftDockWidgetArea, false, true, 190, 230);
    m_workspace->addPane(
        QStringLiteral("context"), QStringLiteral("Inspector"), m_contextView,
        Qt::RightDockWidgetArea, false, true, 220, 290);
    m_workspace->addPane(
        QStringLiteral("session_activity"), QStringLiteral("Session activity"), m_activityPanel,
        Qt::BottomDockWidgetArea, false, true, 100, 150);
    m_workspace->captureDefaultLayout();

    m_rootStack->addWidget(m_authenticationView);
    m_rootStack->addWidget(m_workspace);
    setCentralWidget(m_rootStack);

    connect(m_authenticationView, &AuthenticationView::signInRequested,
            m_controller, &ApplicationController::authenticate);
    connect(m_pageHost, &PageHost::signOutRequested,
            m_controller, &ApplicationController::signOut);
    connect(m_state, &ApplicationState::authenticationChanged,
            this, &ReorderWindow::refreshAuthenticationView);
    connect(m_state, &ApplicationState::currentPageChanged,
            m_activityPanel,
            [this](PageId page) { m_activityPanel->appendEvent(pageName(page)); });
    connect(m_state, &ApplicationState::currentPageChanged,
            this, [this](PageId page) { recordPage(page); });
    connect(m_catalogGateway, &NetworkProductCatalogGateway::productsLoaded,
            m_activityPanel,
            [this](const QVector<ProductRecord>& products) {
        m_activityPanel->appendEvent(
            QStringLiteral("Loaded %1 server products").arg(products.size()));
    });
    connect(m_catalogGateway, &NetworkProductCatalogGateway::loadingFailed,
            m_activityPanel,
            [this](const QString& message) {
        m_activityPanel->appendEvent(
            QStringLiteral("Catalog load failed: %1").arg(message));
    });

    refreshAuthenticationView();
}

ReorderWindow::~ReorderWindow() = default;

bool ReorderWindow::eventFilter(QObject* watched, QEvent* event)
{
    Q_UNUSED(watched);
    if (event && event->type() == QEvent::MouseButtonPress
        && m_state && m_state->isAuthenticated()
        && m_rootStack && m_rootStack->currentWidget() == m_workspace) {
        auto* mouseEvent = static_cast<QMouseEvent*>(event);
        if (handleMouseNavigation(mouseEvent->button())) {
            event->accept();
            return true;
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

bool ReorderWindow::handleMouseNavigation(Qt::MouseButton button)
{
    if (button == Qt::BackButton) {
        navigateHistory(-1);
        return true;
    }
    if (button == Qt::ForwardButton) {
        navigateHistory(1);
        return true;
    }
    return false;
}

void ReorderWindow::recordPage(PageId page)
{
    if (m_navigatingHistory || m_pageHistoryIndex < 0) {
        return;
    }
    if (m_pageHistory.at(m_pageHistoryIndex) == page) {
        return;
    }
    if (m_pageHistoryIndex + 1 < m_pageHistory.size()) {
        m_pageHistory.resize(m_pageHistoryIndex + 1);
    }
    m_pageHistory.append(page);
    m_pageHistoryIndex = m_pageHistory.size() - 1;
}

void ReorderWindow::navigateHistory(int direction)
{
    const int nextIndex = m_pageHistoryIndex + direction;
    if (nextIndex < 0 || nextIndex >= m_pageHistory.size()) {
        return;
    }
    m_pageHistoryIndex = nextIndex;
    m_navigatingHistory = true;
    m_state->setCurrentPage(m_pageHistory.at(m_pageHistoryIndex));
    m_navigatingHistory = false;
}

void ReorderWindow::refreshAuthenticationView()
{
    const bool authenticated = m_state->isAuthenticated();
    m_rootStack->setCurrentWidget(authenticated
                                      ? static_cast<QWidget*>(m_workspace)
                                      : static_cast<QWidget*>(m_authenticationView));
    if (authenticated) {
        m_activityPanel->appendEvent(
            QStringLiteral("Signed in to %1 as %2")
                .arg(m_state->session().environment, m_state->session().email));
        m_catalogGateway->refreshProducts();
    } else {
        m_pageHistory = {PageId::Dashboard};
        m_pageHistoryIndex = 0;
        m_authenticationView->reloadEnvironments();
    }
}
