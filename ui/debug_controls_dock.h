#pragma once

#include <QWidget>

class QSlider;
class QLabel;
class QCheckBox;

class DebugControlsDock : public QWidget {
    Q_OBJECT

public:
    explicit DebugControlsDock(QWidget* parent = nullptr);

signals:
    void sunAngleChanged(int value);
    void nightStrengthChanged(int value);
    void twilightSoftnessChanged(int value);

    void airportsVisibleChanged(bool visible);
    void waypointsVisibleChanged(bool visible);
    void vorsVisibleChanged(bool visible);
    void ndbsVisibleChanged(bool visible);
    void runwaysVisibleChanged(bool visible);

private:
    QSlider* m_sunSlider = nullptr;
    QSlider* m_nightSlider = nullptr;
    QSlider* m_twilightSlider = nullptr;

    QCheckBox* m_airportsBox = nullptr;
    QCheckBox* m_waypointsBox = nullptr;
    QCheckBox* m_vorsBox = nullptr;
    QCheckBox* m_ndbsBox = nullptr;
    QCheckBox* m_runwaysBox = nullptr;
};

