#pragma once

#include <QWidget>

class QLabel;

class FinanceLoansPage final : public QWidget {
    Q_OBJECT

public:
    explicit FinanceLoansPage(QWidget* parent = nullptr);

private:
    QLabel* m_status = nullptr;
};
