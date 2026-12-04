#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QVector>
#include "simulation_engine.h"
#include <QString>
#include <QLabel>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include "../NetworkLib/interface/pm_cod.h"
#include "../NetworkLib/data/meteo.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    enum StageType {
        StageButton,
        StageTimed
    };


    struct Stage {
        QString name;
        QString time;
        QString buttonText;
        StageType type;
        int duration;

        Stage() : type(StageButton), duration(0) {}

        Stage(const QString &n, const QString&t, const QString &btn, StageType tp, int dur) {
            name = n, time = t, buttonText = btn, type = tp, duration = dur;
        }
    };

    QVector<Stage> m_stages;

    void logToConsole(const QString& message, const QColor& color);
    void logToConsole(const QString& message);

private slots:
    //void onTPPTimeCalculate(double time);
    //void onBARRTimeCalculate(double time);
    void onSimulationTimeUpdated(double time);
    void onTPPProgress(double elapsed, double total);
    void onBARRProgress(double elapsed, double total);
    void onUD500Progress(double elapsed, double total);
    void onUDTargetProgress(double elapsed, double total);
    void onReturnTPP2(double elapsed, double total);
    void onReturnNK(double elapsed, double total);
    void onTPP2Progress(double current, double total);
    void onReturnNKProgress(double current, double total);

    void onPauseClicked();

    void on_centralwidget_customContextMenuRequested(const QPoint &pos);

    void onStopClicked();

    void sendProcessStage(
        LocalData::StageModulation stage,
        LocalData::StatusModulation status);
    void onFlagDetected(Data::UpdateFlagDetected flag);

private:
    void setupConsolePanel();

    void setupCallbacks();
    void connectToServer();
    bool validateInput();
    bool validateCoordinates() const;
    void updateButtonsState();
    bool m_isInitialized = false;


    NetworkLib::Interface::PM_COD* m_client = nullptr;
    bool m_initialized = false;

    Data::Meteo m_currentMeteo;

    Ui::MainWindow *ui;
    DataManager m_dataManager;
    SimulationEngine m_engine;
    QLabel *info_text = nullptr;

    QTextEdit* m_consoleOutput;
    QTimer m_stageTimer;
    int m_currentStage;
    float m_tppTime = 0.0;
    float m_barrTime = 0.0;

    // Поля ввода для правого интерфейса
    QLineEdit *m_editBearing;   // Пеленг на цель
    QLineEdit *m_editCourseNK;  // Курс НК
    QLineEdit *m_editSpeedNK;   // Скорость НК
    QLineEdit *m_editSpeedRD;   // Скорость РД
    QLineEdit *m_editSpeedUD;   // Скорость УД
    QLineEdit* m_editSpeedBEKP;
    QLineEdit* m_editCourseBEKP;

    QLineEdit* m_editNKX;
    QLineEdit* m_editNKY;

    QLineEdit* m_editBEKPX;
    QLineEdit* m_editBEKPY;
    QPushButton* btnRestart;
    QPushButton* btnPause;
    QPushButton* btnStop;
    QPushButton* sendValuesButton;

    // Слот для обработки кнопки
    void onSendValuesClicked();

    Data::StatusModulation m_modulationStatus =
        Data::StatusModulation::AtTheStart;

    void setModulationStatus(Data::StatusModulation status);

    void initStages();
    void handleStage(int i);
    void setStageState(int row, QString state);
    void updateButtons();
    void startNextStage(int next);
    void onStageTimerFinished();
    int calculateStageTime(int stageIndex);
    int getCurrentActiveStage() const;

};

#endif // MAINWINDOW_H
