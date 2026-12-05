#include "draft_items_view.h"

#include "ui/components/mock_page_helpers.h"

#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

DraftItemsView::DraftItemsView(QWidget* parent)
    : PageView(QStringLiteral("Preparation"),
               QStringLiteral("Draft items"),
               QStringLiteral("Validate and correct imported records without changing the server catalog."),
               parent)
{
    auto* validate = new QPushButton(QStringLiteral("Validate batch"), this);
    validate->setObjectName(QStringLiteral("primaryButton"));
    validate->setEnabled(false);
    validate->setToolTip(QStringLiteral("Available when the validation service is connected"));
    actionsLayout()->addWidget(validate);

    auto* search = new QLineEdit(this);
    search->setPlaceholderText(QStringLiteral("Filter drafts by product, EAN, article, or issue…"));
    search->setClearButtonEnabled(true);
    contentLayout()->addWidget(search);

    auto* table = MockPageHelpers::makeTable(
        {QStringLiteral("State"), QStringLiteral("Article"),
         QStringLiteral("EAN"), QStringLiteral("Draft product"),
         QStringLiteral("Server match"), QStringLiteral("Validation")},
        {{QStringLiteral("Ready"), QStringLiteral("GF-1042"), QStringLiteral("4000000104211"),
          QStringLiteral("Espresso capsules · 10 pack"), QStringLiteral("GF-1042"), QStringLiteral("Valid")},
         {QStringLiteral("Invalid"), QStringLiteral("GF-1058"), QStringLiteral("—"),
          QStringLiteral("Chocolate wafer multipack"), QStringLiteral("No match"), QStringLiteral("EAN is required")},
         {QStringLiteral("Needs review"), QStringLiteral("GF-2048"), QStringLiteral("4000000204829"),
          QStringLiteral("Oat cereal · 500 g"), QStringLiteral("GF-2048"), QStringLiteral("Price changed")},
         {QStringLiteral("Matched"), QStringLiteral("LN-0815"), QStringLiteral("9000000081542"),
          QStringLiteral("Herbal tea selection"), QStringLiteral("LN-0815"), QStringLiteral("Server item disabled")}},
        this);
    contentLayout()->addWidget(table, 1);

    connect(search, &QLineEdit::textChanged,
            this, [table](const QString& text) {
        for (int row = 0; row < table->rowCount(); ++row) {
            bool visible = text.trimmed().isEmpty();
            for (int column = 0; column < table->columnCount() && !visible; ++column) {
                visible = table->item(row, column)->text().contains(text, Qt::CaseInsensitive);
            }
            table->setRowHidden(row, !visible);
        }
    });
}
