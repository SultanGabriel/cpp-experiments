#include "widget_globe.h"
#include <Qt3DCore/QEntity>
#include <Qt3DExtras/QSphereMesh>
#include <Qt3DExtras/QTextureMaterial>
#include <Qt3DExtras/qphongmaterial>
#include <Qt3DExtras/QOrbitCameraController>
#include <QVBoxLayout>
#include <Qt3DRender/QCamera>
#include <QVector3D>

GlobeWidget::GlobeWidget(QWidget* parent)
    : QWidget(parent)
    , m_view(new Qt3DExtras::Qt3DWindow())
{
    // Root
    Qt3DCore::QEntity *rootEntity = new Qt3DCore::QEntity;

    // Sfera
    auto *sphere = new Qt3DExtras::QSphereMesh();
    sphere->setRadius(1.0);
    sphere->setRings(80);
    sphere->setSlices(120);

    // Textura
	auto *material = new Qt3DExtras::QPhongMaterial();
	material->setDiffuse(QColor(150, 100, 255));

    // Entitate
    auto *ent = new Qt3DCore::QEntity(rootEntity);
    ent->addComponent(sphere);
    ent->addComponent(material);

    // Cameră
    auto *cam = m_view->camera();
    cam->lens()->setPerspectiveProjection(60.f, 16.0f/9.0f, 0.1f, 100.0f);
    cam->setPosition(QVector3D(0, 0, 4));
    cam->setViewCenter(QVector3D(0, 0, 0));

    // Orbit control
    auto *orbit = new Qt3DExtras::QOrbitCameraController(rootEntity);
    orbit->setCamera(cam);

    m_view->setRootEntity(rootEntity);

    // Integrare în QWidget
    QWidget *container = QWidget::createWindowContainer(m_view.data(), this);
    container->setMinimumSize(400, 400);
    container->setFocusPolicy(Qt::StrongFocus);

    auto *lay = new QVBoxLayout(this);
    lay->setContentsMargins(0,0,0,0);
    lay->addWidget(container);
}

GlobeWidget::~GlobeWidget() {}
