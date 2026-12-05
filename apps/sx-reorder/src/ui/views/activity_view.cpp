#include "activity_view.h"

#include "ui/components/mock_page_helpers.h"

#include <QTableWidget>
#include <QVBoxLayout>

ActivityView::ActivityView(QWidget* parent)
    : PageView(QStringLiteral("Audit"),
               QStringLiteral("Activity"),
               QStringLiteral("Follow long-running operations, review outcomes, and retry recoverable failures."),
               parent)
{
    auto* table = MockPageHelpers::makeTable(
        {QStringLiteral("Result"), QStringLiteral("Operation"),
         QStringLiteral("Environment"), QStringLiteral("Progress"),
         QStringLiteral("Started"), QStringLiteral("Owner")},
        {{QStringLiteral("Review"), QStringLiteral("Parse December catalog"),
          QStringLiteral("Development"), QStringLiteral("148 / 148"), QStringLiteral("Today 09:42"), QStringLiteral("Local user")},
         {QStringLiteral("Success"), QStringLiteral("Validate server catalog"),
          QStringLiteral("Development"), QStringLiteral("3,227 / 3,227"), QStringLiteral("Yesterday"), QStringLiteral("Local user")},
         {QStringLiteral("Failed"), QStringLiteral("Image preparation"),
          QStringLiteral("Development"), QStringLiteral("76 / 82"), QStringLiteral("2 days ago"), QStringLiteral("Local user")}},
        this);
    contentLayout()->addWidget(table, 1);
}
