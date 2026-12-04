#include "simulationengine.h"

const int TIMEPERIOD = 50;

SimulationEngine::SimulationEngine(QObject *parent) : QObject(parent)
{
    ship = new Vessel_Entity();
    rd = new RD_Entity();
    ud = new UD_Entity();
    bekp = new BEKP_Entity();

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(onTimerTick()));
    timer->start(TIMEPERIOD);
}

SimulationEngine::~SimulationEngine()
{
    delete ship;
    delete rd;
    delete ud;
    delete bekp;
}

void SimulationEngine::onTimerTick()
{
    double dt = TIMEPERIOD / 3600000.0;

    ship->advance(dt);
    rd->advance(dt);
    ud->advance(dt);
    bekp->advance(dt);

    rd->autoTrackTarget(bekp->position());

    double distToBekp = GeoMath::getDistance(rd->position(), bekp->position());
    double relativeBearing = GeoMath::getBearing(rd->position(), bekp->position(), rd->cameraAngle + rd->course());

    if (relativeBearing > 180) relativeBearing -= 360;

    bool isVisible = (distToBekp <= rd->viewRange) && (qAbs(relativeBearing) <= rd->viewAngle / 2.0);
    if (!isVisible) {
        rd->state = false;
    }

    emit simulationUpdated();
}
