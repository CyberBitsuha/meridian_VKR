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
