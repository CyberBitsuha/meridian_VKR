#include "model_lib.h"
#include "simulation_engine.h"
#include <iostream>
#include <QDebug>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <QTimer>

SimulationEngine::SimulationEngine(DataManager& dataManager, QObject *parent)
    : QObject(parent)
    , m_dataManager(dataManager)
    , m_simulationTime(0.0)
    , m_checkTime(0.0)
    , m_checkTime2(0.0)
    , m_udTime(0.0)
    , m_udTotalTime(0.0)
    , m_starLinkDetected(false)
    , m_reportDetected(false)
    , m_rdPrepared(false)
    , m_rdReady(false)
    , m_rdStarted(false)
    , m_rpStart(false)
    , m_rdHandover(false)
    , m_cameraEnabled(false)
    , m_targetDetected(false)
    , m_targetLocked(false)
    , m_udPrepared(false)
    , m_udReady(false)
    , m_udStarted(false)
    , m_correctCY(false)
    , m_targetDestroyed(false)
    , m_returnCommanded(false)
    , m_rdReturned(false)
    , m_rpStartUP(false)

{
    m_timer.setInterval(1000); // 100 mс
    connect(&m_timer, &QTimer::timeout, this, &SimulationEngine::updateTime);

    timer_check.setInterval(1000); // 100 mс
    connect(&timer_check, &QTimer::timeout, this, &SimulationEngine::checkDistanceTPP);

    timer_check2.setInterval(1000); // 100 mс
    connect(&timer_check2, &QTimer::timeout, this, &SimulationEngine::checkDistanceTbarr);

    timer_ud.setInterval(1000); // 100 мс (или чаще, если нужно точнее)

    connect(&timer_ud, &QTimer::timeout, this, &SimulationEngine::updateUDGuidance);

    timer_return_tpp2.setInterval(1000);
    connect(&timer_return_tpp2, &QTimer::timeout,
            this, &SimulationEngine::checkReturnToTPP2);

    timer_return_nk.setInterval(1000);
    connect(&timer_return_nk, &QTimer::timeout,
            this, &SimulationEngine::checkReturnToNK);
}

const float PI = 3.14159265358979323846;

void SimulationEngine::logToConsole(const QString& message)
{
    emit logMessage(message);

    qDebug() << message;
}


// 1. Обнаружение излучения StarLink
void SimulationEngine::detectStarLink(float bearing) {
    if (m_starLinkDetected) return;
    m_starLinkDetected = true;
    resetSimulationTime();
    m_dataManager.UpdateBEKPState(1);
    m_dataManager.SetBEKPBearing(bearing);

    startSimulationTime();

    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ =========================

    logToConsole("=== Сигнал обнаружен ===");
    logToConsole(QString("Пеленг: %1°").arg(bearing));
    logToConsole(QString("Состояние БЭК-П: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetBEKP().state)));
    logToConsole(QString("Таймер запущен: %1")
                     .arg(m_timer.isActive() ? "true" : "false"));
    logToConsole(QString("Флаг StarLinkDetected: %1")
                     .arg(m_starLinkDetected ? "true" : "false"));
    logToConsole("========================================");

    //===========================================================================

}


// 2. Доклад КБЧ об обнаружении сигнала.
void SimulationEngine::reportStarLinkDetected() {
    if (!m_starLinkDetected) {
        std::cout << "Ошибка: сначала обнаружьте StarLink\n";
        return;
    }
    if (m_reportDetected) return;
    m_reportDetected = true;

    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ =========================

    logToConsole("=== Доклад отправлен ===");
    logToConsole(QString("Флаг m_reportDetected: %1")
                     .arg(m_reportDetected ? "true" : "false"));
    logToConsole("========================================");

    //===========================================================================

}


// 3. Команда КК на подготовку РД
void SimulationEngine::commandPrepareRD() {
    if (!m_reportDetected) {
        std::cout << "Ошибка: сначала доложите о StarLink\n";
        return;
    }
    if (m_rdPrepared) return;
    m_rdPrepared = true;

    m_dataManager.UpdateRDState(1);


    emit processStageChanged(
        LocalData::StageModulation::PreparingForTheLaunchPD,
        LocalData::StatusModulation::InProgress);;

    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ =========================

    logToConsole("=== Подготовить РД ===");
    logToConsole(QString("Флаг rdPrepared: %1")
                     .arg(m_rdPrepared ? "true" : "false"));
    logToConsole("========================================");

    //===========================================================================
}

// 4. Доклад РП о готовности РД
void SimulationEngine::reportRDReady() {
    if (!m_rdPrepared) {
        std::cout << "Ошибка: сначала отдайте команду на подготовку РД\n";
        return;
    }
    if (m_rdReady) return;
    m_rdReady = true;

    emit processStageChanged(
        LocalData::StageModulation::PreparingForTheLaunchPD,
        LocalData::StatusModulation::InProgress);



    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ ========================= // ДО КНОПКИ ЕСТЬ ПОЛЕ "РАСЧЕТ ТПП", СДЕЛАТЬ НА ЭТОМ ЭТАПЕ ПРОГРЕСС БАР НА 2 СЕКУНДЫ И СКИПНУТЬ.

    logToConsole("=== Доклад о готовности РД ===");
    logToConsole(QString("Состояние РД: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetRD().state)));
    logToConsole(QString("Флаг m_rdReady: %1")
                     .arg(m_rdReady ? "true" : "false"));
    logToConsole("========================================");


    //===========================================================================
}

// 5. Команда КК на старт РД
void SimulationEngine::commandStartRD() {
    if (!m_rdReady) {
        std::cout << "Ошибка: РД ещё не готов\n";
        return;
    }
    if (m_rdStarted) return;
    m_rdStarted = true;
    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ =========================

    logToConsole("=== Команда на старт РД ===");
    logToConsole(QString("Флаг m_rdStarted: %1")
                     .arg(m_rdStarted ? "true" : "false"));
    logToConsole("========================================");

    //===========================================================================
}

// 6. РП запускает РД
void SimulationEngine::RPStartRD(){
    if (!m_rdStarted) {
        std::cout << "Ждем команду КК\n";
        return;
    }
    if (m_rpStart) return;
    m_rpStart = true;

    const NK& nk = m_dataManager.GetNK();
    const TPP& tpp = m_dataManager.GetTPP();

    m_dataManager.CreateRD(
        static_cast<int8_t>(LocalData::StateRD::GoToTPP1),
        nk.x,
        nk.y,
        100.0f);

    // курс уже должен быть рассчитан ранее
    // либо можешь установить вручную:
    // m_dataManager.UpdateRDCourse(...);

    emit processStageChanged(
        LocalData::StageModulation::LaunchPD,
        LocalData::StatusModulation::InProgress);

    m_dataManager.UpdateRDState(2);
    calculateTransferPoint();
    float RDcourse = m_dataManager.GetRD().course;

    m_checkTime = 0.0;

    if (!timer_check.isActive()){
        timer_check.start();
    }

    emit processStageChanged(
        LocalData::StageModulation::LaunchPD,
        LocalData::StatusModulation::InProgress);

    float tppBearing =
        CalculateBearing(
            nk.x,
            nk.y,
            tpp.x,
            tpp.y);

    m_dataManager.UpdateTPPBearing(tppBearing);

    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ =========================

    logToConsole("=== Запуск РД ===");
    logToConsole(QString("Состояние РД: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetRD().state)));
    logToConsole(QString("Курс дрона на ТПП: %1").arg(RDcourse));
    logToConsole(QString("Флаг m_rpStart: %1")
                     .arg(m_rpStart ? "true" : "false"));
    logToConsole("========================================");

    //===========================================================================

}

//Передача РД под управление О-УБПЛА
/*Здесь важный блок. Вывод рд в тпп, О-УБПЛА(2 секунды), расчет Тб(2 секунды),
 * вывод рд в тпп. Нужно связать эти поля правильно, точнее вывод в тпп и тб
 * чтобы по прошествию времени поле переключалось дальше
 *
 *
 */
void SimulationEngine::handoverRDToOperator() {                        //НЕАКТИВНОЕ ПОЛЕ
    if (!m_rdStarted) {
        std::cout << "Ошибка: РД не стартовал\n";
        return;
    }
    if (m_rdHandover) return;
    m_rdHandover = true;
    m_checkTime = 0.0;
    if (timer_check.isActive()) {
        timer_check.stop();
    }
    emit processStageChanged(
        LocalData::StageModulation::PDFightToTB,
        LocalData::StatusModulation::InProgress);
    calculatePatrolPoint();
    m_dataManager.UpdateRDState(
        static_cast<int8_t>(LocalData::StateRD::GoToTB));
    float RDcourse = m_dataManager.GetRD().course;

    logToConsole("=== Вывод РД в Тб ===");
    logToConsole(QString("Состояние РД: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetRD().state)));
    logToConsole(QString("Пеленг РД на Тб: %1").arg(RDcourse));
    logToConsole(QString("Флаг m_rdHandover: %1")
                     .arg(m_rdHandover ? "true" : "false"));
    logToConsole("========================================");
}


// 12. Включение видеокамеры
void SimulationEngine::enableCamera() {
    int8_t state = static_cast<int8_t>(m_dataManager.GetRD().state);
    if (!m_rdHandover) {
        std::cout << "Ошибка: РД ещё не передан оператору\n";
        return;
    }

    emit processStageChanged(
        LocalData::StageModulation::FindBEKP,
        LocalData::StatusModulation::InProgress);

    if ( m_cameraEnabled) return; // возможно эта проверка не нужна
    m_cameraEnabled = true;
    m_dataManager.UpdateRDVideoState(1); // камера включена

    m_dataManager.UpdateBEKPDetected(true); //УБРАААААААААААААТЬ

    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ =========================

    logToConsole("=== Камера включена ===");
    logToConsole(QString("Состояние камеры: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetRD().vVideo))); //НЕТ ОБРАБОТКИ ФЛАГА
    logToConsole(QString("Флаг m_cameraEnabled: %1")
                     .arg(m_cameraEnabled ? "true" : "false"));
    logToConsole("========================================");

    //===========================================================================
}

// 13. Визуальное обнаружение БЭК-П
void SimulationEngine::detectTargetVisual() {
    if (!m_cameraEnabled) {
        std::cout << "Ошибка: камера не включена\n";
        return;
    }
    if (m_dataManager.GetBEKP().hasBeenDetected)
    {
        m_targetDetected = true;
    }



    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ ======================

    logToConsole("=== Визуальное обнаружение цели ===");
    logToConsole(QString("Состояние БЭК-П: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetBEKP().state)));
    logToConsole(QString("Флаг m_targetDetected: %1")
                     .arg(m_targetDetected ? "true" : "false"));
    logToConsole(QString("Флаг обнаружения бэк-п: %1")
                     .arg( m_dataManager.GetBEKP().hasBeenDetected ? "true" : "false"));

    logToConsole("==================================    ======");

}


// 14. Захват цели на сопровождение
void SimulationEngine::lockTarget() {
    if (!m_targetDetected) {
        return;
    }
    if (m_targetLocked) return;
    m_targetLocked = true;

    m_dataManager.UpdateRDVideoState(2);
    m_dataManager.UpdateRDState(
        static_cast<int8_t>(LocalData::StateRD::HoldPosition));
    emit rdDataChanged();

    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ =====================

    logToConsole("=== Цель захвачена на сопровождение ===");
    logToConsole(QString("Состояние камеры: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetRD().vVideo)));
    logToConsole(QString("Состояние РД: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetRD().state)));
    logToConsole(QString("Флаг m_targetLocked: %1")
                     .arg(m_targetLocked ? "true" : "false"));
    logToConsole("========================================");
}

// 15. Команда КК на подготовку УД
void SimulationEngine::commandPrepareUD() {
    if (!m_targetLocked) {
        return;
    }
    if (m_udPrepared) return;
    m_udPrepared = true;

    emit processStageChanged(
        LocalData::StageModulation::PreparingForTheLaunchUD,
        LocalData::StatusModulation::InProgress);


    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ ======================

    logToConsole("=== Подготовить УД ===");
    logToConsole(QString("Флаг m_udPrepared: %1")
                     .arg(m_udPrepared ? "true" : "false"));
    logToConsole("========================================");

    //===========================================================================
}

// 16. Доклад РП о готовности УД
void SimulationEngine::reportUDReady() {
    if (!m_udPrepared) {
        std::cout << "Ошибка: сначала отдайте команду на подготовку УД\n";
        return;
    }
    if (m_udReady) return;
    m_udReady = true;
    m_dataManager.UpdateUDState(1);
    emit udDataChanged();
    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ ======================

    logToConsole("=== Доклад о готовности УД ===");
    logToConsole(QString("Состояние УД: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetUD().state)));
    logToConsole(QString("Флаг m_udReady: %1")
                     .arg(m_udReady ? "true" : "false"));
    logToConsole("========================================");

    //===========================================================================
}

// 17. Команда КК на старт УД
void SimulationEngine::commandStartUD() {
    if (!m_udReady) {
        std::cout << "Ошибка: УД не готов\n";
        return;
    }
    if (m_udStarted) return;
    m_udStarted = true;
    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ ======================

    logToConsole("=== Команда на старт УД ===");
    logToConsole(QString("Флаг m_udStarted: %1")
                     .arg(m_udStarted ? "true" : "false"));
    logToConsole("========================================");

    //===========================================================================
}
// 18. РП поднимает УД
void SimulationEngine::RPStartUD() {
    if (!m_udStarted) {
        std::cout << "Ждем команду КК\n";
        return;
    }

    if (m_rpStartUP) return;
    m_rpStartUP = true;

    // Обновляем статусы (если нужно для других частей программы)
    m_dataManager.UpdateUDState(2);
    emit udDataChanged();

    const NK& nk = m_dataManager.GetNK();

    m_dataManager.UpdateUDPosition(
        nk.x,
        nk.y);

    m_udTotalTo500 = 10.0;    // заглушка какого-то фига не заглушечная, разобраться с этим моментом
    m_udTotalToTarget = 10.0; //

    // Сбрасываем счетчики
    m_udTime = 0.0;
    m_udTimeToTarget = 0.0;
    m_udReached500 = false; //убрать отсюда куда-нибудь в нормальное место

    // Запускаем таймер полета (обычно он настроен на 100-500 мс)
    if (!timer_ud.isActive()){
        timer_ud.start();
    }

    emit processStageChanged(
        LocalData::StageModulation::UDLaunchAndFlight,
        LocalData::StatusModulation::InProgress);

    logToConsole("=== Запуск УД ===");
    logToConsole(QString("Состояние УД: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetUD().state)));
    logToConsole("========================================");
}

// 20. Дрон достиг 500м от цели
void SimulationEngine::correctCY(){
    if (!m_rpStartUP) {
        std::cout << "Ждем команду КК\n";
        return;
    }
    if (m_correctCY) return;
    m_correctCY = true;

    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ ======================

    logToConsole("=== Доклад КБЧ об уничтожении ===");
    logToConsole("Цель уничтожена");
    logToConsole("========================================");

    //===========================================================================

}
// 21
void SimulationEngine::reportTargetDestroyed(){
    if (!m_correctCY) {
        return;
    }
    if (m_targetDestroyed) return;
    m_targetDestroyed = true;

    logToConsole("=== Команда на возвращение РД ===");
    logToConsole(QString("Состояние БЭК-П: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetBEKP().state)));
    logToConsole(QString("Флаг m_BEKPdestroy: %1")
                     .arg(m_targetDestroyed ? "true" : "false"));
    logToConsole("========================================");
}

// 23. Команда КК о возвращении РД на НК (кнопка 23, индекс 22), не выводится
void SimulationEngine::commandReturnRD(){
    if (!m_targetDestroyed) {
        qDebug() << "Ошибка 23: Флаг m_targetDestroyed = false (Цель еще не уничтожена!)";
        return;
    }
    if (m_returnCommanded) return;
    m_returnCommanded = true;
    calculateReturnTPP();

    m_dataManager.UpdateRDState(
        static_cast<int8_t>(LocalData::StateRD::GoToTPP2));

    float RDcourse = m_dataManager.GetRD().course;


    emit processStageChanged(
        LocalData::StageModulation::BoardingPD,
        LocalData::StatusModulation::InProgress);

    startTPP2Timer();


    logToConsole("=== Команда возврата РД ===");
    logToConsole(QString("Состояние РД: %1")
                     .arg(static_cast<int8_t>(m_dataManager.GetRD().state)));
    logToConsole(QString("Курс РД: %1").arg(RDcourse));
    logToConsole(QString("Флаг m_returnCommanded: %1")
                     .arg(m_returnCommanded ? "true" : "false"));
    logToConsole("========================================");
}


// 25. РД прибыл на НК,не выводится
void SimulationEngine::reportRDReturned() {
    if (!m_returnCommanded) {
        std::cout << "Ошибка: команда на возврат не отдана\n";
        return;
    }
    if (m_rdReturned) return;
    m_rdReturned = true;
    m_dataManager.UpdateRDState(7); // РД на борту
    stopSimulationTime();
    float totalTime = getSimulationTime();

    // ========================= ПРОВЕРКА КНОПКИ В КОНСОЛЬ ======================

    logToConsole("=== РД прибыл на НК ===");
    logToConsole(QString("Флаг m_returnRD: %1")
                     .arg(m_returnCommanded ? "true" : "false"));
    logToConsole(QString("КОНЕЦ СИМУЛЯЦИИ: %1 сек")
                     .arg(totalTime));
    logToConsole("========================================");

    //===========================================================================

}

// Сброс всех флагов
void SimulationEngine::reset() {
    m_starLinkDetected = false;
    m_rdPrepared = false;
    m_rdReady = false;
    m_rdStarted = false;
    m_rpStart = false;
    m_rdHandover = false;
    m_cameraEnabled = false;
    m_targetDetected = false;
    m_targetLocked = false;
    m_udPrepared = false;
    m_udReady = false;
    m_udStarted = false;
    m_targetDestroyed = false;
    m_returnCommanded = false;
    m_rdReturned = false;

    // Сброс состояний в DataManager
    m_dataManager.UpdateBEKPState(0);
    m_dataManager.UpdateRDState(0);
    m_dataManager.UpdateUDState(0);
    m_dataManager.UpdateRDVideoState(0);
    logToConsole("=== Сброс симуляции ===");
    logToConsole("Все флаги сброшены");
}

bool SimulationEngine::isStarLinkDetected() const { return m_starLinkDetected; }
bool SimulationEngine::isRDPrepared() const { return m_rdPrepared; }
bool SimulationEngine::isRDReady() const { return m_rdReady; }
bool SimulationEngine::isRDStarted() const { return m_rdStarted; }
bool SimulationEngine::isRPStartRD() const { return m_rpStart;}
bool SimulationEngine::isRDHandover() const { return m_rdHandover; }
bool SimulationEngine::isCameraEnabled() const { return m_cameraEnabled; }
bool SimulationEngine::isTargetDetected() const { return m_targetDetected; }
bool SimulationEngine::isTargetLocked() const { return m_targetLocked; }
bool SimulationEngine::isUDPrepared() const { return m_udPrepared; }
bool SimulationEngine::isUDReady() const { return m_udReady; }
bool SimulationEngine::isUDStarted() const { return m_udStarted; }
bool SimulationEngine::isRPStartUD() const { return m_rpStartUP; }
bool SimulationEngine::isTargetDestroyed() const { return m_targetDestroyed; }
bool SimulationEngine::isReturnCommanded() const { return m_returnCommanded; }
bool SimulationEngine::isRDReturned() const { return m_rdReturned; }

// Расчётные функции

//ТПП
void SimulationEngine::calculateTransferPoint() {
    /* Что делается в процессе прихода к тпп?
     * Считаем точку ТПП: курсовой угол -> пеленг на цель->
     * -> глобальные координаты до тпп -> через функции calculateDistance и calculateTime
     * находим дистанцию и время до тпп -> записываем.
     * После этого будет вызываться функция checkDistance, которая будет считать
     * дистанцию до тех пор, пока дистанция не станет <=50
     *
     */
    const NK& nk = m_dataManager.GetNK();
    const BEKP& bekp = m_dataManager.GetBEKP();
    const RD& rd = m_dataManager.GetRD();
    const TPP& tpp = m_dataManager.GetTPP();

    float course = nk.course;
    float startP = bekp.bearing;
    float time;
    float BearingTPP;

    if (startP - course >= 0.0) {
        float RightRelativeBearing = startP - course;
        if (RightRelativeBearing <= 90.0)
            BearingTPP = RightRelativeBearing + 30.0;
        else
            BearingTPP = RightRelativeBearing - 30.0;
    } else {
        float LeftRelativeBearing = startP - course;
        if (LeftRelativeBearing >= -90.0)
            BearingTPP = LeftRelativeBearing - 30.0;
        else
            BearingTPP = LeftRelativeBearing + 30.0;
    }

    while (BearingTPP < 0) BearingTPP += 360.0;
    while (BearingTPP >= 360.0) BearingTPP -= 360.0;


    float distance = 1000.0;

    float tpp_x, tpp_y;
    MathUtils::POLtoCART(BearingTPP, distance, tpp_x, tpp_y);
    float global_x, global_y;
    MathUtils::LKStoMKS(tpp_x, tpp_y, nk.x, nk.y, global_x, global_y);

    m_dataManager.SetTPP(global_x, global_y);
    m_dataManager.UpdateRDCourse(BearingTPP);

    distance = calculateDistance(rd.x, rd.y, tpp.x, tpp.y);
    m_dataManager.SetTPPDistance(distance);
    time = calculateTime(distance, rd.speed);
    m_dataManager.SetTPPTime(time);

    if (time <= 0.0) {
        time = 10.0; // заглушка
        m_dataManager.SetTPPTime(time);
    }
    emit tppTimeCalculate(time);

}

// Подсчет дистанции до объекта (до тб, до тпп, до нк)
float SimulationEngine::calculateDistance(float x_dron, float y_dron, float x_T, float y_T) {

    float dx = x_T - x_dron;
    float dy = y_T - y_dron;

    float distance = sqrt(dx*dx + dy*dy);

    return distance;
}
/* Подсчет дистанции до объекта (до тб, до тпп, до нк)
 * Данное время потом будет выводиться в интерфейс в виде progress bar
 */
float SimulationEngine::calculateTime(float distance, float speed){
    if (speed <= 0.0)
        return 10.0;

    return distance / speed;
}

void SimulationEngine::calculateReturnTPP()
{
    const NK& nk = m_dataManager.GetNK();
    const RD& rd = m_dataManager.GetRD();
    const TPP& tpp = m_dataManager.GetTPP();

    // берем СОХРАНЕННЫЙ старый пеленг ТПП1
    float bearing = tpp.bearing;

    // дистанция ТПП от НК всегда 1000м
    float distance = 1000.0f;

    // локальные координаты
    float local_x;
    float local_y;

    MathUtils::POLtoCART(
        bearing,
        distance,
        local_x,
        local_y);

    // переводим в глобальные
    float global_x;
    float global_y;

    MathUtils::LKStoMKS(
        local_x,
        local_y,
        nk.x,
        nk.y,
        global_x,
        global_y);

    // обновляем ТПП (это уже ТПП2)
    m_dataManager.SetTPP(
        global_x,
        global_y);

    // курс РД на ТПП2
    float course =
        CalculateBearing(
            rd.x,
            rd.y,
            global_x,
            global_y);

    m_dataManager.UpdateRDCourse(course);

    // дистанция
    float dist =
        calculateDistance(
            rd.x,
            rd.y,
            global_x,
            global_y);

    m_dataManager.SetTPPDistance(dist);

    // время
    float time =
        calculateTime(
            dist,
            rd.speed);

    if (time <= 0.0f)
        time = 10.0f;

    m_dataManager.SetTPPTime(time);
}

void SimulationEngine::calculatePatrolPoint() {
    const NK& nk = m_dataManager.GetNK();
    const BEKP& bekp = m_dataManager.GetBEKP();
    const RD& rd = m_dataManager.GetRD();
    const Tbarr& tb = m_dataManager.GetTbarr();

    // 1. Расчёт угла смещения по борту (α)
    float alphaDeg = bekp.bearing - nk.course;

    // Нормализация в диапазон [-180,180]
    if(alphaDeg > 180.0) alphaDeg -= 360.0;
    if(alphaDeg < -180.0) alphaDeg += 360.0;

    float alphaRad = alphaDeg * PI / 180.0;

    // 2. Длина перпендикуляра (с модулем)
    float L = std::abs(7500.0 * tan(alphaRad));

    // 3. Координаты точки M по пеленгу (7.5 км от корабля)
    float xm, ym;
    MathUtils::POLtoCART(bekp.bearing, 7500.0, xm, ym);

    // 4. Перпендикуляр по борту
    float perpBearing = bekp.bearing + ((alphaDeg > 0) ? 90.0 : -90.0);
    perpBearing = fmod(perpBearing + 360.0, 360.0); // нормализация

    float xo, yo;
    MathUtils::POLtoCART(perpBearing, L, xo, yo);

    // 5. Локальные координаты Тб
    float xt_local = xm + xo;
    float yt_local = ym + yo;

    // 6. Глобальные координаты Тб

    float global_x, global_y;
    MathUtils::LKStoMKS(xt_local, yt_local, nk.x, nk.y, global_x, global_y);
    m_dataManager.SetTbarr(global_x, global_y);
    const Tbarr& updatedTb = m_dataManager.GetTbarr();

    // 7. Пеленг на Тб от РД
    float dx = updatedTb.x - rd.x;
    float dy = updatedTb.y - rd.y;

    float q = atan2(dx, dy) * 180.0 / PI; // от истинного севера
    if(q < 0) q += 360.0;

    // 8. Упреждение (Intercept)
    float betaRad = (nk.course - q) * PI / 180.0;   // угол между курсом НК и линией на Тб
    float sinGamma = (nk.speed / rd.speed) * sin(betaRad);

    // Ограничение, чтобы asin был корректен
    if(std::abs(sinGamma) > 1.0) sinGamma = (sinGamma > 0) ? 1.0 : -1.0;

    float gamma = asin(sinGamma) * 180.0 / PI;

    float finalCourse = q + gamma;

    // 9. Нормализация курса 0-360
    while(finalCourse < 0) finalCourse += 360.0;
    while(finalCourse >= 360.0) finalCourse -= 360.0;

    m_dataManager.UpdateRDCourse(finalCourse);

    float distance =
        calculateDistance(
            rd.x,
            rd.y,
            updatedTb.x,
            updatedTb.y);
    m_dataManager.SetTbarrDistance(distance);
    float time = calculateTime(distance, rd.speed);
    m_dataManager.SetTbarrTime(time);



    if (time <= 0.0) {
        time = 10.0; // заглушка
        m_dataManager.SetTbarrTime(time);
    }

    emit barrTimeCalculate(time);
    m_dataManager.UpdateRDCourse(finalCourse);




}




//---------- ВРЕМЯ

void SimulationEngine::startSimulationTime() {
    if (!m_timer.isActive()) {
        m_timer.start();

    }
}

void SimulationEngine::stopSimulationTime() {
    if (m_timer.isActive()) {
        m_timer.stop();

    }
}

void SimulationEngine::resetSimulationTime() {
    m_simulationTime = 0.0;
    emit timeUpdated(m_simulationTime);

}

void SimulationEngine::updateTime() {
    m_simulationTime += m_timer.interval() / 1000.0;
    emit timeUpdated(m_simulationTime);
}

float SimulationEngine::getSimulationTime() const {
    return m_simulationTime;
}

float SimulationEngine::getCheckTime() const {
    return m_checkTime;
}


void SimulationEngine::startTPP2Timer() {
    m_returnTime1 = 0.0;
    timer_return_tpp2.start(100); // 100 мс для плавного вывода в UI
}

void SimulationEngine::startReturnNKTimer() {
    m_returnTime2 = 0.0;
    timer_return_nk.start(100); // 100 мс для плавного вывода в UI
}

void SimulationEngine::pauseTimers()
{
    // Запоминаем состояние таймеров
    m_timerWasActive = m_timer.isActive();

    m_checkWasActive = timer_check.isActive();

    m_check2WasActive = timer_check2.isActive();

    m_udWasActive = timer_ud.isActive();

    m_returnTPP2WasActive =
        timer_return_tpp2.isActive();

    m_returnNKWasActive =
        timer_return_nk.isActive();

    // Останавливаем всё
    m_timer.stop();

    timer_check.stop();

    timer_check2.stop();

    timer_ud.stop();

    timer_return_tpp2.stop();

    timer_return_nk.stop();

    logToConsole(
        "=== Таймеры симуляции остановлены ===");
}
void SimulationEngine::resumeTimers()
{
    // Общий таймер
    if (m_timerWasActive)
    {
        m_timer.start();
    }

    // Таймер вывода РД в ТПП
    if (m_checkWasActive)
    {
        timer_check.start();
    }

    // Таймер барражирования
    if (m_check2WasActive)
    {
        timer_check2.start();
    }

    // Таймер УД
    if (m_udWasActive)
    {
        timer_ud.start();
    }

    // Возврат в ТПП2
    if (m_returnTPP2WasActive)
    {
        timer_return_tpp2.start();
    }

    // Возврат на НК
    if (m_returnNKWasActive)
    {
        timer_return_nk.start();
    }

    logToConsole(
        "=== Таймеры симуляции восстановлены ===");
}



void SimulationEngine::checkDistanceTPP(){
    const NK& nk = m_dataManager.GetNK();
    const RD& rd = m_dataManager.GetRD();
    const TPP& tpp = m_dataManager.GetTPP();

    m_checkTime  += timer_check.interval()/1000.0;
    emit tppProgress(m_checkTime, tpp.time);

    if (rd.speed <= 0.0 && m_checkTime >= tpp.time)
    {
        timer_check.stop();

        m_dataManager.UpdateRDPosition(
            tpp.x,
            tpp.y);

        m_dataManager.UpdateRDState(4);

        emit reachedTPP();

        QTimer::singleShot(2000, this, [this]()
                           {
                               handoverRDToOperator();
                               calculatePatrolPoint();
                               startTbarrTracking();
                           });

        return;
    }

    float distance =
        calculateDistance(
            rd.x,
            rd.y,
            tpp.x,
            tpp.y);

    if (distance <= 50.0)
    {
        timer_check.stop();

        m_dataManager.UpdateRDPosition(
            tpp.x,
            tpp.y);

        m_dataManager.UpdateRDState(4);

        m_dataManager.UpdateRDCourse(
            MathUtils::RadToDeg(std::atan2(tpp.x - rd.x, tpp.y - rd.y))
            );

        emit reachedTPP();

        QTimer::singleShot(2000, this, [this]()
                           {
                               handoverRDToOperator();
                               calculatePatrolPoint();
                               startTbarrTracking();
                           });

        return;
    }

    float dx = tpp.x - rd.x;
    float dy = tpp.y - rd.y;

    float targetCourse = MathUtils::RadToDeg(std::atan2(dx, dy));
    if (targetCourse < 0)
        targetCourse += 360.0f;

    float currentCourse = rd.course;

    // --- НОРМАЛИЗАЦИЯ РАЗНИЦЫ ---
    float delta = targetCourse - currentCourse;

    while (delta > 180.0f) delta -= 360.0f;
    while (delta < -180.0f) delta += 360.0f;

    // --- ОГРАНИЧЕНИЕ ПОВОРОТА ---
    float maxTurnRate = 5.0f; // град/сек (подбирается)
    float dt = timer_check.interval() / 1000.0f;
    float maxStep = maxTurnRate * dt;

    if (delta > maxStep) delta = maxStep;
    if (delta < -maxStep) delta = -maxStep;

    float newCourse = currentCourse + delta;

    // --- НОРМАЛИЗАЦИЯ КУРСА ---
    while (newCourse < 0) newCourse += 360.0f;
    while (newCourse >= 360.0f) newCourse -= 360.0f;

    m_dataManager.UpdateRDCourse(newCourse);

    emit rdDataChanged();
    qDebug() << "TPP COURSE UPDATE:" << newCourse;
}

void SimulationEngine::checkDistanceTbarr()
{
    const RD& rd = m_dataManager.GetRD();
    const Tbarr& tb = m_dataManager.GetTbarr();
    const NK& nk = m_dataManager.GetNK();

    float distance = calculateDistance(rd.x, rd.y, tb.x, tb.y);

    // Определяем условия завершения:
    // 1. Успешное прибытие по дистанции
    bool reachedByDistance = (distance <= 50.0f);

    // 2. Срабатывание заглушки (скорость упала, но мы дождались нужного времени)
    bool reachedByStub = (rd.speed <= 0.0f && m_checkTime2 >= tb.time);

    // Если ни одно из условий окончания не выполнено, мы всё еще в пути
    if (!reachedByDistance && !reachedByStub)
    {
        // ================== БЛОК В ПУТИ ==================
        float dx = tb.x - rd.x;
        float dy = tb.y - rd.y;

        float targetCourse = MathUtils::RadToDeg(std::atan2(dx, dy));
        if (targetCourse < 0) targetCourse += 360.0f;

        float delta = targetCourse - rd.course;

        while (delta > 180.0f) delta -= 360.0f;
        while (delta < -180.0f) delta += 360.0f;

        float maxTurnRate = 5.0f; // град/сек
        float dt = timer_check2.interval() / 1000.0f;
        float maxStep = maxTurnRate * dt;

        if (delta > maxStep) delta = maxStep;
        if (delta < -maxStep) delta = -maxStep;

        float newCourse = rd.course + delta;

        while (newCourse < 0) newCourse += 360.0f;
        while (newCourse >= 360.0f) newCourse -= 360.0f;

        // Применяем новый курс и тикаем таймер
        m_dataManager.UpdateRDCourse(newCourse);
        m_checkTime2 += dt;

        // Отправляем прогресс
        emit barrProgress(m_checkTime2, tb.time);
        emit rdDataChanged();
    }
    else
    {
        // ================== БЛОК ОКОНЧАНИЯ ==================
        timer_check2.stop();

        // 1. Применяем параметры прибытия
        m_dataManager.UpdateRDPosition(tb.x, tb.y);
        m_dataManager.UpdateRDCourse(nk.course);
        m_dataManager.UpdateRDSpeed(nk.speed);
        m_dataManager.UpdateRDState(static_cast<int8_t>(LocalData::StateRD::InTB));

        // 2. Единожды оповещаем систему (баг исключен)
        emit rdDataChanged();

        // 3. Выбираем стадию: если сработала заглушка -> FindBEKP, если долетели сами -> PDFightToTB
        auto nextStage = reachedByStub
                             ? LocalData::StageModulation::FindBEKP
                             : LocalData::StageModulation::PDFightToTB;

        emit processStageChanged(nextStage, LocalData::StatusModulation::InProgress);
        emit reachedTbarr();
    }
}

void SimulationEngine::startTbarrTracking()
{
    m_checkTime2 = 0.0;

    if (!timer_check2.isActive()) {
        timer_check2.start();
    }
}

//Дистанция и пеленг относительно РД
void SimulationEngine::calculateTargetFromRD() {
    const RD& rd = m_dataManager.GetRD();
    const BEKP& bekp = m_dataManager.GetBEKP();

    float dx = bekp.x - rd.x;
    float dy = bekp.y - rd.y;

    float distance = sqrt(dx * dx + dy * dy);

    float bearing = atan2(dx, dy) * 180.0 / PI;
    if (bearing < 0) bearing += 360.0;

    float relativeBearing = bearing - rd.course;

    while (relativeBearing < 0) relativeBearing += 360.0;
    while (relativeBearing >= 360.0) relativeBearing -= 360.0;

    m_dataManager.SetBEKPDistance(distance);
    m_dataManager.SetBEKPBearing(relativeBearing);
}
// Перевод пеленга и дистанции для УД
void SimulationEngine::calculateTargetFromNK()
{
    const RD& rd = m_dataManager.GetRD();
    const BEKP& bekp = m_dataManager.GetBEKP();
    const UD& ud = m_dataManager.GetUD();

    // -------------------------------------------------
    // Цель относительно РД
    // -------------------------------------------------

    float distance = bekp.distance;
    float relativeBearingRD = bekp.bearing;

    // -------------------------------------------------
    // Абсолютный пеленг цели
    // -------------------------------------------------

    float globalBearing =
        rd.course + relativeBearingRD;

    while (globalBearing < 0)
        globalBearing += 360.0f;

    while (globalBearing >= 360.0f)
        globalBearing -= 360.0f;

    // -------------------------------------------------
    // Координаты цели
    // -------------------------------------------------

    float dx, dy;

    MathUtils::POLtoCART(
        globalBearing,
        distance,
        dx,
        dy);

    float target_x = rd.x + dx;
    float target_y = rd.y + dy;

    // -------------------------------------------------
    // Вектор УД -> цель
    // -------------------------------------------------

    float dxUD = target_x - ud.x;
    float dyUD = target_y - ud.y;

    // -------------------------------------------------
    // Дистанция УД -> цель
    // -------------------------------------------------

    float distanceUD =
        std::sqrt(dxUD * dxUD + dyUD * dyUD);

    m_distanceToTarget = distanceUD;

    // -------------------------------------------------
    // Абсолютный курс УД
    // -------------------------------------------------

    float bearingUD =
        atan2(dxUD, dyUD) * 180.0f / PI;

    if (bearingUD < 0)
        bearingUD += 360.0f;

    // -------------------------------------------------
    // Обновляем данные УД
    // -------------------------------------------------

    m_dataManager.UpdateUDDistance(distanceUD);

    m_dataManager.UpdateUDCourse(bearingUD);
}

// функция для постоянного обновления пеленга и времени
void SimulationEngine::updateUDGuidance()
{
    const BEKP& bekp = m_dataManager.GetBEKP();

    if (!m_udStarted || m_targetDestroyed)
        return;

    // -------------------------------------------------
    // Постоянный пересчет курса
    // -------------------------------------------------

    calculateTargetFromNK();

    emit udDataChanged();

    // -------------------------------------------------
    // deltaTime таймера
    // -------------------------------------------------

    float deltaTime =
        timer_ud.interval() / 1000.0f;

    // -------------------------------------------------
    // Текущий УД
    // -------------------------------------------------

    const UD& ud = m_dataManager.GetUD();

    // =================================================
    // ЭТАП 18
    // Полет до рубежа 500м
    // =================================================

    if (!m_udReached500)
    {
        // =============================================
        // РЕЖИМ ЗАГЛУШКИ
        // Если скорость еще не подключена
        // =============================================

        if (ud.speed <= 0.0f)
        {
            m_udTime += deltaTime;

            emit udProgressTo500(
                m_udTime,
                m_udTotalTo500);

            if (m_udTime >= m_udTotalTo500)
            {
                m_udTime = m_udTotalTo500;

                m_udReached500 = true;

                m_dataManager.UpdateUDState(3);
                emit udDataChanged();

                emit reached500m();

                logToConsole(
                    "УД достиг рубежа 500м");
            }
        }

        // =============================================
        // РЕАЛЬНЫЙ РЕЖИМ
        // Работа по дистанции
        // =============================================

        else
        {
            // progress bar оставляем
            // чтобы UI не сломался

            m_udTime += deltaTime;

            emit udProgressTo500(
                m_udTime,
                m_udTotalTo500);

            // -----------------------------------------
            // Достигли 500м
            // -----------------------------------------

            if (m_distanceToTarget <= 500.0)
            {
                m_udReached500 = true;

                m_dataManager.UpdateUDState(3);
                emit udDataChanged();

                emit reached500m();
            }
        }

        return;
    }

    // =================================================
    // ЭТАП 20
    // Полет до цели
    // =================================================

    // =============================================
    // РЕЖИМ ЗАГЛУШКИ
    // =============================================

    if (ud.speed <= 0.0f)
    {
        m_udTimeToTarget += deltaTime;

        emit udProgressToTarget(
            m_udTimeToTarget,
            m_udTotalToTarget);

        if (m_udTimeToTarget >= m_udTotalToTarget)
        {
            m_udTimeToTarget =
                m_udTotalToTarget;

            m_dataManager.UpdateUDPosition(
                bekp.x,
                bekp.y);

            m_dataManager.UpdateUDState(4);
            m_dataManager.UpdateBEKPState(static_cast<int8_t>(LocalData::State::Destruction));
            emit processStageChanged(
                LocalData::StageModulation::DestructionBEKP,
                LocalData::StatusModulation::InProgress);
            emit bekpDataChanged();

            emit udDataChanged();


            reportTargetDestroyed();

            timer_ud.stop();

            emit targetDestroyedSignal();

            logToConsole(
                "БЭК-П уничтожен");
        }
    }

    // =============================================
    // РЕАЛЬНЫЙ РЕЖИМ
    // =============================================

    else
    {
        // progress оставляем для UI

        m_udTimeToTarget += deltaTime;

        emit udProgressToTarget(
            m_udTimeToTarget,
            m_udTotalToTarget);

        // -----------------------------------------
        // Дистанция столкновения
        // -----------------------------------------

        if (m_distanceToTarget <= 50.0)
        {
            reportTargetDestroyed();

            m_dataManager.UpdateUDPosition(
                bekp.x,
                bekp.y);

            m_dataManager.UpdateBEKPState(static_cast<int8_t>(LocalData::State::Destruction));
            emit processStageChanged(
                LocalData::StageModulation::DestructionBEKP,
                LocalData::StatusModulation::InProgress);
            m_dataManager.UpdateUDState(4);

            emit udDataChanged();

            emit bekpDataChanged();

            timer_ud.stop();

            emit targetDestroyedSignal();

            logToConsole(
                "БЭК-П уничтожен");
        }
    }
}
void SimulationEngine::checkReturnToTPP2()
{
    const RD& rd = m_dataManager.GetRD();
    const TPP& tpp = m_dataManager.GetTPP();

    m_returnTime1 +=
        timer_return_tpp2.interval() / 1000.0f;

    emit returnProgressTPP2(
        m_returnTime1,
        tpp.time);

    // =================================================
    // РЕЖИМ ЗАГЛУШКИ
    // =================================================

    if (rd.speed <= 0.0f)
    {
        if (m_returnTime1 >= tpp.time)
        {
            timer_return_tpp2.stop();

            m_dataManager.UpdateRDPosition(
                tpp.x,
                tpp.y);

            emit rdDataChanged();

            emit reachedTPP2();

            const NK& nk = m_dataManager.GetNK();

            float course =
                CalculateBearing(
                    tpp.x,
                    tpp.y,
                    nk.x,
                    nk.y);


            m_dataManager.UpdateRDCourse(course);

            startReturnNKTimer();
        }

        return;
    }

    // =================================================
    // РЕАЛЬНЫЙ РЕЖИМ
    // =================================================

    float distance =
        calculateDistance(
            rd.x,
            rd.y,
            tpp.x,
            tpp.y);

    if (distance <= 50.0f)
    {
        timer_return_tpp2.stop();

        m_dataManager.UpdateRDPosition(
            tpp.x,
            tpp.y);

        emit rdDataChanged();

        emit reachedTPP2();

        const NK& nk = m_dataManager.GetNK();

        float course =
            CalculateBearing(
                tpp.x,
                tpp.y,
                nk.x,
                nk.y);

        m_dataManager.UpdateRDCourse(course);

        startReturnNKTimer();
    }
}

void SimulationEngine::checkReturnToNK()
{
    const RD& rd = m_dataManager.GetRD();
    const NK& nk = m_dataManager.GetNK();

    m_returnTime2 +=
        timer_return_nk.interval() / 1000.0f;

    float distance =
        calculateDistance(
            rd.x,
            rd.y,
            nk.x,
            nk.y);

    float totalTime =
        calculateTime(
            distance,
            rd.speed);

    emit returnProgressNK(
        m_returnTime2,
        totalTime);

    // =================================================
    // РЕЖИМ ЗАГЛУШКИ
    // =================================================

    if (rd.speed <= 0.0f)
    {
        if (m_returnTime2 >= totalTime)
        {
            timer_return_nk.stop();

            m_dataManager.UpdateRDPosition(
                nk.x,
                nk.y);

            emit rdDataChanged();

            emit reachedNK();

            reportRDReturned();
        }

        return;
    }

    // =================================================
    // РЕАЛЬНЫЙ РЕЖИМ
    // =================================================

    if (distance <= 50.0f)
    {
        timer_return_nk.stop();

        m_dataManager.UpdateRDPosition(
            nk.x,
            nk.y);

        emit rdDataChanged();

        emit reachedNK();

        reportRDReturned();
    }
}
float SimulationEngine::CalculateBearing(
    float x1,
    float y1,
    float x2,
    float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;

    float bearing =
        atan2(dx, dy) * 180.0f / PI;

    if (bearing < 0)
        bearing += 360.0f;

    return bearing;
}