#ifndef MAPWIDGET_H
#define MAPWIDGET_H

#include <QWidget>
#include <QPointF>
#include <QWheelEvent>
#include <QMouseEvent>
#include "simulationengine.h"
#include "maprenderer.h"

struct Meteo {
    double Swind = 21.9;
    double Cwind = 82.2;
    double wave = 3.5;
    double Ccloud = 457.1;
    double Vrange = 10461.7;
};

class MapWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MapWidget(QWidget *parent = 0);
    ~MapWidget();

    SimulationEngine *engine;

    int slider_vector = 3;
    double zoomLevel = 1.0;
    bool isDragging = false;
    bool isChangeGeo = false;

    QPointF lastMousePos = QPointF(0.0, 0.0);
    QPointF cameraPos = QPointF(0.0, 0.0);

    Meteo meteo;

    QPointF screenToWorld(QPointF screenPos);
    CameraTransform getCameraTransform() const;

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
};

#endif // MAPWIDGET_H
