#include "pane_workspace.h"

#include <QDockWidget>
#include <QFrame>
#include <QLabel>
#include <QList>
#include <QMenu>
#include <QPushButton>
#include <QSizePolicy>
#include <QShowEvent>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>

PaneWorkspace::PaneWorkspace(QWidget* parent)
    : QMainWindow(parent)
{
    setObjectName("paneWorkspace");
    // This workspace is embedded inside a World Builder tab. Keep it a
    // normal child widget while still using QMainWindow's dock engine.
    setWindowFlags(Qt::Widget);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMinimumSize(0, 0);
    setDockNestingEnabled(true);
    setDockOptions(QMainWindow::AnimatedDocks |
                   QMainWindow::AllowNestedDocks |
                   QMainWindow::AllowTabbedDocks |
                   QMainWindow::GroupedDragging);

    auto* toolbar = addToolBar("Workspace");
    toolbar->setObjectName("paneWorkspaceToolbar");
    toolbar->setMovable(false);
    toolbar->setFloatable(false);
    toolbar->setToolButtonStyle(Qt::ToolButtonTextOnly);

    m_titleLabel = new QLabel("Workspace", toolbar);
    m_titleLabel->setObjectName("paneWorkspaceTitle");
    m_descriptionLabel = new QLabel(toolbar);
    m_descriptionLabel->setObjectName("paneWorkspaceDescription");
    m_descriptionLabel->setVisible(false);
    toolbar->addWidget(m_titleLabel);
    toolbar->addWidget(m_descriptionLabel);
    toolbar->addSeparator();

    auto* viewsButton = new QToolButton(toolbar);
    viewsButton->setText("Views");
    viewsButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    viewsButton->setPopupMode(QToolButton::InstantPopup);
    viewsButton->setObjectName("secondaryButton");
    m_viewsMenu = new QMenu(viewsButton);
    viewsButton->setMenu(m_viewsMenu);
    toolbar->addWidget(viewsButton);

    auto* resetButton = new QPushButton("Reset layout", toolbar);
    resetButton->setObjectName("secondaryButton");
    toolbar->addWidget(resetButton);

    connect(resetButton, &QPushButton::clicked,
            this, &PaneWorkspace::resetLayout);
}

void PaneWorkspace::setWorkspaceTitle(const QString& title,
                                      const QString& description)
{
    if (m_titleLabel) {
        m_titleLabel->setText(title);
    }
    if (m_descriptionLabel) {
        m_descriptionLabel->setText(description);
        m_descriptionLabel->setVisible(!description.trimmed().isEmpty());
    }
}

QWidget* PaneWorkspace::addPane(const QString& id,
                                const QString& title,
                                QWidget* content,
                                Qt::DockWidgetArea area,
                                bool central,
                                bool canHide,
                                int minimumSize,
                                int preferredSize)
{
    if (!content || m_panes.contains(id)) {
        return nullptr;
    }
    if (central && m_centralPane) {
        return nullptr;
    }

    PaneEntry entry;
    entry.content = content;
    entry.area = area;
    entry.central = central;
    entry.minimumSize = qMax(0, minimumSize);
    entry.preferredSize = qMax(0, preferredSize);

    if (central) {
        auto* centralHost = new QFrame(this);
        centralHost->setObjectName(QString("pane_%1").arg(id));
        centralHost->setFrameShape(QFrame::NoFrame);
        centralHost->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        auto* hostLayout = new QVBoxLayout(centralHost);
        hostLayout->setContentsMargins(0, 0, 0, 0);
        hostLayout->setSpacing(0);

        content->setParent(centralHost);
        content->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        hostLayout->addWidget(content, 1);
        setCentralWidget(centralHost);
        centralHost->show();
        content->show();
        m_centralPane = centralHost;
        m_panes.insert(id, entry);
        // Side docks may be registered before the central pane. Apply their
        // preferred sizes only once the complete main-window layout exists.
        applyPreferredSizes();
        return centralHost;
    }

    auto* dock = new QDockWidget(title, this);
    dock->setObjectName(QString("pane_%1").arg(id));
    dock->setAllowedAreas(Qt::AllDockWidgetAreas);
    auto features = QDockWidget::DockWidgetMovable |
        QDockWidget::DockWidgetFloatable;
    if (canHide) {
        features |= QDockWidget::DockWidgetClosable;
    }
    dock->setFeatures(features);
    if (area == Qt::LeftDockWidgetArea || area == Qt::RightDockWidgetArea) {
        dock->setMinimumWidth(entry.minimumSize);
    } else {
        dock->setMinimumHeight(entry.minimumSize);
    }
    content->setParent(dock);
    content->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    dock->setWidget(content);
    addDockWidget(area, dock);
    dock->show();
    content->show();
    entry.dock = dock;
    m_panes.insert(id, entry);

    auto* viewAction = dock->toggleViewAction();
    viewAction->setText(title);
    viewAction->setEnabled(canHide);
    m_viewsMenu->addAction(viewAction);
    connect(dock, &QDockWidget::visibilityChanged,
            this, [this](bool) { syncViewActions(); });

    if (m_centralPane) {
        applyPreferredSizes();
    }
    return dock;
}

void PaneWorkspace::setPaneVisible(const QString& id, bool visible)
{
    const auto it = m_panes.constFind(id);
    if (it == m_panes.cend() || it->central || !it->dock) {
        return;
    }
    it->dock->setVisible(visible);
    syncViewActions();
}

bool PaneWorkspace::isPaneVisible(const QString& id) const
{
    const auto it = m_panes.constFind(id);
    if (it == m_panes.cend()) {
        return false;
    }
    return it->central || (it->dock && it->dock->isVisible());
}

void PaneWorkspace::captureDefaultLayout()
{
    m_defaultLayout = saveState(1);
}

void PaneWorkspace::resetLayout()
{
    if (!m_defaultLayout.isEmpty()) {
        restoreState(m_defaultLayout, 1);
    }
    for (auto it = m_panes.cbegin(); it != m_panes.cend(); ++it) {
        if (it->dock) {
            it->dock->show();
        }
    }
    applyPreferredSizes();
    syncViewActions();
}

void PaneWorkspace::showEvent(QShowEvent* event)
{
    QMainWindow::showEvent(event);
    if (m_centralPane) {
        m_centralPane->show();
    }
    if (m_defaultLayout.isEmpty()) {
        captureDefaultLayout();
    }
    if (!m_initialSizingApplied) {
        applyPreferredSizes();
        m_initialSizingApplied = true;
    }
}

void PaneWorkspace::applyPreferredSizes()
{
    QList<QDockWidget*> horizontalDocks;
    QList<int> horizontalSizes;
    QList<QDockWidget*> verticalDocks;
    QList<int> verticalSizes;

    for (auto it = m_panes.cbegin(); it != m_panes.cend(); ++it) {
        if (!it->dock || it->preferredSize <= 0) {
            continue;
        }
        switch (it->area) {
        case Qt::LeftDockWidgetArea:
        case Qt::RightDockWidgetArea:
            horizontalDocks.append(it->dock);
            horizontalSizes.append(it->preferredSize);
            break;
        case Qt::TopDockWidgetArea:
        case Qt::BottomDockWidgetArea:
            verticalDocks.append(it->dock);
            verticalSizes.append(it->preferredSize);
            break;
        default:
            break;
        }
    }

    if (!horizontalDocks.isEmpty()) {
        resizeDocks(horizontalDocks, horizontalSizes, Qt::Horizontal);
    }
    if (!verticalDocks.isEmpty()) {
        resizeDocks(verticalDocks, verticalSizes, Qt::Vertical);
    }
}

void PaneWorkspace::syncViewActions()
{
    for (auto it = m_panes.cbegin(); it != m_panes.cend(); ++it) {
        if (it->dock) {
            it->dock->toggleViewAction()->setChecked(it->dock->isVisible());
        }
    }
}
