#include "window_main.h"
//#include "widget_globe.h"
#include "globeview.h"

// Standard dockable widget
#include <QDockWidget>
#include <QTextEdit>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QSlider>
#include <QVBoxLayout>
#include <QGroupBox>

#include "sx-textures.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    // -----------------------
    // Centrul: globul
	auto* globe = new GlobeView(this);
	setCentralWidget(globe);

    // -----------------------
    // Sidebar stanga (ex: search/filter)
    auto* dockLeft = new QDockWidget(tr("Search / Filter"), this);
    auto* listWidget = new QListWidget();
    listWidget->addItem("Exemplu Aeroport");
    dockLeft->setWidget(listWidget);
    dockLeft->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::LeftDockWidgetArea, dockLeft);

    // -----------------------
    // Sidebar dreapta (ex: detalii sau toggle bar)
auto* dockRight = new QDockWidget(tr("Render Controls"), this);

auto* panel = new QWidget();
auto* layout = new QVBoxLayout(panel);

// Sun angle slider
auto* sunLabel = new QLabel("Sun angle / day-night");
auto* sunSlider = new QSlider(Qt::Horizontal);
sunSlider->setRange(0, 360);
sunSlider->setValue(0);

// Night strength slider
auto* nightLabel = new QLabel("Night lights strength");
auto* nightSlider = new QSlider(Qt::Horizontal);
nightSlider->setRange(0, 100);
nightSlider->setValue(56); // 56 / 20 = 2.8

// Twilight softness slider
auto* twilightLabel = new QLabel("Twilight softness");
auto* twilightSlider = new QSlider(Qt::Horizontal);
twilightSlider->setRange(1, 100);
twilightSlider->setValue(36); // 36 / 200 = 0.18

layout->addWidget(sunLabel);
layout->addWidget(sunSlider);

layout->addSpacing(12);

layout->addWidget(nightLabel);
layout->addWidget(nightSlider);

layout->addSpacing(12);

layout->addWidget(twilightLabel);
layout->addWidget(twilightSlider);

layout->addStretch();

connect(sunSlider, &QSlider::valueChanged,
        globe, &GlobeView::setSunAngleDegrees);

connect(nightSlider, &QSlider::valueChanged,
        globe, &GlobeView::setNightStrength);

connect(twilightSlider, &QSlider::valueChanged,
        globe, &GlobeView::setTwilightSoftness);

dockRight->setWidget(panel);
dockRight->setFeatures(QDockWidget::AllDockWidgetFeatures);
addDockWidget(Qt::RightDockWidgetArea, dockRight);

    // -----------------------
    // Jos info/status/query log
    auto* dockBottom = new QDockWidget(tr("Log / Status"), this);
    auto* txtBottom = new QTextEdit;
    txtBottom->setPlainText("Aici scrii loguri, status app, etc.");
    dockBottom->setWidget(txtBottom);
    dockBottom->setFeatures(QDockWidget::AllDockWidgetFeatures);
    addDockWidget(Qt::BottomDockWidgetArea, dockBottom);

    // -----------------------
    // Poți să ascunzi/"dock"/"undock" orice parte cu X-ul din colț sau programatic cu close()/show().
    // Poți crea multe QDockWidget, să le clonezi/tab-uiesti etc.
}

MainWindow::~MainWindow() {}
