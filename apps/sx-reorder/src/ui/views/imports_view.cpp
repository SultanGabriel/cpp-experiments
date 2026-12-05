#include "imports_view.h"

#include "ui/components/mock_page_helpers.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

ImportsView::ImportsView(QWidget* parent)
    : PageView(QStringLiteral("Ingestion"),
               QStringLiteral("Imports"),
               QStringLiteral("Create isolated batches from supplier documents before any product becomes a server change."),
               parent)
{
    auto* newImport = new QPushButton(QStringLiteral("New import"), this);
    newImport->setObjectName(QStringLiteral("primaryButton"));
    newImport->setEnabled(false);
    newImport->setToolTip(QStringLiteral("Available when the importer service is connected"));
    actionsLayout()->addWidget(newImport);

    contentLayout()->addWidget(MockPageHelpers::makeNotice(
        QStringLiteral("Staged by design"),
        QStringLiteral("Parsing creates a local batch first. Validation and server matching happen before create or update operations are proposed."),
        this));

    auto* table = MockPageHelpers::makeTable(
        {QStringLiteral("State"), QStringLiteral("Batch"),
         QStringLiteral("Supplier"), QStringLiteral("Source"),
         QStringLiteral("Items"), QStringLiteral("Issues"),
         QStringLiteral("Created")},
        {{QStringLiteral("Needs review"), QStringLiteral("December catalog"),
          QStringLiteral("Greyfood"), QStringLiteral("products-dec.xlsx"),
          QStringLiteral("148"), QStringLiteral("12"), QStringLiteral("Today 09:42")},
         {QStringLiteral("Ready"), QStringLiteral("Tea assortment"),
          QStringLiteral("La Natura"), QStringLiteral("tea-list.xlsx"),
          QStringLiteral("36"), QStringLiteral("0"), QStringLiteral("Yesterday")},
         {QStringLiteral("Completed"), QStringLiteral("November corrections"),
          QStringLiteral("Greyfood"), QStringLiteral("corrections.xml"),
          QStringLiteral("22"), QStringLiteral("0"), QStringLiteral("18 Nov")}},
        this);
    contentLayout()->addWidget(table, 1);
}
