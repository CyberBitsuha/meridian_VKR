main.cpp
#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}


mainwindow.cpp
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
    map->engine->getShip()->setCourse(nk.course);
    map->engine->getShip()->setSpeed(QString::number(nk.speed).toDouble() * 3.6);
    map->engine->getShip()->setName("NK");
    map->engine->getShip()->stateNK = static_cast<StateNK>(nk.state);

    log(QString("НК: X=%1 Y=%2 Курс=%3°").arg(nk.x, 0, 'f', 1).arg(nk.y, 0, 'f', 1).arg(nk.course, 0, 'f', 0));
}

void MainWindow::onBEKPReceived(Data::BEKP bekp)
{
    m_telemetryTable->item(1, 1)->setText(QString::number(bekp.x, 'f', 1));
    m_telemetryTable->item(1, 2)->setText(QString::number(bekp.y, 'f', 1));
    m_telemetryTable->item(1, 3)->setText(QString::number(static_cast<int>(bekp.state)));
    m_telemetryTable->item(1, 4)->setText(QString("Курс: %.0f°, Скорость: %.1f м/с").arg(bekp.course).arg(bekp.speed));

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
    m_telemetryTable->item(2, 4)->setText(QString("Высота: %.0f м").arg(rd.height));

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
    m_telemetryTable->item(3, 4)->setText(QString("Высота: %.0f м").arg(ud.height));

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
    m_telemetryTable->item(row, 1)->setText(QString::number(x, 'f', 1));
    m_telemetryTable->item(row, 2)->setText(QString::number(y, 'f', 1));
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
    map->engine->getRD()->state = true;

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


maprenderer.cpp
#include "maprenderer.h"

const double MapRenderer::PIXEL_PER_KM = 20.0;

QPointF MapRenderer::worldToScreen(const QPointF &worldPos, const CameraTransform &cam) {
    double scale = PIXEL_PER_KM * cam.zoomLevel;
    if (cam.isChangeGeo) {
        double relX = worldPos.x() - cam.shipPos.x();
        double relY = worldPos.y() - cam.shipPos.y();
        double rad = qDegreesToRadians(-cam.shipCourse);
        double rotX = relX * qCos(rad) + relY * qSin(rad);
        double rotY = -relX * qSin(rad) + relY * qCos(rad);
        return QPointF(rotX * scale + cam.width / 2.0, -rotY * scale + cam.height / 2.0);
    } else {
        return QPointF((worldPos.x() - cam.cameraPos.x()) * scale + cam.width / 2.0,
                       -(worldPos.y() - cam.cameraPos.y()) * scale + cam.height / 2.0);
    }
}

QPointF MapRenderer::screenToWorld(const QPointF &screenPos, const CameraTransform &cam) {
    double scale = PIXEL_PER_KM * cam.zoomLevel;
    if (cam.isChangeGeo) {
        double rotX = (screenPos.x() - cam.width / 2.0) / scale;
        double rotY = -(screenPos.y() - cam.height / 2.0) / scale;
        double rad = qDegreesToRadians(-cam.shipCourse);
        double relX = rotX * qCos(rad) - rotY * qSin(rad);
        double relY = rotX * qSin(rad) + rotY * qCos(rad);
        return QPointF(cam.shipPos.x() + relX, cam.shipPos.y() + relY);
    }
    double wx = (screenPos.x() - cam.width / 2.0) / scale + cam.cameraPos.x();
    double wy = -(screenPos.y() - cam.height / 2.0) / scale + cam.cameraPos.y();
    return QPointF(wx, wy);
}

double MapRenderer::getScreenAngle(double course, const CameraTransform &cam) {
    return cam.isChangeGeo ? (course - cam.shipCourse) : course;
}

void MapRenderer::drawGrid(QPainter &painter, const CameraTransform &cam) {
    painter.setPen(QPen(QColor(200, 200, 200)));
    QPointF tl = screenToWorld(QPointF(0, 0), cam);
    QPointF br = screenToWorld(QPointF(cam.width, cam.height), cam);

    double minX = qMin(tl.x(), br.x()), maxX = qMax(tl.x(), br.x());
    double minY = qMin(tl.y(), br.y()), maxY = qMax(tl.y(), br.y());

    for (int x = qFloor(minX); x <= qCeil(maxX); x++) {
        painter.drawLine(worldToScreen(QPointF(x, minY), cam), worldToScreen(QPointF(x, maxY), cam));
    }
    for (int y = qFloor(minY); y <= qCeil(maxY); y++) {
        painter.drawLine(worldToScreen(QPointF(minX, y), cam), worldToScreen(QPointF(maxX, y), cam));
    }
}

void MapRenderer::drawVector(QPainter &painter, int slider_vector, const BaseEntity *entity, const CameraTransform &cam) {
    painter.save();
    QPen pen(Qt::black, 2, Qt::DotLine);
    painter.setPen(pen);
    double dt_minutes[] = {1.0, 5.0, 10.0, 15.0, 30.0, 60.0};
    double dt = dt_minutes[qBound(0, slider_vector, 5)] / 60.0;

    double rad = qDegreesToRadians(entity->course());
    QPointF futurePos(entity->position().x() + qSin(rad) * entity->speed() * dt,
                      entity->position().y() + qCos(rad) * entity->speed() * dt);

    painter.drawLine(worldToScreen(entity->position(), cam), worldToScreen(futurePos, cam));
    painter.restore();
}

void MapRenderer::drawTrack(QPainter &painter, const BaseEntity *entity, const CameraTransform &cam) {
    if (entity->track().isEmpty()) return;
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(worldToScreen(entity->track().first(), cam), worldToScreen(entity->position(), cam));
    painter.setBrush(entity->isTeam() ? Qt::red : Qt::blue);
    foreach (const QPointF &p, entity->track()) {
        painter.drawEllipse(worldToScreen(p, cam), 4, 4);
    }
}

void MapRenderer::drawCompass(QPainter &painter, QPointF center, const CameraTransform &cam) {
    painter.save();
    painter.translate(center);
    if (cam.isChangeGeo) painter.rotate(-cam.shipCourse);

    painter.setBrush(Qt::NoBrush);

    QPen pen(QColor(255, 255, 255, 150), 2);
    painter.setPen(pen);
    double radius = PIXEL_PER_KM * 5;
    painter.drawEllipse(QPointF(0, 0), radius, radius);

    for (int i = 0; i < 360; i += 10) {
        painter.save();
        painter.rotate(i);
        int len = (i % 90 == 0) ? 12 : 6;
        painter.drawLine(0, -radius, 0, -radius + len);
        if (i % 90 == 0) {
            QString label = "";
            if (i == 0) label = "N";
            if (i == 90) label = "E";
            if (i == 180) label = "S";
            if (i == 270) label = "W";
            painter.save();
            painter.translate(0, -radius - 15);
            painter.rotate(-i);
            if (cam.isChangeGeo) painter.rotate(cam.shipCourse);
            painter.drawText(QRect(-radius / 10, -radius / 10, radius / 5, radius / 5), Qt::AlignCenter, label);
            painter.restore();
        }
        painter.restore();
    }
    painter.restore();
}

void MapRenderer::drawVessel(QPainter &painter, const Vessel_Entity *vessel, int slider_vector, const CameraTransform &cam) {
    drawVector(painter, slider_vector, vessel, cam);
    drawTrack(painter, vessel, cam);
    QPointF screenPos = worldToScreen(vessel->position(), cam);
    drawCompass(painter, screenPos, cam);

    painter.save();
    painter.translate(screenPos);
    if (cam.isChangeGeo) painter.rotate(0);
    else painter.rotate(vessel->course());

    QPolygonF ship;
    ship << QPointF(0, 0) << QPointF(-8, 12) << QPointF(-10.0, 50) << QPointF(10, 50) << QPointF(8, 12);

    painter.setBrush(QColor(100, 100, 110));
    painter.setPen(QPen(Qt::black));
    painter.drawPolygon(ship); // корпус

    painter.setBrush(QColor(120, 120, 130)); //надстройка
    painter.drawRect(-5, 15, 10, 20);

    painter.setBrush(QColor(80, 80, 90)); // переднее орудие
    painter.drawEllipse(QPointF(0, 12), 5, 5);
    painter.setPen(QPen(Qt::black));
    painter.drawLine(QPointF(0, 12), QPointF(0, 3));

    painter.setBrush(QColor(80, 80, 90)); // заднее орудие
    painter.setPen(QPen(Qt::black));
    painter.drawEllipse(QPointF(0, 38), 5, 5);
    painter.setPen(QPen(Qt::black));
    painter.drawLine(QPointF(0, 38), QPointF(0, 29));

    painter.setBrush(QColor(0, 0, 0)); //мачта
    painter.setPen(QPen(Qt::black));
    painter.drawEllipse(QPointF(0, 22), 2, 2);
    painter.restore();

    double rad = qDegreesToRadians(vessel->course());
    double offset = 90;
    double tx = -qSin(rad) * offset, ty = qCos(rad) * offset;

    painter.setPen(QPen(Qt::black));
    painter.drawText(screenPos + QPointF(tx + 15, ty + 10), vessel->name());
    painter.drawText(screenPos + QPointF(tx + 15, ty + 20), "Скорость: " + QString::number(vessel->speed()) + "км/ч");
    painter.drawText(screenPos + QPointF(tx + 15, ty + 30), "Курс: " + QString::number(vessel->course()) + "°");
    painter.drawText(screenPos + QPointF(tx + 15, ty + 40), "X: " + QString::number(vessel->position().x(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 15, ty + 50), "Y: " + QString::number(vessel->position().y(), 'f', 2) + "км");
}

void MapRenderer::drawRD(QPainter &painter, const RD_Entity *rd, int slider_vector, const CameraTransform &cam, const QPointF &targetPos, bool isTargetVisible) {
    drawVector(painter, slider_vector, rd, cam);
    drawTrack(painter, rd, cam);
    QPointF screenPos = worldToScreen(rd->position(), cam);

    painter.save();
    painter.translate(screenPos);
    painter.rotate(getScreenAngle(rd->course(), cam));

    double radius = rd->viewRange * PIXEL_PER_KM * cam.zoomLevel;

    QColor scopeColor(0, 255, 0, 40);
    painter.setBrush(scopeColor);
    painter.setPen(QPen(QColor(0, 255, 0, 100), 1, Qt::DashLine));

    double startAngleNav = rd->cameraAngle - (rd->viewAngle / 2.0);
    int qtStartAngle = static_cast<int>((90 - startAngleNav) * 16);
    int qtSpanAngle = static_cast<int>(-rd->viewAngle * 16);

    painter.drawPie(QRect(-radius, -radius, radius * 2, radius * 2), qtStartAngle, qtSpanAngle);

    painter.setBrush(QColor(60, 60, 60));
    painter.setPen(QPen(QColor(0, 0, 0)));

    painter.drawRect(-2, 0, 4, 20); //тело РД
    painter.drawRect(-14, 6, 28, 3); //крылья РД
    painter.drawRect(-8, 16, 16, 3); //хвост РД
    painter.drawEllipse(QPointF(0, 10), 3, 3);

    QPolygonF tail; // киль
    tail << QPointF(0, 13) << QPointF(0, 20) << QPointF(-4, 20);
    painter.setBrush(QColor(80, 80, 80));
    painter.drawPolygon(tail);

    painter.setBrush(Qt::red);
    painter.drawEllipse(QPointF(0, 0), 2, 2);
    painter.restore();

    if (isTargetVisible) {
        painter.setPen(QPen(QColor(255, 0, 0), 2));
        painter.drawLine(screenPos, worldToScreen(targetPos, cam));
    }

    double rad = qDegreesToRadians(rd->course());
    double offset = 90;
    double tx = -qSin(rad) * offset, ty = qCos(rad) * offset;

    painter.setPen(QPen(Qt::black));
    painter.drawText(screenPos + QPointF(tx + 40, ty + 15), rd->name());
    painter.drawText(screenPos + QPointF(tx + 40, ty + 25), "Скорость: " + QString::number(rd->speed()) + "км/ч");
    painter.drawText(screenPos + QPointF(tx + 40, ty + 35), "Курс: " + QString::number(rd->course()) + "°");
    painter.drawText(screenPos + QPointF(tx + 40, ty + 45), "X: " + QString::number(rd->position().x(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 40, ty + 55), "Y: " + QString::number(rd->position().y(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 40, ty + 65), "Высота: " + QString::number(rd->altitude) + "м");
}

void MapRenderer::drawUD(QPainter &painter, const UD_Entity *ud, int slider_vector, const CameraTransform &cam) {
    drawVector(painter, slider_vector, ud, cam);
    drawTrack(painter, ud, cam);
    QPointF screenPos = worldToScreen(ud->position(), cam);

    painter.save();
    painter.translate(screenPos);
    painter.rotate(getScreenAngle(ud->course(), cam));

    painter.setBrush(QColor(60, 60, 60));
    painter.setPen(QPen(Qt::black, 1.5));
    painter.drawRect(-3, -5, 6, 15);

    QPolygonF nose;
    nose << QPointF(-3, -5) << QPointF(3, -5) << QPointF(0, -12);
    painter.setBrush(QColor(200, 0, 0));
    painter.drawPolygon(nose);

    painter.drawLine(QPointF(-8, 8), QPointF(8, -8));
    painter.drawLine(QPointF(8, 8), QPointF(-8, -8));

    painter.setBrush(QColor(100, 100, 100));
    painter.drawEllipse(QPointF(-8, 8), 3, 3);
    painter.drawEllipse(QPointF(-8, -8), 3, 3);
    painter.drawEllipse(QPointF(8, 8), 3, 3);
    painter.drawEllipse(QPointF(8, -8), 3, 3);
    painter.restore();

    double rad = qDegreesToRadians(ud->course());
    double offset = 90;
    double tx = -qSin(rad) * offset, ty = qCos(rad) * offset;

    painter.setPen(QPen(Qt::black));
    painter.drawText(screenPos + QPointF(tx + 50, ty + 15), ud->name());
    painter.drawText(screenPos + QPointF(tx + 50, ty + 25), "Скорость: " + QString::number(ud->speed()) + "км/ч");
    painter.drawText(screenPos + QPointF(tx + 50, ty + 35), "Курс: " + QString::number(ud->course()) + "°");
    painter.drawText(screenPos + QPointF(tx + 50, ty + 45), "X: " + QString::number(ud->position().x(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 50, ty + 55), "Y: " + QString::number(ud->position().y(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 50, ty + 65), "Высота: " + QString::number(ud->altitude) + "м");
}

void MapRenderer::drawBEKP(QPainter &painter, const BEKP_Entity *bekp, int slider_vector, const CameraTransform &cam) {
    drawVector(painter, slider_vector, bekp, cam);
    drawTrack(painter, bekp, cam);
    QPointF screenPos = worldToScreen(bekp->position(), cam);

    painter.save();
    painter.translate(screenPos);
    painter.rotate(getScreenAngle(bekp->course(), cam));

    QPolygonF hull;
    hull << QPointF(0, 0) << QPointF(-5, 8) << QPointF(-5, 28) << QPointF(5, 28) << QPointF(5, 8);

    painter.setBrush(QColor(80, 80, 80)); //BEKP
    painter.setPen(QPen(Qt::black));
    painter.drawPolygon(hull);

    painter.setBrush(QColor(200, 200, 0)); //starlink
    painter.drawRect(-2, 10, 4, 6);

    painter.setBrush(QColor(0, 150, 255)); //cam
    painter.drawEllipse(QPointF(0, 5), 3, 3);
    painter.restore();

    double rad = qDegreesToRadians(bekp->course());
    double offset = 90;
    double tx = -qSin(rad) * offset, ty = qCos(rad) * offset;

    painter.setPen(QPen(Qt::black));
    painter.drawText(screenPos + QPointF(tx + 30, ty + 15), bekp->name());
    painter.drawText(screenPos + QPointF(tx + 30, ty + 25), "Скорость: " + QString::number(bekp->speed()) + "км/ч");
    painter.drawText(screenPos + QPointF(tx + 30, ty + 35), "Курс: " + QString::number(bekp->course()) + "°");
    painter.drawText(screenPos + QPointF(tx + 30, ty + 45), "X: " + QString::number(bekp->position().x(), 'f', 2) + "км");
    painter.drawText(screenPos + QPointF(tx + 30, ty + 55), "Y: " + QString::number(bekp->position().y(), 'f', 2) + "км");
}


mapwidget.cpp
#include "mapwidget.h"
#include "geomath.h"

MapWidget::MapWidget(QWidget *parent) : QWidget(parent)
{
    engine = new SimulationEngine(this);

    connect(engine, SIGNAL(simulationUpdated()), this, SLOT(update()));
}

MapWidget::~MapWidget() {}

CameraTransform MapWidget::getCameraTransform() const {
    CameraTransform cam;
    cam.cameraPos = cameraPos;
    cam.zoomLevel = zoomLevel;
    cam.isChangeGeo = isChangeGeo;
    cam.shipCourse = engine->getShip()->course();
    cam.shipPos = engine->getShip()->position();
    cam.width = width();
    cam.height = height();
    return cam;
}

QPointF MapWidget::screenToWorld(QPointF screenPos) {
    return MapRenderer::screenToWorld(screenPos, getCameraTransform());
}

void MapWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(0, 90, 130));

    CameraTransform cam = getCameraTransform();

    MapRenderer::drawGrid(painter, cam);

    if (engine->getRD()->state) {
        engine->getRD()->cameraAngle = GeoMath::getBearing(engine->getRD()->position(), engine->getBEKP()->position(), engine->getRD()->course());
    }

    double distToBekp = GeoMath::getDistance(engine->getRD()->position(), engine->getBEKP()->position());
    double relativeBearing = GeoMath::getBearing(engine->getRD()->position(), engine->getBEKP()->position(), engine->getRD()->cameraAngle + engine->getRD()->course());
    if (relativeBearing > 180) relativeBearing -= 360;

    bool isVisible = (distToBekp <= engine->getRD()->viewRange) && (qAbs(relativeBearing) <= engine->getRD()->viewAngle / 2.0);

    if (engine->getRD()->stateRD != StateRD :: NotEntered && engine->getRD()->stateRD != StateRD :: Destruction)
        MapRenderer::drawRD(painter, engine->getRD(), slider_vector, cam, engine->getBEKP()->position(), isVisible);

    if (engine->getUD()->stateUD != StateUD :: NotEntered && engine->getUD()->stateUD != StateUD :: Destruction)
        MapRenderer::drawUD(painter, engine->getUD(), slider_vector, cam);

    if (isVisible && engine->getBEKP()->stateBekp != StateNK :: NotEntered && engine->getBEKP()->stateBekp != StateNK :: Destruction) {
         MapRenderer::drawBEKP(painter, engine->getBEKP(), slider_vector, cam);
    } else {
         engine->getRD()->state = false;
    }

    if (engine->getShip()->stateNK != StateNK :: NotEntered && engine->getShip()->stateNK != StateNK :: Destruction)
        MapRenderer::drawVessel(painter, engine->getShip(), slider_vector, cam);
}

void MapWidget::wheelEvent(QWheelEvent *event) {
    if (event->angleDelta().y() > 0) zoomLevel *= 1.15;
    else zoomLevel *= 0.87;

    if (isChangeGeo) zoomLevel = qBound(1.0, zoomLevel, 10.0);
    else zoomLevel = qBound(1.0, zoomLevel, 5.0);

    update();
}

void MapWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && !isChangeGeo) {
        isDragging = true;
        lastMousePos = event->pos();
    }
}

void MapWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && !isChangeGeo) isDragging = false;
}

void MapWidget::mouseMoveEvent(QMouseEvent *event) {
    if (isDragging && !isChangeGeo) {
        QPointF delta = event->pos() - lastMousePos;
        lastMousePos = event->pos();

        double scale = MapRenderer::PIXEL_PER_KM * zoomLevel;
        cameraPos -= QPointF(delta.x() / scale, -delta.y() / scale);

        update();
    }
}



simulationengine.cpp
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
    /*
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

    emit simulationUpdated();*/
}


airvehicles.h
#ifndef AIRVEHICLES_H
#define AIRVEHICLES_H

#include "baseentity.h"

class RD_Entity : public BaseEntity {
public:
    RD_Entity() : BaseEntity("RD", QPointF(2.5, -1), 70, 1, true) {}

    bool state = false;
    double altitude = 0;
    double cameraAngle = 0;
    double viewAngle = 90;
    double viewRange = 5;

    void autoTrackTarget(const QPointF &targetPos) {
        if (state) cameraAngle = GeoMath::getBearing(m_position, targetPos, m_course);
    }

    void setAltitude(double alt) { altitude = alt; }
};

// Класс для УД (Ударный Дрон)
class UD_Entity : public BaseEntity {
public:
    UD_Entity() : BaseEntity("UD", QPointF(-4.5, -8.5), 90, 100, true) {}
    double altitude = 0;

    void setAltitude(double alt) { altitude = alt; }
};

// Класс для БЭК-П
class BEKP_Entity : public BaseEntity {
public:
    BEKP_Entity() : BaseEntity("BEKP", QPointF(5, 0.5), 270, 1000, false) {}
};

// Класс для Корабля (НК)
class Vessel_Entity : public BaseEntity {
public:
    Vessel_Entity() : BaseEntity("NK", QPointF(0.5, 7.5), 90, 100, true) {}
};

#endif // AIRVEHICLES_H


baseentity.h
#ifndef BASEENTITY_H
#define BASEENTITY_H

#include <QPointF>
#include <QList>
#include <QString>
#include "geomath.h"

class BaseEntity {
public:
    BaseEntity(const QString &name, QPointF pos, double course, double speed, bool isTeam)
        : m_name(name), m_position(pos), m_course(course), m_speed(speed), m_isTeam(isTeam) {
        m_track.append(pos);
    }

    virtual ~BaseEntity() = default;

    virtual void advance(double dt) {
        double rad = qDegreesToRadians(m_course);
        double dx = qSin(rad) * m_speed * dt;
        double dy = qCos(rad) * m_speed * dt;
        m_position += QPointF(dx, dy);

        if (GeoMath::calculatePathDistance(m_track.last(), m_position) >= 1.0) {
            m_track.append(m_position);
        }
    }

    QPointF position() const { return m_position; }
    QList<QPointF> track() const { return m_track; }
    double course() const { return m_course; }
    double speed() const { return m_speed; }
    QString name() const { return m_name; }
    bool isTeam() const { return m_isTeam; }
    void setCourse(double course) { m_course = course; }
    void setSpeed(double speed) { m_speed = speed; }

    void updatePositionFromNetwork(QPointF newPos) {
        m_position = newPos;
    }

    void setPosition(QPointF pos) { m_position = pos; }

protected:
    QString m_name;
    QPointF m_position;
    QList<QPointF> m_track;
    double m_course;
    double m_speed;
    bool m_isTeam;
};

#endif // BASEENTITY_H


datamapper.h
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
    }
};

#endif // DATAMAPPER_H


geomath.h
#ifndef GEOMATH_H
#define GEOMATH_H

#include <QPointF>
#include <QtMath>

class GeoMath {
public:
    static double getDistance(const QPointF &p1, const QPointF &p2) {
        return qSqrt(qPow(p2.x() - p1.x(), 2) + qPow(p2.y() - p1.y(), 2));
    }

    static double getBearing(const QPointF &origin, const QPointF &target, double course) {
        double dx = target.x() - origin.x();
        double dy = target.y() - origin.y();
        double angle = qRadiansToDegrees(qAtan2(dx, dy)) - course;
        if (angle < 0) angle += 360.0;
        return angle;
    }

    static double calculatePathDistance(const QPointF &oldPos, const QPointF &newPos) {
        double dx = newPos.x() - oldPos.x();
        double dy = newPos.y() - oldPos.y();
        return qSqrt(dx * dx + dy * dy);
    }
};

#endif // GEOMATH_H


mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QLabel>
#include <QSlider>
#include <QPushButton>
#include <QTableWidget>
#include "mapwidget.h"

#include "../NetworkLib/interface/pm_cod.h"
#include "../NetworkLib/data/update.h"
#include "../NetworkLib/data/nk.h"
#include "../NetworkLib/data/bekp.h"
#include "../NetworkLib/data/meteo.h"
#include "../NetworkLib/data/rd.h"
#include "../NetworkLib/data/ud.h"
#include "../NetworkLib/data/control.h"

// Регистрируем типы для передачи через сигналы/слоты
Q_DECLARE_METATYPE(Data::TelemetryUpdate)
Q_DECLARE_METATYPE(Data::UpdateFlagDetected)
Q_DECLARE_METATYPE(Data::NK)
Q_DECLARE_METATYPE(Data::BEKP)
Q_DECLARE_METATYPE(Data::Meteo)
Q_DECLARE_METATYPE(Data::RD)
Q_DECLARE_METATYPE(Data::UD)
Q_DECLARE_METATYPE(Data::Process)
Q_DECLARE_METATYPE(Data::MainResult)

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void sliderChange();
    void camera_sliderChange();
    void onTimerTick();
    void goToShipClicked();
    void goToRdClicked();
    void goToBekpClicked();
    void goToUdClicked();
    void changeGeoClicked();
    void getTargetClicked();

    // Подключение
    void onClientConnected();
    void onClientDisconnected();
    void onClientError(const QString& error);

    // Приём данных от сервера
    void onTelemetryReceived(Data::TelemetryUpdate update);
    void onFlagDetected(Data::UpdateFlagDetected flag);
    void onProcessReceived(Data::Process process);
    void onResultReceived(Data::MainResult result);
    void onNKReceived(Data::NK nk);
    void onBEKPReceived(Data::BEKP bekp);
    void onRDReceived(Data::RD rd);
    void onUDReceived(Data::UD ud);
    void onMeteoReceived(Data::Meteo meteo);

private:
    Ui::MainWindow *ui;
    MapWidget *map;
    QTimer *timer;
    QSlider *slider, *camera_slider;
    QLabel *slider_info, *cursor_info, *scale_info;
    QPushButton *goToShip, *goToBekp, *goToRd, *goToUd, *changeGeo, *getTarget;
    QTableWidget *table;

    //Доп
    NetworkLib::Interface::PM_COD* m_client;
    QTableWidget *m_telemetryTable; // НОВАЯ таблица для данных от П ОБД
    QLabel *m_statusLabel; // НОВЫЙ лейбл статуса подключения
    void updateTable();

    void setupCallbacks();
    void log(const QString& msg);
    void updateUI();
    void updateTelemetryRow(int row, double x, double y, const QString& extra);

    void connectToServer();
};

#endif



maprenderer.h
#ifndef MAPRENDERER_H
#define MAPRENDERER_H

#include <QPainter>
#include <QPointF>
#include <QtMath>
#include "airvehicles.h"

struct CameraTransform {
    QPointF cameraPos;
    double zoomLevel;
    bool isChangeGeo;
    double shipCourse;
    QPointF shipPos;
    int width;
    int height;
};

class MapRenderer {
public:
    static const double PIXEL_PER_KM;

    // Математика координат
    static QPointF worldToScreen(const QPointF &worldPos, const CameraTransform &cam);
    static QPointF screenToWorld(const QPointF &screenPos, const CameraTransform &cam);
    static double getScreenAngle(double course, const CameraTransform &cam);

    // Базовые элементы
    static void drawGrid(QPainter &painter, const CameraTransform &cam);
    static void drawCompass(QPainter &painter, QPointF center, const CameraTransform &cam);
    static void drawVector(QPainter &painter, int slider_vector, const BaseEntity *entity, const CameraTransform &cam);
    static void drawTrack(QPainter &painter, const BaseEntity *entity, const CameraTransform &cam);

    // Отрисовка конкретных объектов
    static void drawVessel(QPainter &painter, const Vessel_Entity *vessel, int slider_vector, const CameraTransform &cam);
    static void drawRD(QPainter &painter, const RD_Entity *rd, int slider_vector, const CameraTransform &cam, const QPointF &targetPos, bool isTargetVisible);
    static void drawUD(QPainter &painter, const UD_Entity *ud, int slider_vector, const CameraTransform &cam);
    static void drawBEKP(QPainter &painter, const BEKP_Entity *bekp, int slider_vector, const CameraTransform &cam);
};

#endif // MAPRENDERER_H


mapwidget.h
#ifndef MAPWIDGET_H
#define MAPWIDGET_H

#include <QWidget>
#include <QPointF>
#include <QWheelEvent>
#include <QMouseEvent>
#include "simulationengine.h"
#include "maprenderer.h"

struct Meteo {
    double Swind = 21.9;
    double Cwind = 82.2;
    double wave = 3.5;
    double Ccloud = 457.1;
    double Vrange = 10461.7;
};

class MapWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MapWidget(QWidget *parent = 0);
    ~MapWidget();

    SimulationEngine *engine;

    int slider_vector = 3;
    double zoomLevel = 1.0;
    bool isDragging = false;
    bool isChangeGeo = false;

    QPointF lastMousePos = QPointF(0.0, 0.0);
    QPointF cameraPos = QPointF(0.0, 0.0);

    Meteo meteo;

    QPointF screenToWorld(QPointF screenPos);
    CameraTransform getCameraTransform() const;

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
};

#endif // MAPWIDGET_H


simulationengine.h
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


transfersructur.h
#ifndef TRANSFERSRUCTUR_H
#define TRANSFERSRUCTUR_H

#include <cstdint>

class TransferSructur
{
public:
    TransferSructur();

    // --- Энумы ---
    enum class StateRD : int8_t { Destruction = -1, NotEntered = 0, InBoarding = 1, GoToTPP1 = 2, InTPP1 = 3, GoToTB = 4, InTB = 5, HoldPosition = 6, GoToTPP2 = 7, InTPP2 = 8 };
    enum class VideoCameraRD : int8_t { Disable = 0, EnabledSearch = 1, EnabledCatch = 2 };
    enum class StateUD : int8_t { Destruction = -1, NotEntered = 0, InBoarding = 1, GoByTask = 2, InTheDistanceFromTheBEKP = 3, GoToBEKP = 4 };
    enum class StateNK : int8_t { Destruction = -1, NotEntered = 0, Exists_MarchingSpeed = 1, Exists_MaxSpeed = 2 };
    enum class EntityType : uint8_t { NK = 0, BEKP = 1, PD = 2, UD = 3 };
    enum class ExecutionMode : uint8_t { Continuous = 0, StepByStep = 1, Staged = 2 };

    // --- Структуры входящих данных ---
    struct RD {
        StateRD state;
        float x; float y; float course; float speed; float height;
        VideoCameraRD fVideo; float bearingCamera; float pitchCamera;
    };

    struct UD {
        StateUD state;
        float x; float y; float course; float speed; float height;
    };

    struct NK {
        StateNK state;
        float x; float y; float course; float speed;
    };

    struct BEKP {
        int8_t state; // На схеме State без конкретного энума
        float x; float y; float course; float bearing; float speed; float trad;
    };

    struct Meteo {
        float windSpeed; float windDirection; uint8_t seaState; float cloudBase; float visibility;
    };

    struct TelemetryUpdate {
        EntityType type; float x; float y;
    };
};

#endif // TRANSFERSRUCTUR_H
