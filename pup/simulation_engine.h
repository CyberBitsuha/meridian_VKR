#ifndef SIMULATION_ENGINE_H
#define SIMULATION_ENGINE_H

#include "data_manager.h"
#include <QObject>
#include <QTimer>
#include "../NetworkLib/interface/pm_cod.h"
#include <QColor>

class SimulationEngine : public QObject
{
    Q_OBJECT
public:
    explicit SimulationEngine(DataManager& dataManager, QObject *parent = nullptr);

    // Метод для передачи указателя на сетевой клиент из MainWindow
    void setNetworkClient(NetworkLib::Interface::PM_COD* client) { m_networkClient = client; }

    // Метод для доступа к DataManager (если понадобится в MainWindow)
    DataManager& getDataManager() { return m_dataManager; }

    // --- Методы действий и докладов ---
    void detectStarLink(float bearing);
    void reportStarLinkDetected();
    void commandPrepareRD();
    void reportRDReady();
    void commandStartRD();
    void RPStartRD();
    void handoverRDToOperator();
    void enableCamera();
    void detectTargetVisual();
    void lockTarget();
    void commandPrepareUD();
    void reportUDReady();
    void commandStartUD();
    void RPStartUD();
    void correctCY();
    void reportTargetDestroyed();
    void commandReturnRD();
    void reportRDReturned();
    void reset();

    // --- Время и расчеты ---
    void startSimulationTime();
    void stopSimulationTime();
    void resetSimulationTime();
    float getSimulationTime() const;
    float getCheckTime() const;

    void calculateTransferPoint();
    void calculatePatrolPoint();
    void calculateUDLaunchCourse();

    float calculateDistance(float x_dron, float y_dron, float x_T, float y_T);
    float calculateTime(float distance, float speed);
    void startTbarrTracking();

    void calculateTargetFromRD();
    void calculateTargetFromNK();
    void updateUDGuidance();
    void checkReturnToTPP2();
    void startTPP2Timer();
    void startReturnNKTimer();

    float CalculateBearing(    float x1,
                           float y1,
                           float x2,
                           float y2);
    void calculateReturnTPP();

    // --- Геттеры флагов ---
    bool isStarLinkDetected() const;
    bool isReportDetected() const;
    bool isRDPrepared() const;
    bool isRDReady() const;
    bool isRDStarted() const;
    bool isRPStartRD() const;
    bool isRDHandover() const;
    bool isCameraEnabled() const;
    bool isTargetDetected() const;
    bool isTargetLocked() const;
    bool isUDPrepared() const;
    bool isUDReady() const;
    bool isUDStarted() const;
    bool isRPStartUD() const;
    bool iscorrectCY() const;
    bool isTargetDestroyed() const;
    bool isReturnCommanded() const;
    bool isRDReturned() const;
    void pauseTimers();
    void resumeTimers();


signals:
    void timeUpdated(float time);
    void tppTimeCalculate(float time);
    void barrTimeCalculate(float time);
    void tppProgress(float elapsed, float total);
    void barrProgress(float elapsed, float total);

    void reachedTPP();
    void reachedTbarr();
    void reachedTarget();
    void targetDestroyedSignal();

    void udProgressTo500(float elapsed, float total);
    void udProgressToTarget(float elapsed, float total);

    void returnProgressTPP2(float elapsed, float total);
    void returnProgressNK(float elapsed, float total);

    void reachedTPP2();
    void reachedNK();
    void reached500m();

    void tpp2Progress(float current, float total);

    void logMessage(const QString& message);

    void bekpDataChanged();

    void processStageChanged(
        LocalData::StageModulation stage,
        LocalData::StatusModulation status);
    void rdDataChanged();
    void udDataChanged();

public slots:
    void updateTime();
    void checkDistanceTPP();
    void checkDistanceTbarr();
    void checkReturnToNK();

private:
    DataManager& m_dataManager;


    NetworkLib::Interface::PM_COD* m_networkClient = nullptr;

    void logToConsole(const QString& message);

    QTimer m_timer;
    float m_simulationTime = 0.0;

    // Таймеры и время по этапам
    QTimer timer_check;
    float m_checkTime = 0.0;

    QTimer timer_check2;
    float m_checkTime2 = 0.0;

    QTimer timer_tpp2;
    float m_tpp2Time = 0.0;

    QTimer timer_ud;
    float m_udTime = 0.0;
    float m_udTotalTime = 0.0;

    QTimer timer_return_tpp2;
    QTimer timer_return_nk;

    bool m_timerWasActive = false;
    bool m_checkWasActive = false;
    bool m_check2WasActive = false;
    bool m_udWasActive = false;
    bool m_returnTPP2WasActive = false;
    bool m_returnNKWasActive = false;

    float m_returnTime1 = 0.0;
    float m_returnTime2 = 0.0;
    double m_distanceToTarget = 0.0;

    float m_udTimeTo500 = 0.0;
    float m_udTimeToTarget = 0.0;
    float m_udTotalTo500 = 0.0;
    float m_udTotalToTarget = 0.0;


    bool m_udReached500 = false;

    // Флаги разрешений
    bool m_starLinkDetected = false;
    bool m_reportDetected = false;
    bool m_rdPrepared = false;
    bool m_rdReady = false;
    bool m_rdStarted = false;
    bool m_rpStart = false;
    bool m_rdHandover = false;
    bool m_cameraEnabled = false;
    bool m_targetDetected = false;
    bool m_targetLocked = false;
    bool m_udPrepared = false;
    bool m_udReady = false;
    bool m_udStarted = false;
    bool m_rpStartUP = false;
    bool m_correctCY = false;
    bool m_targetDestroyed = false;
    bool m_returnCommanded = false;
    bool m_rdReturned = false;
};

#endif // SIMULATION_ENGINE_H
