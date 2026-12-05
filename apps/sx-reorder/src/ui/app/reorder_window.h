#pragma once

#include "application/page_id.h"

#include <QEvent>
#include <QMainWindow>
#include <Qt>
#include <QVector>

#include <memory>

class ActivityPanel;
class ApiSession;
class ApplicationController;
class ApplicationState;
class AuthenticationView;
class ContextView;
class EnvironmentStore;
class NetworkAuthenticationGateway;
class NetworkProductCatalogGateway;
class NavigationView;
class PageHost;
class PaneWorkspace;
class QStackedWidget;

class ReorderWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit ReorderWindow(QWidget* parent = nullptr);
    ~ReorderWindow() override;

private:
    void refreshAuthenticationView();
    void recordPage(PageId page);
    void navigateHistory(int direction);
    bool handleMouseNavigation(Qt::MouseButton button);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    ApplicationState* m_state = nullptr;
    std::unique_ptr<ApiSession> m_apiSession;
    std::unique_ptr<EnvironmentStore> m_environmentStore;
    NetworkAuthenticationGateway* m_authenticationGateway = nullptr;
    NetworkProductCatalogGateway* m_catalogGateway = nullptr;
    ApplicationController* m_controller = nullptr;
    QStackedWidget* m_rootStack = nullptr;
    AuthenticationView* m_authenticationView = nullptr;
    PaneWorkspace* m_workspace = nullptr;
    NavigationView* m_navigation = nullptr;
    PageHost* m_pageHost = nullptr;
    ContextView* m_contextView = nullptr;
    ActivityPanel* m_activityPanel = nullptr;
    QVector<PageId> m_pageHistory;
    int m_pageHistoryIndex = -1;
    bool m_navigatingHistory = false;
};
