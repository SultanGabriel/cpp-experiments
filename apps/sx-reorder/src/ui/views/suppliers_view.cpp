#include "suppliers_view.h"

#include "ui/components/mock_page_helpers.h"

#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

SuppliersView::SuppliersView(QWidget* parent)
    : PageView(QStringLiteral("Partners"),
               QStringLiteral("Suppliers & logistics"),
               QStringLiteral("Manage supplier ownership and the logistics context used by product operations."),
               parent)
{
    auto* addSupplier = new QPushButton(QStringLiteral("Add supplier"), this);
    addSupplier->setObjectName(QStringLiteral("primaryButton"));
    addSupplier->setEnabled(false);
    addSupplier->setToolTip(QStringLiteral("Available when supplier administration is connected"));
    actionsLayout()->addWidget(addSupplier);

    auto* table = MockPageHelpers::makeTable(
        {QStringLiteral("State"), QStringLiteral("Supplier"),
         QStringLiteral("Products"), QStringLiteral("Logistics centers"),
         QStringLiteral("Coverage")},
        {{QStringLiteral("Active"), QStringLiteral("Greyfood"),
          QStringLiteral("2,799"), QStringLiteral("2"), QStringLiteral("DE · AT · CH")},
         {QStringLiteral("Active"), QStringLiteral("La Natura Lifestyle"),
          QStringLiteral("134"), QStringLiteral("1"), QStringLiteral("AT · DE")},
         {QStringLiteral("Review"), QStringLiteral("New supplier draft"),
          QStringLiteral("0"), QStringLiteral("0"), QStringLiteral("Not configured")}},
        this);
    contentLayout()->addWidget(table, 1);
}
