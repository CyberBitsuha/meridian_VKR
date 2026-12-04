#ifndef GEOMATH_H
#define GEOMATH_H

#include <QPointF>
#include <QtMath>

class GeoMath {
public:
    static double getDistance(const QPointF &p1, const QPointF &p2) {
        return qSqrt(qPow(p2.x() - p1.x(), 2) + qPow(p2.y() - p1.y(), 2));
    }

    static double getBearing(const QPointF &origin, const QPointF &target, double course) {
        double dx = target.x() - origin.x();
        double dy = target.y() - origin.y();
        double angle = qRadiansToDegrees(qAtan2(dx, dy)) - course;
        if (angle < 0) angle += 360.0;
        return angle;
    }

    static double calculatePathDistance(const QPointF &oldPos, const QPointF &newPos) {
        double dx = newPos.x() - oldPos.x();
        double dy = newPos.y() - oldPos.y();
        return qSqrt(dx * dx + dy * dy);
    }
};

#endif // GEOMATH_H
