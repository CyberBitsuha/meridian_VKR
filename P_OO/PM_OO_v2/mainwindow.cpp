#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "geomath.h"
#include <QHeaderView>
#include <QCoreApplication>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    resize(800, 600);
    map = new MapWidget(this);
    setCentralWidget(map);

    // Слайдер времени
    slider = new QSlider(Qt::Horizontal, map);
    slider->setRange(0, 5); slider->setValue(3); slider->setGeometry(10, 10, 150, 30);
    slider_info = new QLabel("15 мин", map); slider_info->setGeometry(10, 40, 60, 20);
    connect(slider, SIGNAL(valueChanged(int)), this, SLOT(sliderChange()));

    // Слайдер камеры
    camera_slider = new QSlider(Qt::Horizontal, map);
    camera_slider->setRange(0, 360); camera_slider->setGeometry(10, 70, 150, 30);
    connect(camera_slider, SIGNAL(valueChanged(int)), this, SLOT(camera_sliderChange()));

    // Кнопки
    getTarget = new QPushButton("Захват цели", map); getTarget->setGeometry(10, 110, 150, 30);
    connect(getTarget, SIGNAL(clicked()), this, SLOT(getTargetClicked()));

    int btnY = 150;
    QString btnLabels[] = {"К кораблю", "К РД", "К БЭК-П", "К УД", "Сменить вид"};
    const char* btnSlots[] = {SLOT(goToShipClicked()), SLOT(goToRdClicked()), SLOT(goToBekpClicked()), SLOT(goToUdClicked()), SLOT(changeGeoClicked())};

    for(int i=0; i<5; ++i) {
        QPushButton* b = new QPushButton(btnLabels[i], map);
        b->setGeometry(10, btnY + i*40, 150, 30);
        connect(b, SIGNAL(clicked()), this, btnSlots[i]);
    }
    //-----------------------------------------------
    // Лейбл статуса
    m_statusLabel = new QLabel("Не подключен", map);
    m_statusLabel->setGeometry(10, btnY + 5*40 + 10, 150, 30);
    m_statusLabel->setStyleSheet("color: red; font-weight: bold;");

    // Таблица телеметрии П ОБД
    m_telemetryTable = new QTableWidget(5, 5, map);
    m_telemetryTable->setGeometry(220, height() - 180, 560, 170); // Широкая таблица внизу
    m_telemetryTable->setHorizontalHeaderLabels(QStringList() << "Объект" << "X" << "Y" << "Статус" << "Доп. инфо");
    m_telemetryTable->verticalHeader()->hide();
    m_telemetryTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    for(int r = 0; r < 5; ++r) {
        for(int c = 0; c < 5; ++c) {
            m_telemetryTable->setItem(r, c, new QTableWidgetItem(""));
            }
    }

    m_telemetryTable->item(0, 0)->setText("НК");
    m_telemetryTable->item(1, 0)->setText("БЭК-П");
    m_telemetryTable->item(2, 0)->setText("РД");
    m_telemetryTable->item(3, 0)->setText("УД");
    m_telemetryTable->item(4, 0)->setText("Процесс");

    m_client = new NetworkLib::Interface::PM_COD(this);
    setupCallbacks();
    connectToServer();

    //-----------------------------------------------

    // Таблица метео
    table = new QTableWidget(5, 2, map);
    table->setHorizontalHeaderLabels(QStringList() << "Параметр" << "Значение");
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    updateTable();

    // Таймер обновления UI информации
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(onTimerTick()));
    timer->start(50);

    cursor_info = new QLabel(map); cursor_info->setAlignment(Qt::AlignRight);
    scale_info = new QLabel("Масштаб: 1 кл : 1 км", map);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::onTimerTick() {
    QPointF mouseWorld = map->screenToWorld(map->mapFromGlobal(QCursor::pos()));
    QPointF shipPos = map->engine->getShip()->position();

    double dist = GeoMath::getDistance(shipPos, mouseWorld);
    double bear = GeoMath::getBearing(shipPos, mouseWorld, map->engine->getShip()->course());

    cursor_info->setText(QString("X: %1 Y: %2\nD: %3 B: %4").arg(mouseWorld.x(), 0, 'f', 1).arg(mouseWorld.y(), 0, 'f', 1).arg(dist, 0, 'f', 1).arg(bear, 0, 'f', 1));
    cursor_info->setGeometry(width() - 210, 10, 200, 50);
    scale_info->setGeometry(width() - 210, 60, 200, 20);
    table->setGeometry(10, height() - 180, 200, 170);
    m_telemetryTable->setGeometry(220, height() - 180, 560, 170);

    RD_Entity* rd = map->engine->getRD();
    double distToBekp = GeoMath::getDistance(rd->position(), map->engine->getBEKP()->position());
    double relativeBearing = GeoMath::getBearing(rd->position(), map->engine->getBEKP()->position(), rd->cameraAngle + rd->course());

    if (relativeBearing > 180) relativeBearing -= 360;

    double captureZone = rd->viewAngle * 0.10;

    bool canCapture = (distToBekp <= rd->viewRange) && (qAbs(relativeBearing) <= captureZone);

    if (rd->state) {
        getTarget->setEnabled(false);
        camera_slider->setEnabled(false);
    } else {
        camera_slider->setEnabled(true);
        getTarget->setEnabled(canCapture);
    }
}
void MainWindow::sliderChange() {
    map->slider_vector = slider->value();
    QStringList l = (QStringList() << "1 мин" << "5 мин" << "10 мин" << "15 мин" << "30 мин" << "60 мин");
    slider_info->setText(l[slider->value()]);
}

void MainWindow::camera_sliderChange() {
    if(!map->engine->getRD()->state) map->engine->getRD()->cameraAngle = camera_slider->value();
}

//void MainWindow::getTargetClicked() { map->engine->getRD()->state = true; }
void MainWindow::goToShipClicked() { map->cameraPos = map->engine->getShip()->position(); }
void MainWindow::goToRdClicked() { map->cameraPos = map->engine->getRD()->position(); }
void MainWindow::goToBekpClicked() { map->cameraPos = map->engine->getBEKP()->position(); }
void MainWindow::goToUdClicked() { map->cameraPos = map->engine->getUD()->position(); }
void MainWindow::changeGeoClicked() { map->isChangeGeo = !map->isChangeGeo; }


//-----------------------------------------------
void MainWindow::updateTable() {
    QStringList params = (QStringList() << "Скорость ветра" << "Направление" << "Волнение" << "Облачность" << "Видимость");
    double vals[] = {map->meteo.Swind, map->meteo.Cwind, map->meteo.wave, map->meteo.Ccloud, map->meteo.Vrange};
    for(int i=0; i<5; ++i) {
        table->setItem(i, 0, new QTableWidgetItem(params[i]));
        table->setItem(i, 1, new QTableWidgetItem(QString::number(vals[i], 'f', 1)));
        }
}

void MainWindow::onClientConnected()
{
    log("✅ Подключен к серверу!");
    m_statusLabel->setText("🟢 Подключен");
    m_statusLabel->setStyleSheet("color: green;");
    updateUI();
}

void MainWindow::onClientDisconnected()
{
    log("❌ Отключен от сервера");
    m_statusLabel->setText("⚪ Не подключен");
    m_statusLabel->setStyleSheet("color: red;");
    updateUI();
}

void MainWindow::onClientError(const QString& error)
{
    log("Ошибка: " + error);
}

void MainWindow::onTelemetryReceived(Data::TelemetryUpdate update)
{
    int row = -1;
    switch (update.type) {
    case Data::EntityType::NK:   row = 0; break;
    case Data::EntityType::BEKP: row = 1; break;
    case Data::EntityType::PD:   row = 2; break;
    case Data::EntityType::UD:   row = 3; break;
    default: return;
    }

    if (row != -1) {
        updateTelemetryRow(row, update.x, update.y, "");
        log(QString("📍 Телеметрия: %1 X=%2 Y=%3")
                .arg(row == 0 ? "НК" : row == 1 ? "БЭК-П" : row == 2 ? "РД" : "УД")
                .arg(update.x, 0, 'f', 1)
                .arg(update.y, 0, 'f', 1));

        if (row == 0)
            map->engine->getShip()->setPosition(QPointF(QString::number(update.x).toDouble() / 1000.0, QString::number(update.y).toDouble() / 1000.0));
        else if(row == 1)
            map->engine->getBEKP()->setPosition(QPointF(QString::number(update.x).toDouble() / 1000.0, QString::number(update.y).toDouble() / 1000.0));
        else if(row == 2)
            map->engine->getRD()->setPosition(QPointF(QString::number(update.x).toDouble() / 1000.0, QString::number(update.y).toDouble() / 1000.0));
        else if(row == 3)
            map->engine->getUD()->setPosition(QPointF(QString::number(update.x).toDouble() / 1000.0, QString::number(update.y).toDouble() / 1000.0));

        log(QString("НК: X=%1 Y=%2 Курс=%3°").arg(map->engine->getShip()->position().x(), 0, 'f', 3).arg(map->engine->getShip()->position().y(), 0, 'f', 3).arg(map->engine->getShip()->course(), 0, 'f', 0));
        map->update();
    }
}

// ========== ПРИЁМ ДАННЫХ ПО TCP ==========

void MainWindow::onFlagDetected(Data::UpdateFlagDetected flag)
{
    if (flag.type == Data::EntityType::BEKP) {
        m_telemetryTable->item(1, 3)->setText(flag.hasBeenDetected ? "Обнаружен" : "Скрыт");
        m_telemetryTable->item(1, 4)->setText(flag.hasBeenDetected ? "Обнаружен" : "Не обнаружен");
        log(QString("Получен FLAG_DETECTED: БЭК-П %1").arg(flag.hasBeenDetected ? "обнаружен" : "скрыт"));
    }
}

void MainWindow::onProcessReceived(Data::Process process)
{
    QString statusStr;
    switch (process.status) {
    case Data::StatusModulation::AtTheStart: statusStr = "На старте"; break;
    case Data::StatusModulation::InProgress: statusStr = "Выполняется"; break;
    case Data::StatusModulation::Pause: statusStr = "Пауза"; break;
    case Data::StatusModulation::Completed: statusStr = "Завершён"; break;
    }

    m_telemetryTable->item(4, 3)->setText(statusStr);
    m_telemetryTable->item(4, 4)->setText(QString("Этап: %1").arg(static_cast<int>(process.stage)));

    log(QString("Process: статус=%1, этап=%2").arg(statusStr).arg(static_cast<int>(process.stage)));
}

void MainWindow::onResultReceived(Data::MainResult result)
{
    if (result.destructionBEKP) {
        log(QString("🎯 РЕЗУЛЬТАТ: БЭК-П уничтожен на дистанции %.0f м, время %1 сек")
                .arg(result.distanceDestructBEKP).arg(result.timeDestructBEKP));
        m_telemetryTable->item(1, 4)->setText(QString("УНИЧТОЖЕН на %.0f м").arg(result.distanceDestructBEKP));
    } else {
        log("РЕЗУЛЬТАТ: Модуляция завершена без уничтожения БЭК-П");
    }
}

void MainWindow::onNKReceived(Data::NK nk)
{
    m_telemetryTable->item(0, 1)->setText(QString::number(nk.x, 'f', 1));
    m_telemetryTable->item(0, 2)->setText(QString::number(nk.y, 'f', 1));
    m_telemetryTable->item(0, 3)->setText(QString::number(static_cast<int>(nk.state)));
    m_telemetryTable->item(0, 4)->setText(QStringLiteral("Курс: %1°").arg(nk.course, 0, 'f', 0));

    map->engine->getShip()->setPosition(QPointF(QString::number(nk.x).toDouble() / 1000.0, QString::number(nk.y).toDouble() / 1000.0));
    map->engine->getShip()->setCourse(QString::number(nk.course).toDouble());
    map->engine->getShip()->setSpeed(QString::number(nk.speed).toDouble() * 3.6);
    map->engine->getShip()->setName("NK");
    map->engine->getShip()->stateNK = static_cast<StateNK>(nk.state);

    log(QString("НК: X=%1 Y=%2 Курс=%3°").arg(nk.x, 0, 'f', 1).arg(nk.y, 0, 'f', 1).arg(nk.course, 0, 'f', 0));
    log(QString("НК: X=%1 Y=%2 Курс=%3°").arg(map->engine->getShip()->position().x(), 0, 'f', 3).arg(map->engine->getShip()->position().y(), 0, 'f', 3).arg(map->engine->getShip()->course(), 0, 'f', 0));
}

void MainWindow::onBEKPReceived(Data::BEKP bekp)
{
    if (map->engine->getBEKP()->stateBekp != StateNK :: NotEntered && map->engine->getBEKP()->stateBekp != StateNK :: Destruction){
        m_telemetryTable->item(1, 1)->setText(QString::number(bekp.x, 'f', 1));
        m_telemetryTable->item(1, 2)->setText(QString::number(bekp.y, 'f', 1));
        m_telemetryTable->item(1, 3)->setText(QString::number(static_cast<int>(bekp.state)));
        m_telemetryTable->item(1, 4)->setText(QString("Курс: %.0f°, Скорость: %.1f м/с").arg(bekp.course).arg(bekp.speed));
    }

    map->engine->getBEKP()->setPosition(QPointF(QString::number(bekp.x).toDouble() / 1000.0, QString::number(bekp.y).toDouble() / 1000.0));
    map->engine->getBEKP()->setCourse(bekp.course);
    map->engine->getBEKP()->setSpeed(QString::number(bekp.speed).toDouble() * 3.6);
    map->engine->getBEKP()->setName("BEKP");
    map->engine->getBEKP()->stateBekp = static_cast<StateNK>(bekp.state);

    log(QString("БЭК-П: X=%1 Y=%2 Курс=%3°").arg(bekp.x, 0, 'f', 1).arg(bekp.y, 0, 'f', 1).arg(bekp.course, 0, 'f', 0));
}

void MainWindow::onRDReceived(Data::RD rd)
{
    m_telemetryTable->item(2, 1)->setText(QString::number(rd.x, 'f', 1));
    m_telemetryTable->item(2, 2)->setText(QString::number(rd.y, 'f', 1));
    m_telemetryTable->item(2, 3)->setText(QString::number(static_cast<int>(rd.state)));
    m_telemetryTable->item(2, 4)->setText(QString("Высота: %.0f м").arg(rd.height,'f', 1 ));

    map->engine->getRD()->setPosition(QPointF(QString::number(rd.x).toDouble() / 1000.0, QString::number(rd.y).toDouble() / 1000.0));
    map->engine->getRD()->setCourse(rd.course);
    map->engine->getRD()->setSpeed(QString::number(rd.speed).toDouble() * 3.6);
    map->engine->getRD()->setName("RD");
    map->engine->getRD()->stateRD = static_cast<StateRD>(rd.state);

    log(QString("РД: X=%1 Y=%2 Высота=%3 м").arg(rd.x, 0, 'f', 1).arg(rd.y, 0, 'f', 1).arg(rd.height, 0, 'f', 0));
}


void MainWindow::onUDReceived(Data::UD ud)
{
    m_telemetryTable->item(3, 1)->setText(QString::number(ud.x, 'f', 1));
    m_telemetryTable->item(3, 2)->setText(QString::number(ud.y, 'f', 1));
    m_telemetryTable->item(3, 3)->setText(QString::number(static_cast<int>(ud.state)));
    m_telemetryTable->item(3, 4)->setText(QString("Высота: %.0f м").arg(ud.height, 'f', 1 ));

    map->engine->getUD()->setPosition(QPointF(QString::number(ud.x).toDouble() / 1000.0, QString::number(ud.y).toDouble() / 1000.0));
    map->engine->getUD()->setCourse(ud.course);
    map->engine->getUD()->setSpeed(QString::number(ud.speed).toDouble() * 3.6);
    map->engine->getUD()->setName("UD");
    map->engine->getUD()->stateUD =  static_cast<StateUD>(ud.state);

    log(QString("УД: X=%1 Y=%2 Высота=%3 м").arg(ud.x, 0, 'f', 1).arg(ud.y, 0, 'f', 1).arg(ud.height, 0, 'f', 0));
}


void MainWindow::onMeteoReceived(Data::Meteo meteo)
{
    m_telemetryTable->item(4, 4)->setText(QString("Ветер: %.0f м/с, Волнение: %1 баллов")
                                              .arg(meteo.windSpeed).arg(meteo.seaState));

    map->meteo.Swind = meteo.windSpeed;
    map->meteo.wave = meteo.seaState;

    updateTable();

    log(QString("Метео: ветер %.0f м/с, волнение %1 баллов").arg(meteo.windSpeed).arg(meteo.seaState));
}

void MainWindow::log(const QString& msg){
    qDebug() << "[П ОБД]:" << msg;
}

void MainWindow::updateUI(){

}

void MainWindow::updateTelemetryRow(int row, double x, double y, const QString& extra){
    if (row == 1 && map->engine->getBEKP()->stateBekp == StateNK :: NotEntered){
        m_telemetryTable->item(row, 1)->setText("Неизвестно");
        m_telemetryTable->item(row, 2)->setText("Неизвестно");
    }
    else{
        m_telemetryTable->item(row, 1)->setText(QString::number(x, 'f', 1));
        m_telemetryTable->item(row, 2)->setText(QString::number(y, 'f', 1));
    }
    if(!extra.isEmpty()) {
        m_telemetryTable->item(row, 4)->setText(extra);
    }
}

void MainWindow::setupCallbacks()
{
    if (!m_client) return;

    NetworkLib::Interface::ClientCallbacks cb;

    // Связываем события подключения
    cb.onConnected = [this]() { QMetaObject::invokeMethod(this, "onClientConnected"); };
    cb.onDisconnected = [this]() { QMetaObject::invokeMethod(this, "onClientDisconnected"); };
    cb.onError = [this](const QString& e) { QMetaObject::invokeMethod(this, "onClientError", Q_ARG(QString, e)); };

    // Связываем приём данных с твоими функциями отрисовки
    cb.onTelemetryReceived = [this](const Data::TelemetryUpdate& u) {
        QMetaObject::invokeMethod(this, "onTelemetryReceived", Q_ARG(Data::TelemetryUpdate, u));
    };
    cb.onNKReceived = [this](const Data::NK& nk) {
        QMetaObject::invokeMethod(this, "onNKReceived", Q_ARG(Data::NK, nk));
    };
    cb.onBEKPReceived = [this](const Data::BEKP& bekp) {
        QMetaObject::invokeMethod(this, "onBEKPReceived", Q_ARG(Data::BEKP, bekp));
    };
    cb.onRDReceived = [this](const Data::RD& rd) {
        QMetaObject::invokeMethod(this, "onRDReceived", Q_ARG(Data::RD, rd));
    };
    cb.onUDReceived = [this](const Data::UD& ud) {
        QMetaObject::invokeMethod(this, "onUDReceived", Q_ARG(Data::UD, ud));
    };
    cb.onMeteoReceived = [this](const Data::Meteo& meteo) {
        QMetaObject::invokeMethod(this, "onMeteoReceived", Q_ARG(Data::Meteo, meteo));
    };
    cb.onProcessReceived = [this](const Data::Process& process) {
        QMetaObject::invokeMethod(this, "onProcessReceived", Q_ARG(Data::Process, process));
    };
    cb.onModulationComplete = [this](const Data::MainResult& result) {
        QMetaObject::invokeMethod(this, "onResultReceived", Q_ARG(Data::MainResult, result));
    };
    cb.onFlagDetected = [this](const Data::UpdateFlagDetected& flag) {
        QMetaObject::invokeMethod(this, "onFlagDetected", Q_ARG(Data::UpdateFlagDetected, flag));
    };

    m_client->setCallbacks(cb);
}

void MainWindow::getTargetClicked(){
    map->engine->getRD()->videoCameraRD = VideoCameraRD :: EnabledCatch;

    Data::UpdateFlagDetected flagMsg;
    flagMsg.type = Data::EntityType::BEKP;
    flagMsg.hasBeenDetected = true;

    if (m_client && m_client->isConnected()) {
        m_client->sendFlagDetected(flagMsg);
        log("Отправлен сигнал в П ОБД: БЭК-П ОБНАРУЖЕН!");
    } else {
        log("Невозможно отправить данные: нет подключения к П ОБД");
    }
}

void MainWindow::connectToServer()
{
    if (!m_client)
    {
        m_client = new NetworkLib::Interface::PM_COD(this);
        setupCallbacks();
    }

    QString configPath =
        QCoreApplication::applicationDirPath()
        + "/config_P_OO.json";

    qDebug() << "CONFIG PATH =" << configPath;

    // Инициализация клиента
    if (!m_client->initialize(configPath))
    {
        log("Ошибка initialize()");
        return;
    }

    log("PM_COD initialized");

    // Подключение к серверу
    if (!m_client->connectToServer())
    {
        log("Ошибка connectToServer()");
        return;
    }

    log("Подключение выполнено");
}