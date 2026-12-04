#include "stage_controller.h"
#include "simulation_engine.h"

StageController::StageController(
    SimulationEngine& engine,
    QObject* parent)
    : QObject(parent)
    , m_engine(engine)
{
    connect(
        &m_stageTimer,
        &QTimer::timeout,
        this,
        &StageController::onStageTimerFinished);
}

void StageController::setStages(
    const QVector<Stage>& stages)
{
    m_stages = stages;
}

void StageController::start()
{
    startNextStage(0);
}

int StageController::currentStage() const
{
    return m_currentStage;
}

void StageController::handleStage(int index)
{
    emit stageCompleted(index);

    switch(index)
    {
    case 0:
        m_engine.detectStarLink();
        break;
    case 1:
        m_engine.reportStarLinkDetected();
        break;
    case 2:
        m_engine.commandPrepareRD();
        break;
    case 4:
        m_engine.reportRDReady();
        break;
    case 5:
        m_engine.commandStartRD();
        break;
    case 6:
        m_engine.RPStartRD();
        break;
    case 11:
        m_engine.enableCamera();
        break;
    case 12:
        m_engine.detectTargetVisual();
        break;
    case 13:
        m_engine.lockTarget();
        break;
    case 14:
        m_engine.commandPrepareUD();
        break;
    case 15:
        m_engine.reportUDReady();
        break;
    case 16:
        m_engine.commandStartUD();
        break;
    case 17:
        m_engine.RPStartUD();
        break;
    case 21:
        m_engine.correctCY();
        break;
    case 22:
        m_engine.reportTargetDestroyed();
        break;
    }

    startNextStage(index + 1);
}
void StageController::startNextStage(int next)
{
    if (next >= m_stages.size())
        return;

    m_currentStage = next;

    emit stageActivated(next);

    const Stage& stage = m_stages[next];

    if (stage.type == StageTimed)
    {
        if (next == 7 ||
            next == 10 ||
            next == 18 ||
            next == 19 ||
            next == 20 ||
            next == 24 ||
            next == 25)
        {
            return;
        }

        int duration = stage.duration;

        if (duration < 0)
            duration = calculateStageTime(next);

        m_stageTimer.start(duration);
    }
}

void StageController::onStageTimerFinished()
{
    m_stageTimer.stop();

    emit stageCompleted(m_currentStage);

    startNextStage(m_currentStage + 1);
}

int StageController::calculateStageTime(int stageIndex)
{
    switch(stageIndex)
    {
    case 3: return 2000;
    case 8: return 2000;
    case 9: return 2000;
    default: return 1000;
    }
}
