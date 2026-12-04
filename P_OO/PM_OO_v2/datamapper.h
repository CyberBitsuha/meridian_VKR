#ifndef DATAMAPPER_H
#define DATAMAPPER_H

#include "transfersructur.h"
#include "airvehicles.h"
#include "mapwidget.h" // Для нашей внутренней структуры Meteo

class DataMapper
{
public:
    // Перевод Метео
    static void applyMeteo(Meteo &internalMeteo, const TransferSructur::Meteo &externalMeteo) {
        internalMeteo.Swind = externalMeteo.windSpeed;
        internalMeteo.Cwind = externalMeteo.windDirection;
        internalMeteo.wave = static_cast<double>(externalMeteo.seaState);
        internalMeteo.Ccloud = externalMeteo.cloudBase;
        internalMeteo.Vrange = externalMeteo.visibility;
    }

    // Перевод Корабля (НК)
    static void applyNK(Vessel_Entity *ship, const TransferSructur::NK &extNK) {
        if (extNK.state == TransferSructur::StateNK::Destruction) return; // Логика уничтожения

        ship->updatePositionFromNetwork(QPointF(extNK.x, extNK.y));
        ship->setCourse(extNK.course);
        ship->setSpeed(extNK.speed);
    }

    // Перевод Разведывательного Дрона (РД)
    static void applyRD(RD_Entity *rd, const TransferSructur::RD &extRD) {
        if (extRD.state == TransferSructur::StateRD::Destruction) return;

        rd->updatePositionFromNetwork(QPointF(extRD.x, extRD.y));
        rd->setCourse(extRD.course);
        rd->setSpeed(extRD.speed);
        rd->setAltitude(extRD.height);

        // Маппинг камеры: если статус камеры > 0, считаем что она "Включена/захват"
        rd->state = (extRD.fVideo != TransferSructur::VideoCameraRD::Disable);
        rd->cameraAngle = extRD.bearingCamera;
    }

    // Перевод Ударного Дрона (УД)
    static void applyUD(UD_Entity *ud, const TransferSructur::UD &extUD) {
        if (extUD.state == TransferSructur::StateUD::Destruction) return;

        ud->updatePositionFromNetwork(QPointF(extUD.x, extUD.y));
        ud->setCourse(extUD.course);
        ud->setSpeed(extUD.speed);
        ud->setAltitude(extUD.height);
    }

    // Перевод БЭК-П
    static void applyBEKP(BEKP_Entity *bekp, const TransferSructur::BEKP &extBEKP) {
        bekp->updatePositionFromNetwork(QPointF(extBEKP.x, extBEKP.y));
        bekp->setCourse(extBEKP.course);
        bekp->setSpeed(extBEKP.speed);
        // Если bearing/trad нужны для логики - добавь их в класс BEKP_Entity
    }
};

#endif // DATAMAPPER_H
