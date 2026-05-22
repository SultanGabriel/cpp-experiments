#pragma once

#include <Qt3DExtras/Qt3DWindow>
#include <QWidget>
#include <QScopedPointer>

class GlobeWidget : public QWidget {
    Q_OBJECT
public:
    GlobeWidget(QWidget* parent = nullptr);
    ~GlobeWidget();

private:
    QScopedPointer<Qt3DExtras::Qt3DWindow> m_view;
};
