#ifndef AIRVEHICLES_H
#define AIRVEHICLES_H

#include "baseentity.h"

class RD_Entity : public BaseEntity {
public:
    RD_Entity() : BaseEntity("RD", QPointF(2.5, -1), 70, 1, true) {}

    bool state = false;
    double altitude = 0;
    double cameraAngle = 0;
    double viewAngle = 90;
    double viewRange = 5;

    void autoTrackTarget(const QPointF &targetPos) {
        if (state) cameraAngle = GeoMath::getBearing(m_position, targetPos, m_course);
    }

    void setAltitude(double alt) { altitude = alt; }
};

// Класс для УД (Ударный Дрон)
class UD_Entity : public BaseEntity {
public:
    UD_Entity() : BaseEntity("UD", QPointF(-4.5, -8.5), 90, 100, true) {}
    double altitude = 0;

    void setAltitude(double alt) { altitude = alt; }
};

// Класс для БЭК-П
class BEKP_Entity : public BaseEntity {
public:
    BEKP_Entity() : BaseEntity("BEKP", QPointF(5, 0.5), 270, 1000, false) {}
};

// Класс для Корабля (НК)
class Vessel_Entity : public BaseEntity {
public:
    Vessel_Entity() : BaseEntity("NK", QPointF(0.5, 7.5), 90, 100, true) {}
};

#endif // AIRVEHICLES_H
