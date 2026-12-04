#ifndef MAPRENDERER_H
#define MAPRENDERER_H

#include <QPainter>
#include <QPointF>
#include <QtMath>
#include "airvehicles.h"

struct CameraTransform {
    QPointF cameraPos;
    double zoomLevel;
    bool isChangeGeo;
    double shipCourse;
    QPointF shipPos;
    int width;
    int height;
};

class MapRenderer {
public:
    static const double PIXEL_PER_KM;

    // Математика координат
    static QPointF worldToScreen(const QPointF &worldPos, const CameraTransform &cam);
    static QPointF screenToWorld(const QPointF &screenPos, const CameraTransform &cam);
    static double getScreenAngle(double course, const CameraTransform &cam);

    // Базовые элементы
    static void drawGrid(QPainter &painter, const CameraTransform &cam);
    static void drawCompass(QPainter &painter, QPointF center, const CameraTransform &cam);
    static void drawVector(QPainter &painter, int slider_vector, const BaseEntity *entity, const CameraTransform &cam);
    static void drawTrack(QPainter &painter, const BaseEntity *entity, const CameraTransform &cam);

    // Отрисовка конкретных объектов
    static void drawVessel(QPainter &painter, const Vessel_Entity *vessel, int slider_vector, const CameraTransform &cam);
    static void drawRD(QPainter &painter, const RD_Entity *rd, int slider_vector, const CameraTransform &cam, const QPointF &targetPos, bool isTargetVisible);
    static void drawUD(QPainter &painter, const UD_Entity *ud, int slider_vector, const CameraTransform &cam);
    static void drawBEKP(QPainter &painter, const BEKP_Entity *bekp, int slider_vector, const CameraTransform &cam);
};

#endif // MAPRENDERER_H
