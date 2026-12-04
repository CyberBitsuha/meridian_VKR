#include "simulationengine.h"

SimulationEngine::SimulationEngine(QObject *parent) : QObject(parent)
{
    ship = new Vessel_Entity();
    rd = new RD_Entity();
    ud = new UD_Entity();
    bekp = new BEKP_Entity();

}

SimulationEngine::~SimulationEngine()
{
    delete ship;
    delete rd;
    delete ud;
    delete bekp;
}

