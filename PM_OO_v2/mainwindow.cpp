#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "geomath.h"
#include <QHeaderView>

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

void MainWindow::updateTable() {
    QStringList params = (QStringList() << "Скорость ветра" << "Направление" << "Волнение" << "Облачность" << "Видимость");
    double vals[] = {map->meteo.Swind, map->meteo.Cwind, map->meteo.wave, map->meteo.Ccloud, map->meteo.Vrange};
    for(int i=0; i<5; ++i) {
        table->setItem(i, 0, new QTableWidgetItem(params[i]));
        table->setItem(i, 1, new QTableWidgetItem(QString::number(vals[i], 'f', 1)));
    }
}

void MainWindow::onTimerTick() {
    QPointF mouseWorld = map->screenToWorld(map->mapFromGlobal(QCursor::pos()));
    QPointF shipPos = map->engine->getShip()->position();

    double dist = GeoMath::getDistance(shipPos, mouseWorld);
    double bear = GeoMath::getBearing(shipPos, mouseWorld, map->engine->getShip()->course());

    cursor_info->setText(QString("X: %1 Y: %2\nD: %3 B: %4").arg(mouseWorld.x(), 0, 'f', 1).arg(mouseWorld.y(), 0, 'f', 1).arg(dist, 0, 'f', 1).arg(bear, 0, 'f', 1));
    cursor_info->setGeometry(width() - 210, 10, 200, 50);
    scale_info->setGeometry(width() - 210, 60, 200, 20);
    table->setGeometry(10, height() - 180, 200, 170);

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

void MainWindow::getTargetClicked() { map->engine->getRD()->state = true; }
void MainWindow::goToShipClicked() { map->cameraPos = map->engine->getShip()->position(); }
void MainWindow::goToRdClicked() { map->cameraPos = map->engine->getRD()->position(); }
void MainWindow::goToBekpClicked() { map->cameraPos = map->engine->getBEKP()->position(); }
void MainWindow::goToUdClicked() { map->cameraPos = map->engine->getUD()->position(); }
void MainWindow::changeGeoClicked() { map->isChangeGeo = !map->isChangeGeo; }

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
    log(QString("НК: X=%1 Y=%2 Курс=%3°").arg(nk.x, 0, 'f', 1).arg(nk.y, 0, 'f', 1).arg(nk.course, 0, 'f', 0));
}

void MainWindow::onBEKPReceived(Data::BEKP bekp)
{
    m_telemetryTable->item(1, 1)->setText(QString::number(bekp.x, 'f', 1));
    m_telemetryTable->item(1, 2)->setText(QString::number(bekp.y, 'f', 1));
    m_telemetryTable->item(1, 3)->setText(QString::number(static_cast<int>(bekp.state)));
    m_telemetryTable->item(1, 4)->setText(QString("Курс: %.0f°, Скорость: %.1f м/с").arg(bekp.course).arg(bekp.speed));
    log(QString("БЭК-П: X=%1 Y=%2 Курс=%3°").arg(bekp.x, 0, 'f', 1).arg(bekp.y, 0, 'f', 1).arg(bekp.course, 0, 'f', 0));
}

void MainWindow::onRDReceived(Data::RD rd)
{
    m_telemetryTable->item(2, 1)->setText(QString::number(rd.x, 'f', 1));
    m_telemetryTable->item(2, 2)->setText(QString::number(rd.y, 'f', 1));
    m_telemetryTable->item(2, 3)->setText(QString::number(static_cast<int>(rd.state)));
    m_telemetryTable->item(2, 4)->setText(QString("Высота: %.0f м").arg(rd.height));
    log(QString("РД: X=%1 Y=%2 Высота=%3 м").arg(rd.x, 0, 'f', 1).arg(rd.y, 0, 'f', 1).arg(rd.height, 0, 'f', 0));
}

void MainWindow::onUDReceived(Data::UD ud)
{
    m_telemetryTable->item(3, 1)->setText(QString::number(ud.x, 'f', 1));
    m_telemetryTable->item(3, 2)->setText(QString::number(ud.y, 'f', 1));
    m_telemetryTable->item(3, 3)->setText(QString::number(static_cast<int>(ud.state)));
    m_telemetryTable->item(3, 4)->setText(QString("Высота: %.0f м").arg(ud.height));
    log(QString("УД: X=%1 Y=%2 Высота=%3 м").arg(ud.x, 0, 'f', 1).arg(ud.y, 0, 'f', 1).arg(ud.height, 0, 'f', 0));
}

void MainWindow::onMeteoReceived(Data::Meteo meteo)
{
    m_telemetryTable->item(4, 4)->setText(QString("Ветер: %.0f м/с, Волнение: %1 баллов")
                                              .arg(meteo.windSpeed).arg(meteo.seaState));
    log(QString("Метео: ветер %.0f м/с, волнение %1 баллов").arg(meteo.windSpeed).arg(meteo.seaState));
}

