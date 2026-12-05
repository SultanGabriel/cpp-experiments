#pragma once

#include "ui/components/page_view.h"

class ApplicationState;
class SummaryCard;

class DashboardView final : public PageView {
public:
    explicit DashboardView(ApplicationState* state, QWidget* parent = nullptr);

private:
    void refreshSession();

    ApplicationState* m_state = nullptr;
    SummaryCard* m_environmentCard = nullptr;
};
