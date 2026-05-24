#pragma once

#include <QMainWindow>

class GlobeView;
class FlightPlanDock;
class DebugControlsDock;
class SearchDock;
class FeatureDetailsDock;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private:
    void setupCentralGlobe();
    void setupDocks();
    void bindUiSignals();

private:
    GlobeView* m_globe = nullptr;

    FlightPlanDock* m_flightPlanDock = nullptr;
    DebugControlsDock* m_debugControlsDock = nullptr;
    SearchDock* m_searchDock = nullptr;
    FeatureDetailsDock* m_featureDetailsDock = nullptr;
};
