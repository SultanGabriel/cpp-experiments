#pragma once

#include "application/page_id.h"

#include <QWidget>

class ApplicationState;
class QLabel;

class ContextView final : public QWidget {
    Q_OBJECT

public:
    explicit ContextView(ApplicationState* state, QWidget* parent = nullptr);

private:
    void showPageContext(PageId page);
    void refreshSession();

    ApplicationState* m_state = nullptr;
    QLabel* m_contextTitle = nullptr;
    QLabel* m_contextText = nullptr;
    QLabel* m_environment = nullptr;
};
