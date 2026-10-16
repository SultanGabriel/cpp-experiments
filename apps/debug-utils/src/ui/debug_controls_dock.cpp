#include "debug_controls_dock.h"

#include <QVBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QGroupBox>
#include <QCheckBox>

DebugControlsDock::DebugControlsDock(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(10);

    auto* title = new QLabel("Debug / Render Controls");
    title->setStyleSheet("font-weight: 700; font-size: 14px;");

    // Render group
    auto* renderBox = new QGroupBox("Earth Rendering");
    auto* renderLayout = new QVBoxLayout(renderBox);

    auto* sunLabel = new QLabel("Sun angle / day-night");
    m_sunSlider = new QSlider(Qt::Horizontal);
    m_sunSlider->setRange(0, 360);
    m_sunSlider->setValue(0);

    auto* nightLabel = new QLabel("Night lights strength");
    m_nightSlider = new QSlider(Qt::Horizontal);
    m_nightSlider->setRange(0, 100);
    m_nightSlider->setValue(56);

    auto* twilightLabel = new QLabel("Twilight softness");
    m_twilightSlider = new QSlider(Qt::Horizontal);
    m_twilightSlider->setRange(1, 100);
    m_twilightSlider->setValue(36);

    renderLayout->addWidget(sunLabel);
    renderLayout->addWidget(m_sunSlider);
    renderLayout->addWidget(nightLabel);
    renderLayout->addWidget(m_nightSlider);
    renderLayout->addWidget(twilightLabel);
    renderLayout->addWidget(m_twilightSlider);

    // Layer group
    auto* layerBox = new QGroupBox("Overlay Layers");
    auto* layerLayout = new QVBoxLayout(layerBox);

    m_airportsBox = new QCheckBox("Airports");
    m_waypointsBox = new QCheckBox("Waypoints");
    m_vorsBox = new QCheckBox("VORs");
    m_ndbsBox = new QCheckBox("NDBs");
    m_runwaysBox = new QCheckBox("Runways");

    m_airportsBox->setChecked(true);
    m_waypointsBox->setChecked(false);
    m_vorsBox->setChecked(true);
    m_ndbsBox->setChecked(false);
    m_runwaysBox->setChecked(true);

    layerLayout->addWidget(m_airportsBox);
    layerLayout->addWidget(m_waypointsBox);
    layerLayout->addWidget(m_vorsBox);
    layerLayout->addWidget(m_ndbsBox);
    layerLayout->addWidget(m_runwaysBox);

    root->addWidget(title);
    root->addWidget(renderBox);
    root->addWidget(layerBox);
    root->addStretch();

    connect(m_sunSlider, &QSlider::valueChanged,
            this, &DebugControlsDock::sunAngleChanged);

    connect(m_nightSlider, &QSlider::valueChanged,
            this, &DebugControlsDock::nightStrengthChanged);

    connect(m_twilightSlider, &QSlider::valueChanged,
            this, &DebugControlsDock::twilightSoftnessChanged);

    connect(m_airportsBox, &QCheckBox::toggled,
            this, &DebugControlsDock::airportsVisibleChanged);

    connect(m_waypointsBox, &QCheckBox::toggled,
            this, &DebugControlsDock::waypointsVisibleChanged);

    connect(m_vorsBox, &QCheckBox::toggled,
            this, &DebugControlsDock::vorsVisibleChanged);

    connect(m_ndbsBox, &QCheckBox::toggled,
            this, &DebugControlsDock::ndbsVisibleChanged);

    connect(m_runwaysBox, &QCheckBox::toggled,
            this, &DebugControlsDock::runwaysVisibleChanged);
}
