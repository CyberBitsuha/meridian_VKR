#ifndef STAGE_CONTROLLER_H
#define STAGE_CONTROLLER_H

#pragma once

#include <QObject>
#include <QVector>
#include <QTimer>

#include "stage.h"

class SimulationEngine;

class StageController : public QObject
{
    Q_OBJECT

public:
    explicit StageController(
        SimulationEngine& engine,
        QObject* parent = nullptr);

    void setStages(const QVector<Stage>& stages);


    void start();

    void handleStage(int index);

    int currentStage() const;

signals:

    void stageActivated(int index);

    void stageCompleted(int index);

    void stageTimeUpdated(int index, QString text);

private slots:

    void onStageTimerFinished();

private:

    void startNextStage(int next);

    int calculateStageTime(int stageIndex);

private:

    QVector<Stage> m_stages;

    SimulationEngine& m_engine;

    QTimer m_stageTimer;

    int m_currentStage = -1;
};
#endif // STAGE_CONTROLLER_H
