#pragma once

#include "ui/components/page_view.h"

class ApplicationState;
class EnvironmentStore;
class QLabel;

class SettingsView final : public PageView {
    Q_OBJECT

public:
    explicit SettingsView(ApplicationState* state,
                          EnvironmentStore* environmentStore,
                          QWidget* parent = nullptr);

signals:
    void signOutRequested();

private:
    void refreshSession();

    ApplicationState* m_state = nullptr;
    EnvironmentStore* m_environmentStore = nullptr;
    QLabel* m_identity = nullptr;
    QLabel* m_environment = nullptr;
};
