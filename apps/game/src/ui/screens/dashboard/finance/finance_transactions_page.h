#pragma once

#include <QWidget>

class QLabel;
class QTableWidget;

class FinanceTransactionsPage final : public QWidget {
    Q_OBJECT

public:
    explicit FinanceTransactionsPage(QWidget* parent = nullptr);

private:
    void updateSelection();

    QTableWidget* m_table = nullptr;
    QLabel* m_detail = nullptr;
};
