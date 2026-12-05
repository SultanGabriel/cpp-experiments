#include "changes_view.h"

#include "ui/components/mock_page_helpers.h"

#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

ChangesView::ChangesView(QWidget* parent)
    : PageView(QStringLiteral("Reconciliation"),
               QStringLiteral("Planned changes"),
               QStringLiteral("Compare drafts with server records and approve an explicit create or update plan."),
               parent)
{
    auto* apply = new QPushButton(QStringLiteral("Apply approved"), this);
    apply->setObjectName(QStringLiteral("primaryButton"));
    apply->setEnabled(false);
    apply->setToolTip(QStringLiteral("Live mutations remain disabled until the server gateway is implemented"));
    actionsLayout()->addWidget(apply);

    contentLayout()->addWidget(MockPageHelpers::makeNotice(
        QStringLiteral("No implicit writes"),
        QStringLiteral("Each row becomes a reviewed change with a field-level diff. Conflicts must be resolved before submission."),
        this));
    auto* table = MockPageHelpers::makeTable(
        {QStringLiteral("Decision"), QStringLiteral("Product"),
         QStringLiteral("Server ID"), QStringLiteral("Changed fields"),
         QStringLiteral("Approval")},
        {{QStringLiteral("Update"), QStringLiteral("Espresso capsules · 10 pack"),
          QStringLiteral("prd_1042"), QStringLiteral("pricePerCarton, productImg"), QStringLiteral("Pending")},
         {QStringLiteral("Create"), QStringLiteral("Chocolate wafer multipack"),
          QStringLiteral("—"), QStringLiteral("New server record"), QStringLiteral("Pending")},
         {QStringLiteral("Conflict"), QStringLiteral("Oat cereal · 500 g"),
          QStringLiteral("prd_2048"), QStringLiteral("pricePerCarton changed on both sides"), QStringLiteral("Blocked")},
         {QStringLiteral("Unchanged"), QStringLiteral("Herbal tea selection"),
          QStringLiteral("prd_0815"), QStringLiteral("None"), QStringLiteral("Not required")}},
        this);
    contentLayout()->addWidget(table, 1);
}
