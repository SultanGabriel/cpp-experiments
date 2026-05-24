#pragma once

#include <QWidget>

class QLineEdit;
class QPushButton;
class QListWidget;
class QLabel;

class FlightPlanDock : public QWidget {
    Q_OBJECT

public:
    explicit FlightPlanDock(QWidget* parent = nullptr);

signals:
    void routeTextSubmitted(const QString& routeText);

private:
    QLineEdit* m_routeInput = nullptr;
    QPushButton* m_parseButton = nullptr;
    QListWidget* m_legList = nullptr;
    QLabel* m_statusLabel = nullptr;
};
