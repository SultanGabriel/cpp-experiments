#include "navigation_view.h"

#include "application/application_state.h"

#include <QListWidgetItem>
#include <QSignalBlocker>
#include <QVariant>

NavigationView::NavigationView(ApplicationState* state, QWidget* parent)
    : QListWidget(parent)
    , m_state(state)
{
    setObjectName(QStringLiteral("reorderNavigation"));
    setSelectionMode(QAbstractItemView::SingleSelection);

    addPage(QStringLiteral("Dashboard"), PageId::Dashboard);
    addPage(QStringLiteral("Server catalog"), PageId::ServerCatalog);
    addPage(QStringLiteral("Imports"), PageId::Imports);
    addPage(QStringLiteral("Draft items"), PageId::DraftItems);
    addPage(QStringLiteral("Planned changes"), PageId::Changes);
    addPage(QStringLiteral("Suppliers & logistics"), PageId::Suppliers);
    addPage(QStringLiteral("Activity"), PageId::Activity);
    addPage(QStringLiteral("Settings"), PageId::Settings);

    connect(this, &QListWidget::currentRowChanged,
            this, [this](int row) {
        if (!m_state || row < 0) {
            return;
        }

        const auto* selectedItem = item(row);
        m_state->setCurrentPage(
            static_cast<PageId>(selectedItem->data(Qt::UserRole).toInt()));
    });

    if (m_state) {
        connect(m_state, &ApplicationState::currentPageChanged,
                this, &NavigationView::selectPage);
        selectPage(m_state->currentPage());
    }
}

void NavigationView::addPage(const QString& label, PageId page)
{
    auto* pageItem = new QListWidgetItem(label, this);
    pageItem->setData(Qt::UserRole, static_cast<int>(page));
}

void NavigationView::selectPage(PageId page)
{
    const QSignalBlocker blocker(this);
    const int pageValue = static_cast<int>(page);

    for (int row = 0; row < count(); ++row) {
        if (item(row)->data(Qt::UserRole).toInt() == pageValue) {
            setCurrentRow(row);
            return;
        }
    }
}
