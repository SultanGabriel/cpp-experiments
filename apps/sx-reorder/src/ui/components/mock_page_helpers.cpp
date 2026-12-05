#include "mock_page_helpers.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

QTableWidget* MockPageHelpers::makeTable(const QStringList& headers,
                                         const QList<QStringList>& rows,
                                         QWidget* parent)
{
    auto* table = new QTableWidget(rows.size(), headers.size(), parent);
    table->setObjectName(QStringLiteral("reorderDataTable"));
    table->setHorizontalHeaderLabels(headers);
    table->setAlternatingRowColors(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setStretchLastSection(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    if (!headers.isEmpty()) {
        table->horizontalHeader()->setSectionResizeMode(headers.size() - 1,
                                                        QHeaderView::Stretch);
    }

    for (int row = 0; row < rows.size(); ++row) {
        const auto& values = rows.at(row);
        for (int column = 0; column < headers.size(); ++column) {
            auto* item = new QTableWidgetItem(
                column < values.size() ? values.at(column) : QString());
            table->setItem(row, column, item);
        }
    }
    return table;
}

QFrame* MockPageHelpers::makeNotice(const QString& title,
                                    const QString& text,
                                    QWidget* parent)
{
    auto* frame = new QFrame(parent);
    frame->setObjectName(QStringLiteral("reorderNotice"));
    auto* layout = new QVBoxLayout(frame);
    layout->setContentsMargins(14, 12, 14, 12);
    layout->setSpacing(4);

    auto* titleLabel = new QLabel(title, frame);
    titleLabel->setObjectName(QStringLiteral("cardTitle"));
    auto* textLabel = new QLabel(text, frame);
    textLabel->setObjectName(QStringLiteral("mutedText"));
    textLabel->setWordWrap(true);

    layout->addWidget(titleLabel);
    layout->addWidget(textLabel);
    return frame;
}
