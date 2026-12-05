#pragma once

#include "application/page_id.h"

#include <QListWidget>

class ApplicationState;

class NavigationView final : public QListWidget {
    Q_OBJECT

public:
    explicit NavigationView(ApplicationState* state, QWidget* parent = nullptr);

private:
    void addPage(const QString& label, PageId page);
    void selectPage(PageId page);

    ApplicationState* m_state = nullptr;
};
