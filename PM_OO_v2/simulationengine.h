#ifndef SIMULATIONENGINE_H
#define SIMULATIONENGINE_H

#include <QObject>
#include <QTimer>
#include "airvehicles.h"
#include "geomath.h"

class SimulationEngine : public QObject
{
    Q_OBJECT
public:
    explicit SimulationEngine(QObject *parent = 0);
    ~SimulationEngine();

    Vessel_Entity* getShip() const { return ship; }
    RD_Entity* getRD() const { return rd; }
    UD_Entity* getUD() const { return ud; }
    BEKP_Entity* getBEKP() const { return bekp; }

signals:
    void simulationUpdated();

private slots:
    void onTimerTick();

private:
    QTimer *timer;
    Vessel_Entity *ship;
    RD_Entity *rd;
    UD_Entity *ud;
    BEKP_Entity *bekp;
};

#endif // SIMULATIONENGINE_H
