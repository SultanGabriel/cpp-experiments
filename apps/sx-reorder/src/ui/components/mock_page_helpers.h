#pragma once

#include <QList>
#include <QStringList>

class QFrame;
class QTableWidget;
class QWidget;

namespace MockPageHelpers {

QTableWidget* makeTable(const QStringList& headers,
                        const QList<QStringList>& rows,
                        QWidget* parent);
QFrame* makeNotice(const QString& title,
                   const QString& text,
                   QWidget* parent);

} // namespace MockPageHelpers
