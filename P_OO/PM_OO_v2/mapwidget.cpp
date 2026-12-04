#include "mapwidget.h"
#include "geomath.h"

MapWidget::MapWidget(QWidget *parent) : QWidget(parent)
{
    engine = new SimulationEngine(this);

    connect(engine, SIGNAL(simulationUpdated()), this, SLOT(update()));
}

MapWidget::~MapWidget() {}

CameraTransform MapWidget::getCameraTransform() const {
    CameraTransform cam;
    cam.cameraPos = cameraPos;
    cam.zoomLevel = zoomLevel;
    cam.isChangeGeo = isChangeGeo;
    cam.shipCourse = engine->getShip()->course();
    cam.shipPos = engine->getShip()->position();
    cam.width = width();
    cam.height = height();
    return cam;
}

QPointF MapWidget::screenToWorld(QPointF screenPos) {
    return MapRenderer::screenToWorld(screenPos, getCameraTransform());
}

void MapWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(0, 90, 130));

    CameraTransform cam = getCameraTransform();

    MapRenderer::drawGrid(painter, cam);

    if (engine->getRD()->videoCameraRD == VideoCameraRD :: EnabledCatch) {
        engine->getRD()->cameraAngle = GeoMath::getBearing(engine->getRD()->position(), engine->getBEKP()->position(), engine->getRD()->course());
    }

    double distToBekp = GeoMath::getDistance(engine->getRD()->position(), engine->getBEKP()->position());
    double relativeBearing = GeoMath::getBearing(engine->getRD()->position(), engine->getBEKP()->position(), engine->getRD()->cameraAngle + engine->getRD()->course());
    if (relativeBearing > 180) relativeBearing -= 360;

    bool isVisible = (distToBekp <= engine->getRD()->viewRange) && (qAbs(relativeBearing) <= engine->getRD()->viewAngle / 2.0);

    if(!isVisible && engine->getBEKP()->stateBekp != StateNK :: NotEntered) engine->getBEKP()->stateBekp = StateNK :: Ivisible;

    if (engine->getRD()->stateRD != StateRD :: NotEntered && engine->getRD()->stateRD != StateRD :: Destruction)
        MapRenderer::drawRD(painter, engine->getRD(), slider_vector, cam, engine->getBEKP()->position(), isVisible);

    if (engine->getUD()->stateUD != StateUD :: NotEntered && engine->getUD()->stateUD != StateUD :: Destruction)
        MapRenderer::drawUD(painter, engine->getUD(), slider_vector, cam);

    if (engine->getBEKP()->stateBekp != StateNK :: NotEntered && engine->getBEKP()->stateBekp != StateNK :: Destruction)
         MapRenderer::drawBEKP(painter, engine->getBEKP(), slider_vector, cam);

    if (engine->getShip()->stateNK != StateNK :: NotEntered && engine->getShip()->stateNK != StateNK :: Destruction)
        MapRenderer::drawVessel(painter, engine->getShip(), slider_vector, cam);
}

void MapWidget::wheelEvent(QWheelEvent *event) {
    if (event->delta() > 0) zoomLevel *= 1.15;
    else zoomLevel *= 0.87;

    if (isChangeGeo) zoomLevel = qBound(1.0, zoomLevel, 10.0);
    else zoomLevel = qBound(1.0, zoomLevel, 5.0);

    update();
}

void MapWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && !isChangeGeo) {
        isDragging = true;
        lastMousePos = event->pos();
    }
}

void MapWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && !isChangeGeo) isDragging = false;
}

void MapWidget::mouseMoveEvent(QMouseEvent *event) {
    if (isDragging && !isChangeGeo) {
        QPointF delta = event->pos() - lastMousePos;
        lastMousePos = event->pos();

        double scale = MapRenderer::PIXEL_PER_KM * zoomLevel;
        cameraPos -= QPointF(delta.x() / scale, -delta.y() / scale);

        update();
    }
}
