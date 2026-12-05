#pragma once

#include <QFrame>
#include <QString>

class QLabel;

class SummaryCard final : public QFrame {
public:
    explicit SummaryCard(const QString& label,
                         const QString& value,
                         const QString& detail,
                         QWidget* parent = nullptr);

    void setValue(const QString& value);
    void setDetail(const QString& detail);

private:
    QLabel* m_valueLabel = nullptr;
    QLabel* m_detailLabel = nullptr;
};
