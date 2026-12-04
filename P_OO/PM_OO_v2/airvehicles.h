#ifndef AIRVEHICLES_H
#define AIRVEHICLES_H

#include "baseentity.h"

enum class StateRD : int8_t { Destruction = -1, NotEntered = 0, InBoarding = 1, GoToTPP1 = 2, InTPP1 = 3, GoToTB = 4, InTB = 5, HoldPosition = 6, GoToTPP2 = 7, InTPP2 = 8 };
enum class VideoCameraRD : int8_t { Disable = 0, EnabledSearch = 1, EnabledCatch = 2 };
enum class StateUD : int8_t { Destruction = -1, NotEntered = 0, InBoarding = 1, GoByTask = 2, InTheDistanceFromTheBEKP = 3, GoToBEKP = 4 };
enum class StateNK : int8_t { Destruction = -1, NotEntered = 0, Exists_MarchingSpeed = 1, Exists_MaxSpeed = 2 , Ivisible = 3};

class RD_Entity : public BaseEntity {
public:
    RD_Entity() : BaseEntity() {}

    StateRD stateRD = StateRD :: NotEntered;
    VideoCameraRD videoCameraRD = VideoCameraRD ::Disable;
    double altitude = 1000;
    double cameraAngle = 0;
    double viewAngle = 90;
    double viewRange = 5;

    void autoTrackTarget(const QPointF &targetPos) {
        if (videoCameraRD == VideoCameraRD ::EnabledCatch) cameraAngle = GeoMath::getBearing(m_position, targetPos, m_course);
    }

    void setAltitude(double alt) { altitude = alt; }
};

// Класс для УД (Ударный Дрон)
class UD_Entity : public BaseEntity {
public:
    UD_Entity() : BaseEntity() {}
    double altitude = 500;
    StateUD stateUD = StateUD :: NotEntered;

    void setAltitude(double alt) { altitude = alt; }
};

// Класс для БЭК-П
class BEKP_Entity : public BaseEntity {
public:
    StateNK stateBekp = StateNK :: NotEntered;
    BEKP_Entity() : BaseEntity() {}
};

// Класс для Корабля (НК)
class Vessel_Entity : public BaseEntity {
public:
    StateNK stateNK = StateNK :: NotEntered;
    Vessel_Entity() : BaseEntity() {}
};

#endif // AIRVEHICLES_H
