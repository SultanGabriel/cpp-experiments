#pragma once

#include <QString>

class QFrame;
class QTableWidget;
class QWidget;

namespace TemplateHelpers {

QFrame* makePanel(QWidget* parent = nullptr);
QFrame* makeMetricCard(const QString& value,
                       const QString& label,
                       QWidget* parent);
QTableWidget* makeAirportTable(QWidget* parent);

} // namespace TemplateHelpers
