#include "mainwindow.h"
#include "simulation_engine.h"
#include "./ui_mainwindow.h"
#include <QPushButton>
#include <QTableWidgetItem>
#include <QColor>
#include <QVector>
#include <QFrame>
#include <QLabel>
#include <QDebug>
#include <QDateTime>
#include <QScrollBar>
#include <QTextEdit>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLineEdit>
#include <QSplitter>

static Data::NK ConvertNK(const NK& local)
{
    Data::NK net;

    net.state =
        static_cast<Data::State>(local.state);

    net.x = local.x;
    net.y = local.y;
    net.course = local.course;
    net.speed = local.speed;

    return net;
}

static Data::BEKP ConvertBEKP(const BEKP& local)
{
    Data::BEKP net;

    net.state =
        static_cast<Data::State>(local.state);

    net.x = local.x;
    net.y = local.y;
    net.course = local.course;
    net.speed = local.speed;
    net.hasBeenDetected = local.hasBeenDetected;

    return net;
}

static Data::RD ConvertRD(const RD& local)
{
    Data::RD net;

    net.state =
        static_cast<Data::StateRD>(local.state);

    net.x = local.x;
    net.y = local.y;
    net.course = local.course;
    net.speed = local.speed;
    net.height = local.height;

    return net;
}

static Data::UD ConvertUD(const UD& local)
{
    Data::UD net;

    net.state =
        static_cast<Data::StateUD>(local.state);

    net.x = local.x;
    net.y = local.y;
    net.course = local.course;
    net.speed = local.speed;
    net.height = local.height;

    return net;
}

static MainWindow* g_mainWindow = nullptr;

void customMessageHandler(QtMsgType type,
                          const QMessageLogContext &context,
                          const QString &msg)
{
    Q_UNUSED(type);
    Q_UNUSED(context);

    // Игнорируем шум
    if (msg.contains(""))
        return;

    if (msg.contains("TCP RX"))
        return;

    if (msg.contains("[P-UP]"))
        return;

    if (msg.contains("CONFIG PATH"))
        return;

    if (msg.contains("payloadSize"))
        return;

    if (g_mainWindow)
        g_mainWindow->logToConsole(msg);
}


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_dataManager()
    , m_engine(m_dataManager, this)
    , btnRestart(nullptr)
    , btnPause(nullptr)
    , btnStop(nullptr)
    , sendValuesButton(nullptr)
{
    ui->setupUi(this);


    m_currentMeteo = Data::Meteo{};
    m_currentMeteo.windSpeed = 5;
    m_currentMeteo.windDirection = 270;
    m_currentMeteo.seaState = 2;
    m_currentMeteo.cloudBase = 500;
    m_currentMeteo.visibility = 10000;

    QWidget* rightPanel = new QWidget(this);
    info_text = new QLabel(this);

    rightPanel->setMinimumWidth(600);
    rightPanel->setMaximumWidth(600);

    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);

    rightLayout->setContentsMargins(10,10,10,10);
    rightLayout->setSpacing(10);

    QHBoxLayout* topButtons = new QHBoxLayout;

    topButtons->setSpacing(10);
    topButtons->setStretch(0, 1);
    topButtons->setStretch(1, 1);
    topButtons->setStretch(2, 1);

    btnRestart = new QPushButton("Инициализация");
    btnPause = new QPushButton("Пауза");
    btnStop = new QPushButton("Завершить");
    sendValuesButton = new QPushButton("Отправить значения");

    connect(sendValuesButton, &QPushButton::clicked, this, &MainWindow::onSendValuesClicked);



    btnRestart->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    btnPause->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    btnStop->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    // Явно укажем максимальную высоту, чтобы они не росли ни при каких условиях
    // Устанавливаем фиксированную высоту побольше (например, 60 вместо 45)
    btnRestart->setFixedHeight(60);
    btnPause->setFixedHeight(60);
    btnStop->setFixedHeight(60);

    // Увеличим шрифт, чтобы текст был читаемым
    QString buttonFont = "font-size: 16px; font-weight: bold;";
    btnRestart->setStyleSheet(buttonFont);
    btnPause->setStyleSheet(buttonFont);
    btnStop->setStyleSheet(buttonFont);

    topButtons->addWidget(btnRestart);
    topButtons->addWidget(btnPause);
    topButtons->addWidget(btnStop);


    // 1. Создаем основной вертикальный слой для правой панели (если его еще нет)
    QVBoxLayout* topControlsLayout = new QVBoxLayout();

    // 2. Создаем сетку для полей ввода (то, что мы делали раньше)
    QGridLayout* inputGrid = new QGridLayout();

    inputGrid->setHorizontalSpacing(12);
    inputGrid->setVerticalSpacing(10);

    // =========================
    // НК
    // =========================

    m_editCourseNK = new QLineEdit;
    m_editCourseNK->setPlaceholderText("Курс НК");

    m_editSpeedNK = new QLineEdit;
    m_editSpeedNK->setPlaceholderText("Скорость НК");

    m_editNKX = new QLineEdit;
    m_editNKX->setPlaceholderText("X НК");

    m_editNKY = new QLineEdit;
    m_editNKY->setPlaceholderText("Y НК");

    // =========================
    // БЭК-П
    // =========================

    m_editBearing = new QLineEdit;
    m_editBearing->setPlaceholderText("Пеленг");

    m_editCourseBEKP = new QLineEdit;
    m_editCourseBEKP->setPlaceholderText("Курс БЭК-П");

    m_editSpeedBEKP = new QLineEdit;
    m_editSpeedBEKP->setPlaceholderText("Скорость БЭК-П");

    m_editBEKPX = new QLineEdit;
    m_editBEKPX->setPlaceholderText("X БЭК-П");

    m_editBEKPY = new QLineEdit;
    m_editBEKPY->setPlaceholderText("Y БЭК-П");

    // =========================
    // РД / УД
    // =========================

    m_editSpeedRD = new QLineEdit;
    m_editSpeedRD->setPlaceholderText("Скорость РД");

    m_editSpeedUD = new QLineEdit;
    m_editSpeedUD->setPlaceholderText("Скорость УД");

    // =====================================================
    // РАЗМЕЩЕНИЕ В GRID
    // =====================================================

    // =========================
    // НК
    // =========================

    // =====================================================
    // РАЗМЕЩЕНИЕ В GRID
    // =====================================================

    // =========================
    // НК
    // =========================

    inputGrid->addWidget(new QLabel("X НК:"), 0, 0);
    inputGrid->addWidget(m_editNKX, 0, 1);

    inputGrid->addWidget(new QLabel("Y НК:"), 0, 2);
    inputGrid->addWidget(m_editNKY, 0, 3);

    inputGrid->addWidget(new QLabel("Курс НК:"), 1, 0);
    inputGrid->addWidget(m_editCourseNK, 1, 1);

    inputGrid->addWidget(new QLabel("Скорость НК:"), 1, 2);
    inputGrid->addWidget(m_editSpeedNK, 1, 3);

    // =========================
    // ПЕЛЕНГ
    // =========================

    inputGrid->addWidget(new QLabel("Пеленг на цель:"), 2, 0);
    inputGrid->addWidget(m_editBearing, 2, 1);

    // =========================
    // БЭК-П
    // =========================

    inputGrid->addWidget(new QLabel("X БЭК-П:"), 3, 0);
    inputGrid->addWidget(m_editBEKPX, 3, 1);

    inputGrid->addWidget(new QLabel("Y БЭК-П:"), 3, 2);
    inputGrid->addWidget(m_editBEKPY, 3, 3);

    inputGrid->addWidget(new QLabel("Курс БЭК-П:"), 4, 0);
    inputGrid->addWidget(m_editCourseBEKP, 4, 1);

    inputGrid->addWidget(new QLabel("Скорость БЭК-П:"), 4, 2);
    inputGrid->addWidget(m_editSpeedBEKP, 4, 3);

    // =========================
    // РД / УД
    // =========================

    inputGrid->addWidget(new QLabel("Скорость РД:"), 5, 0);
    inputGrid->addWidget(m_editSpeedRD, 5, 1);

    inputGrid->addWidget(new QLabel("Скорость УД:"), 5, 2);
    inputGrid->addWidget(m_editSpeedUD, 5, 3);

    // 3. Создаем кнопку
    QPushButton* sendButton = new QPushButton("Отправить значения");
    sendButton->setMinimumHeight(40);
    connect(sendButton, &QPushButton::clicked, this, &MainWindow::onSendValuesClicked);


    // 5. ВАЖНО: Добавляем этот слой в главный макет окна
    // Если у тебя правая панель находится внутри другого виджета (например, rightWidgetLayout):
    // ui->rightWidgetLayout->addLayout(topControlsLayout);

    sendButton->setMinimumHeight(50); // Сделаем чуть выше


    m_consoleOutput = new QTextEdit(this);

    m_consoleOutput->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);

    m_consoleOutput->setReadOnly(true);

    m_consoleOutput->setStyleSheet(
        "QTextEdit {"
        "background-color: #1e1e1e;"
        "color: #00ff00;"
        "font-family: Consolas;"
        "font-size: 12px;"
        "border: 1px solid #444;"
        "}"
        );

    QWidget* topControlsWidget = new QWidget;

    topControlsWidget->setLayout(topControlsLayout);

    topControlsLayout->setContentsMargins(0,0,0,0);

    topControlsLayout->addLayout(topButtons);
    topControlsLayout->addLayout(inputGrid);
    topControlsLayout->addWidget(sendButton);

    topControlsWidget->setFixedHeight(420); // Эта "пружина" вытолкнет кнопки вверх и заберет лишнее место

    QSplitter* verticalSplitter =
        new QSplitter(Qt::Vertical);

    verticalSplitter->addWidget(topControlsWidget);
    verticalSplitter->addWidget(m_consoleOutput);

    verticalSplitter->setStretchFactor(0, 0);
    verticalSplitter->setStretchFactor(1, 1);
    verticalSplitter->setCollapsible(0, false);
    verticalSplitter->setCollapsible(1, false);

    QList<int> sizes;
    sizes << 200 << 600;
    verticalSplitter->setSizes(sizes);


    rightLayout->addWidget(verticalSplitter);

    topControlsWidget->setMinimumHeight(420);

    ui->horizontalLayout_4->addWidget(rightPanel);


    g_mainWindow = this;
    //qInstallMessageHandler(customMessageHandler);

    ui->tableStages->setColumnCount(4);
    ui->tableStages->setSelectionMode(QAbstractItemView::NoSelection);
    //ui->tableStages->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableStages->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    ui->tableStages->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->tableStages->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    ui->tableStages->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    ui->tableStages->setColumnHidden(0,true);
    ui->tableStages->setWordWrap(false);

    QStringList headers;
    headers << "№" << "Состояние" << "Время" << "Команда";
    ui->tableStages->setHorizontalHeaderLabels(headers);

    initStages();

    int rowHeight = 40;
    for (int i = 0; i < ui->tableStages->rowCount(); ++i)
        ui->tableStages->setRowHeight(i, rowHeight);

    updateButtons();

    connect(&m_stageTimer, &QTimer::timeout, this, [=]() {
        onStageTimerFinished();
    });

    connect(&m_engine, &SimulationEngine::timeUpdated,this, &MainWindow::onSimulationTimeUpdated);

    connect(&m_engine,
            &SimulationEngine::logMessage,
            this,
            static_cast<void (MainWindow::*)(const QString&)>(&MainWindow::logToConsole));


    connect(
        &m_engine,
        &SimulationEngine::processStageChanged,
        this,
        &MainWindow::sendProcessStage);

    connect(
        &m_engine,
        &SimulationEngine::rdDataChanged,
        this,
        [this]()
        {
            if (!m_client || !m_client->isConnected())
                return;

            Data::RD rd =
                ConvertRD(m_dataManager.GetRD());

            bool ok =
                m_client->sendRD(rd);

            if (!ok)
            {
                logToConsole(
                    "Ошибка обновления RD",
                    QColor("#e74c3c"));
            }
        });

    connect(&m_engine,
            &SimulationEngine::bekpDataChanged,
            this,
            [this]()
            {
                if (!m_client || !m_client->isConnected())
                    return;

                Data::BEKP bekp =
                    ConvertBEKP(m_dataManager.GetBEKP());

                bool ok = m_client->sendBEKP(bekp);

                if (!ok)
                {
                    logToConsole(
                        "Ошибка обновления BEKP",
                        QColor("#e74c3c"));
                }
            });



    connect(&m_engine,
            &SimulationEngine::udDataChanged,
            this,
            [this]()
            {
                if (!m_client || !m_client->isConnected())
                    return;

                Data::UD ud =
                    ConvertUD(m_dataManager.GetUD());

                m_client->sendUD(ud);
            });

    connect(&m_engine, &SimulationEngine::tppProgress,
            this, &MainWindow::onTPPProgress);

    connect(&m_engine, &SimulationEngine::barrProgress,
            this, &MainWindow::onBARRProgress);
    connect(&m_engine, &SimulationEngine::reachedTPP, this, [this]() {

        int currentActiveStage = getCurrentActiveStage();

        if (currentActiveStage == 7) {
            setStageState(7, "done");
            startNextStage(8);
        } else if (currentActiveStage == 24) {
            setStageState(24, "done");
            startNextStage(25);
        }
    });

    connect(&m_engine, &SimulationEngine::reachedTbarr, this, [this]() {
        if (m_currentStage == 10) {
            setStageState(10, "done");
            startNextStage(11);
        }
    });
    connect(&m_engine, &SimulationEngine::udProgressTo500,
            this, &MainWindow::onUD500Progress);

    connect(&m_engine, &SimulationEngine::reached500m, this, [this]() {
        if (m_currentStage == 18) {
            setStageState(18, "done");

            m_currentStage = 19;
            setStageState(19, "active");

            QTimer::singleShot(2000, this, [this]() {
                setStageState(19, "done");
                startNextStage(20);
            });
        }
    });


    connect(&m_engine, &SimulationEngine::udProgressToTarget,
            this, &MainWindow::onUDTargetProgress);

    connect(&m_engine, &SimulationEngine::targetDestroyedSignal, this, [this]() {
        if (m_currentStage == 20) {

            m_engine.correctCY();

            setStageState(20, "done");
            startNextStage(21);
        }
    });

    connect(&m_engine, &SimulationEngine::returnProgressTPP2,
            this, &MainWindow::onReturnTPP2);

    connect(&m_engine, &SimulationEngine::returnProgressNK,
            this, &MainWindow::onReturnNK);

    connect(&m_engine, &SimulationEngine::reachedTPP2, this, [this]() {
        if (m_currentStage == 24) {
            setStageState(24, "done");
            startNextStage(25);
        }
    });

    connect(&m_engine, &SimulationEngine::reachedNK, this, [this]() {
        if (m_currentStage == 25) {
            setStageState(25, "done");
            m_engine.reportRDReturned();
            m_engine.stopSimulationTime();

            QTimer::singleShot(1000,this,[this](){
                startNextStage(26);
            });
        }

    });

    resize(1200, 800);



    connect(&m_engine, &SimulationEngine::reachedTPP, this, [this]() {
        logToConsole("РД достиг ТПП", QColor("#27ae60"));
    });

    connect(&m_engine, &SimulationEngine::reachedTbarr, this, [this]() {
        logToConsole("РД достиг точки барражирования", QColor("#27ae60"));
    });


    connect(&m_engine, &SimulationEngine::reached500m, this, [this]() {
        logToConsole("УД достиг 500м", QColor("#27ae60"));
    });

    //уд уничтожил цель
    connect(&m_engine, &SimulationEngine::targetDestroyedSignal, this, [this]() {
        logToConsole("Цель уничтожена", QColor("#27ae60"));
    });

    connect(&m_engine, &SimulationEngine::reachedTPP2, this, [this]() {
        logToConsole("РД достиг ТПП2", QColor("#27ae60"));
    });

    connect(&m_engine, &SimulationEngine::reachedNK, this, [this]() {
        logToConsole("РД достиг НК", QColor("#27ae60"));
    });

    connect(btnPause, &QPushButton::clicked,
            this, &MainWindow::onPauseClicked);

    connect(btnStop,
            &QPushButton::clicked,
            this,
            &MainWindow::onStopClicked);


    connect(btnRestart, &QPushButton::clicked, this, [=]()
            {
                if (!m_client || !m_client->isConnected())
                {
                    logToConsole("Нет подключения к серверу", QColor("#e74c3c"));
                    return;
                }

                // Собираем данные для инициализации
                m_dataManager.UpdateNKState(static_cast<int8_t>(LocalData::State::Exists_MarchingSpeed));
                m_dataManager.UpdateBEKPState(static_cast<int8_t>(LocalData::State::Exists_MarchingSpeed));

                Data::NK nk = ConvertNK(m_dataManager.GetNK());
                Data::BEKP bekp = ConvertBEKP(m_dataManager.GetBEKP());

                // Отправляем инициализацию
                bool ok = m_client->sendInitialization(nk, bekp, m_currentMeteo);

                if (ok)
                {
                    m_isInitialized = true;  // Устанавливаем флаг успешной инициализации
                    btnRestart->setEnabled(false);  // Отключаем кнопку
                    logToConsole("Инициализация отправлена", QColor("#27ae60"));
                }
                else
                {
                    logToConsole("Ошибка отправки инициализации", QColor("#e74c3c"));
                }
            });




    connectToServer();
    updateButtonsState();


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
        + "/config_P_UP.json";

    qDebug() << "CONFIG PATH =" << configPath;

    if (!m_client->initialize(configPath))
    {
        logToConsole("Ошибка initialize()");
        return;
    }

    logToConsole("PM_COD initialized");

    if (!m_client->connectToServer())
    {
        logToConsole("Ошибка connectToServer()");
        return;
    }

    logToConsole("Подключение выполнено");
}

void MainWindow::setupCallbacks()
{
    if (!m_client)
        return;

    NetworkLib::Interface::ClientCallbacks cb;

    cb.onConnected = [this]()
    {
        QTimer::singleShot(0, [this]()
                           {
                               logToConsole("Подключено к серверу");
                           });
    };

    cb.onDisconnected = [this]()
    {
        QTimer::singleShot(0, [this]()
                           {
                               logToConsole("Отключено от сервера");
                           });
    };

    cb.onError = [this](const QString& error)
    {
        QTimer::singleShot(0, [this, error]()
                           {
                               logToConsole("Ошибка: " + error);
                           });
    };

    cb.onFlagDetected =
        [this](const Data::UpdateFlagDetected& flag)
    {
        QMetaObject::invokeMethod(
            this,
            "onFlagDetected",
            Q_ARG(Data::UpdateFlagDetected, flag));
    };

    cb.onTelemetryReceived =
        [this](const Data::TelemetryUpdate& update)
    {
        QTimer::singleShot(0,
                           [this, update]()
                           {
                               QString typeName = "UNKNOWN";

                               switch (update.type)
                               {
                               case Data::EntityType::NK:
                               {
                                   typeName = "NK";

                                   m_dataManager.UpdateNKPosition(
                                       update.x,
                                       update.y);




                                   break;
                               }

                               case Data::EntityType::BEKP:
                               {
                                   typeName = "BEKP";

                                   m_dataManager.UpdateBEKPPosition(
                                       update.x,
                                       update.y);

                                   break;
                               }

                               case Data::EntityType::PD:
                               {
                                   typeName = "RD";

                                   m_dataManager.UpdateRDPosition(
                                       update.x,
                                       update.y);

                                   break;
                               }

                               case Data::EntityType::UD:
                               {
                                   typeName = "UD";

                                   m_dataManager.UpdateUDPosition(
                                       update.x,
                                       update.y);

                                   break;
                               }
                               }


                           });
    };

    m_client->setCallbacks(cb);
}
void MainWindow::sendProcessStage(
    LocalData::StageModulation stage,
    LocalData::StatusModulation status)
{
    if (!m_client || !m_client->isConnected())
        return;

    Data::Process process{};

    process.stage =
        static_cast<Data::StageModulation>(stage);

    process.status =
        static_cast<Data::StatusModulation>(status);

    process.mode =
        Data::ExecutionMode::Continuous;

    process.mTime =
        static_cast<uint32_t>(m_engine.getSimulationTime());

    bool ok = m_client->sendProcess(process);
    if (ok)
    {
        logToConsole(
            "PROCESS отправлен",
            QColor("#27ae60"));

        // =========================
        // Отправка RD при старте
        // =========================

        if (stage ==
            LocalData::StageModulation::LaunchPD)
        {
            Data::RD rd =
                ConvertRD(m_dataManager.GetRD());

            bool rdOk =
                m_client->sendRD(rd);

            if (rdOk)
            {
                logToConsole(
                    "RD отправлен в БД",
                    QColor("#27ae60"));
            }
            else
            {
                logToConsole(
                    "Ошибка отправки RD",
                    QColor("#e74c3c"));
            }
        }
    }

    if (!ok)
    {
        logToConsole(
            "Ошибка отправки PROCESS",
            QColor("#e74c3c"));

        return;
    }

    logToConsole(
        "PROCESS отправлен",
        QColor("#27ae60"));

    // ДОПОЛНИТЕЛЬНАЯ ОТПРАВКА

    // reportRDReady
    if (stage ==
            LocalData::StageModulation::PreparingForTheLaunchPD
        &&
        status ==
            LocalData::StatusModulation::Completed)
    {
        Data::RD rd =
            ConvertRD(m_dataManager.GetRD());

        bool rdOk =
            m_client->sendRD(rd);

        if (rdOk)
        {
            logToConsole(
                "RD отправлен в БД",
                QColor("#27ae60"));
        }
    }
    if (stage ==
            LocalData::StageModulation::LaunchPD
        &&
        status ==
            LocalData::StatusModulation::InProgress)
    {
        Data::RD rd =
            ConvertRD(m_dataManager.GetRD());

        bool rdOk =
            m_client->sendRD(rd);

        if (rdOk)
        {
            logToConsole(
                "RD стартовал",
                QColor("#27ae60"));
        }
    }
}

void MainWindow::logToConsole(const QString& message, const QColor& color)
{
    if (!m_consoleOutput)
        return;

    QString timestamp =
        QDateTime::currentDateTime().toString("hh:mm:ss");

    QString safeMessage =
        message.toHtmlEscaped();

    QString html =
        QString("<span style='color:%1;'>[%2] %3</span>")
            .arg(color.name())
            .arg(timestamp)
            .arg(safeMessage);

    m_consoleOutput->append(html);

    QScrollBar* scrollBar =
        m_consoleOutput->verticalScrollBar();

    scrollBar->setValue(scrollBar->maximum());
}

void MainWindow::logToConsole(const QString& message)
{
    logToConsole(message, QColor("#3498db"));

}

void MainWindow::updateButtonsState()
{
    bool simulationStarted =
        (m_modulationStatus == Data::StatusModulation::InProgress) ||
        (m_modulationStatus == Data::StatusModulation::Pause);

    btnStop->setEnabled(simulationStarted);
    btnPause->setEnabled(simulationStarted);


    sendValuesButton->setEnabled(m_isInitialized && !simulationStarted);

}



int MainWindow::getCurrentActiveStage() const
{
    return m_currentStage;
}
void MainWindow::initStages()
{

    m_stages.clear();

    m_stages.append(Stage("НК следует по маршруту", "Ожидание", "Обнаружено излучение StarLink", StageButton, 0));
    m_stages.append(Stage("Доклад КБЧ", "Ожидание", "Доклад", StageButton, 0));
    m_stages.append(Stage("Команда КК на подготовку РД", "Ожидание", "Подготовить РД", StageButton, 0));
    m_stages.append(Stage("Расчет ТПП1", "2 сек", "", StageTimed, 2000));
    m_stages.append(Stage("Доклад РП о готовности РД", "Ожидание", "Готовность РД", StageButton, 0));
    m_stages.append(Stage("Команда КК на старт РД", "Ожидание", "Команда", StageButton, 0));
    m_stages.append(Stage("РП поднимает РД", "Ожидание", "Старт РД", StageButton, 0));
    m_stages.append(Stage("Вывод РД в ТПП1", "[_______]", "", StageTimed, -1));
    m_stages.append(Stage("О-УБПЛА принял управление РД", "2 сек", "", StageTimed, 2000));
    m_stages.append(Stage("Расчет Тб", "2 сек", "", StageTimed, 2000));
    m_stages.append(Stage("Вывод РД в Тб", "[_______]", "", StageTimed, -1));
    m_stages.append(Stage("Включение видеокамеры", "Ожидание", "Включить камеру", StageButton, 0));
    m_stages.append(Stage("Визуальное обнаружение цели", "Ожидание", "Обнаружить цель", StageTimed, -1));
    m_stages.append(Stage("Захват цели", "Ожидание", "Захват", StageButton, 0));
    m_stages.append(Stage("Команда КК на подготовку УД", "Ожидание", "Подготовить УД", StageButton, 0));
    m_stages.append(Stage("Доклад РП о готовности УД", "Ожидание", "Готовность УД", StageButton, 0));
    m_stages.append(Stage("Команда КК на старт УД", "Ожидание", "Подготовить УД", StageButton, 0));
    m_stages.append(Stage("РП поднимает УД", "Ожидание", "Старт УД", StageButton, 0));
    m_stages.append(Stage("Движение УД по курсу", "[_______]", "", StageTimed, -1));
    m_stages.append(Stage("Дрон достиг 500м от цели", "1 сек", "", StageTimed, -1));
    m_stages.append(Stage("Выход на цель", "[_______]", "", StageTimed, -1));
    m_stages.append(Stage("Доклад об КБЧ уничтожении", "Ожидание", "Доклад", StageButton, 0));
    m_stages.append(Stage("Команда КК на возврат РД", "Ожидание", "Команда", StageButton, 0));
    m_stages.append(Stage("Расчет ТПП2", "2 сек", "", StageTimed, 2000));
    m_stages.append(Stage("Вывод РД в ТПП2", "[_______]", "", StageTimed, -1));
    m_stages.append(Stage("РД прибыл на НК", "[_______]", "", StageTimed,-1));
    m_stages.append(Stage("Конец симуляции", "[_______]", "", StageTimed, 1000));

    ui->tableStages->setRowCount(m_stages.size());

    ui->tableStages->setRowCount(m_stages.size());

    for (int i = 0; i <m_stages.size(); i++)
    {
        QTableWidgetItem* numberItem = new QTableWidgetItem(QString::number(i+1));
        numberItem->setTextAlignment(Qt::AlignCenter);
        ui->tableStages->setItem(i, 0, numberItem);
        ui->tableStages->item(i,0)->setBackground(Qt::white);

        // Создаём «квадратик» для колонки Состояние
        QFrame* frame = new QFrame();
        frame->setFrameShape(QFrame::Box);
        frame->setLineWidth(1);
        frame->setStyleSheet("background-color: white; border: 1px solid gray; border-radius: 4px;");

        QLabel* label = new QLabel(m_stages[i].name, frame);
        label->setAlignment(Qt::AlignCenter);

        QVBoxLayout* layout = new QVBoxLayout(frame);
        layout->addWidget(label);
        layout->setContentsMargins(0,0,0,0);
        frame->setLayout(layout);

        ui->tableStages->setCellWidget(i, 1, frame);

        QTableWidgetItem* timeItem = new QTableWidgetItem(m_stages[i].time);
        timeItem->setTextAlignment(Qt::AlignCenter);
        ui->tableStages->setItem(i, 2, timeItem);
        ui->tableStages->item(i,2)->setBackground(Qt::white);

        if (!m_stages[i].buttonText.isEmpty())
        {
            QPushButton *btn = new QPushButton(m_stages[i].buttonText);
            btn->setStyleSheet("background-color: white; border-radius: 4px;");
            ui->tableStages->setCellWidget(i, 3, btn);

            connect(btn, &QPushButton::clicked, this, [=]() {
                handleStage(i);
            });
        }
        else
        {

            QTableWidgetItem *emptyItem = new QTableWidgetItem();
            ui->tableStages->setItem(i, 3, emptyItem);
        }

        setStageState(i, "wait");
    }
    ui->tableStages->setColumnWidth(0,40);
    ui->tableStages->setColumnWidth(2,200);
}

void MainWindow::setStageState(int row, QString state)
{
    QColor pastelGreen(144, 238, 144);
    QColor pastelButtonGreen(124, 205, 124);
    QColor lightGray(220, 220, 220);

    QColor colorNumber, colorTime;
    QString buttonStyle;

    if (state == "wait") {
        colorNumber = lightGray;
        colorTime   = lightGray;
        buttonStyle = "background-color: lightGray; border-radius: 4px;";
    }
    else if (state == "active") {
        colorNumber = Qt::white;
        colorTime   = Qt::white;
        buttonStyle = "background-color: orange; border-radius: 4px;";
    }
    else if (state == "done") {
        colorNumber = pastelGreen;
        colorTime   = pastelGreen;
        buttonStyle = QString("background-color: rgb(%1,%2,%3); border-radius: 4px;")
                          .arg(pastelButtonGreen.red())
                          .arg(pastelButtonGreen.green())
                          .arg(pastelButtonGreen.blue());
    }

    // Колонка №
    if (auto item = ui->tableStages->item(row, 0)) item->setBackground(colorNumber);
    // Колонка Время
    if (auto item = ui->tableStages->item(row, 2)) item->setBackground(colorTime);

    // Квадратик состояния
    if (auto frame = qobject_cast<QFrame*>(ui->tableStages->cellWidget(row, 1)))
    {
        if (state == "wait")
            frame->setStyleSheet("background-color: lightGray; border: 1px solid gray; border-radius: 4px;");
        else if (state == "active")
            frame->setStyleSheet("background-color: lightblue; border: 1px solid gray; border-radius: 4px;");
        else
            frame->setStyleSheet(QString("background-color: rgb(%1,%2,%3); border: 1px solid gray; border-radius: 4px;")
                                     .arg(pastelGreen.red())
                                     .arg(pastelGreen.green())
                                     .arg(pastelGreen.blue()));
    }

    // Кнопка или колонка "Команда"
    if (auto btn = qobject_cast<QPushButton*>(ui->tableStages->cellWidget(row, 3)))
    {
        btn->setStyleSheet(buttonStyle);

        btn->setEnabled(state == "active");
    }
    else
    {
        if (auto item = ui->tableStages->item(row, 3))
        {
            if (state == "wait")
                item->setBackground(lightGray);
            else if (state == "done")
                item->setBackground(pastelGreen);
            else // active
                item->setBackground(Qt::white);
        }
    }
}

void MainWindow::handleStage(int i)
{
    // Если нажали кнопку, значит стадия ТОЧНО завершена
    setStageState(i, "done");

    // Выполняем специфическое действие движка
    switch(i)
    {
    case 0:
    {
        float bearing = m_dataManager.GetBEKP().bearing;

        m_engine.detectStarLink(bearing);

        // ===== СТАРТ СИМУЛЯЦИИ В БД =====
        if (m_client && m_client->isConnected())
        {
            Data::Process process{};

            process.status =
                Data::StatusModulation::InProgress;

            process.stage =
                Data::StageModulation::EnteringDefaultParameters;

            process.mode =
                Data::ExecutionMode::Continuous;

            process.mTime = 100;

            bool ok =
                m_client->sendProcess(process);

            if (ok)
            {
                logToConsole(
                    "PROCESS отправлен: старт симуляции",
                    QColor("#27ae60"));
            }
            else
            {
                logToConsole(
                    "Ошибка отправки PROCESS",
                    QColor("#e74c3c"));
            }
        }

        break;
    }
    case 1: m_engine.reportStarLinkDetected(); break;
    case 2: m_engine.commandPrepareRD(); break;
    case 4: m_engine.reportRDReady(); break;
    case 5: m_engine.commandStartRD(); break;
    case 6 : m_engine.RPStartRD(); break;
    case 11: m_engine.enableCamera(); break;
    case 12: m_engine.detectTargetVisual(); break;
    case 13: m_engine.lockTarget(); break;
    case 14: m_engine.commandPrepareUD(); break;
    case 15: m_engine.reportUDReady(); break;
    case 16: m_engine.commandStartUD(); break;
    case 17: m_engine.RPStartUD(); break;
    case 21: m_engine.correctCY(); break;
    case 22: m_engine.reportTargetDestroyed(); break;
    }

    // Идем к следующей стадии
    startNextStage(i + 1);
}

void MainWindow::updateButtons()
{
    int rows = ui->tableStages->rowCount();
    bool lastDone = true;

    for (int i = 0; i < rows; i++)
    {
        QTableWidgetItem* item = ui->tableStages->item(i, 0);
        bool isDone = item && item->background().color() == QColor(144, 238, 144);

        if (!isDone && lastDone)
        {
            setStageState(i, "active");
            lastDone = false;
        }
        else if (isDone)
        {
            setStageState(i, "done");
        }
        else
        {
            setStageState(i, "wait");
        }
    }
}

void MainWindow::startNextStage(int next) {
    if (next >= m_stages.size()) return;

    if (m_modulationStatus == Data::StatusModulation::AtTheStart)
    {
        setModulationStatus(Data::StatusModulation::InProgress);
    }

    m_stageTimer.stop();
    m_currentStage = next;

    auto& stage = m_stages[next];
    setStageState(next, "active");

    if (stage.type == StageTimed) {
        // Логика движка
        switch(next) {
        case 8: {
            m_engine.handoverRDToOperator();
            m_dataManager.UpdateRDState(
                static_cast<int8_t>(LocalData::StateRD::InTPP1));
            if (m_client && m_client->isConnected())
            {
                Data::RD rd = ConvertRD(m_dataManager.GetRD());
                m_client->sendRD(rd);
            }

            break;
        }
        case 9:
        {
            m_engine.calculatePatrolPoint();
            m_dataManager.UpdateRDState(
                static_cast<int8_t>(LocalData::StateRD::GoToTB));
            if (m_client && m_client->isConnected())
            {
                Data::RD rd = ConvertRD(m_dataManager.GetRD());
                m_client->sendRD(rd);
            }
            break;
        }
        case 10: m_engine.startTbarrTracking(); break;
        }

        // Если стадия бесконечная  выход
        // Запуск автоматических таймеров для 24 и 25 полей
        if (next == 24) {
            m_engine.startTPP2Timer(); // или как у тебя называется запуск timer_tpp2
        }
        else if (next == 25) {
            m_engine.startReturnNKTimer(); // запуск timer_return_nk
        }
        else if (next == 26) {
            double totalTime = m_engine.getSimulationTime();
            int min = static_cast<int>(totalTime)/60;
            int sec = static_cast<int>(totalTime)%60;
            logToConsole(QString("Конец симуляции, общее время: %1 мин %2 сек").arg(min).arg(sec,2,10, QChar('0')), QColor("#f39c12") );
            if (m_client && m_client->isConnected())
            {
                Data::Process process{};

                process.status =
                    Data::StatusModulation::Completed;

                process.stage =
                    Data::StageModulation::BoardingPD;
                // либо твоя финальная стадия

                process.mode =
                    Data::ExecutionMode::Continuous;

                process.mTime =
                    static_cast<int>(totalTime);

                bool ok =
                    m_client->sendProcess(process);

                if (ok)
                {
                    logToConsole(
                        "PROCESS отправлен: симуляция завершена",
                        QColor("#27ae60"));
                }
                else
                {
                    logToConsole(
                        "Ошибка отправки финального PROCESS",
                        QColor("#e74c3c"));
                }
            }
        }

        // Добавляем 24 и 25 в список этапов, которые не ждут нажатия кнопки (автоматические)
        if (next == 7 || next == 10 || next == 18 || next == 19 || next == 20 || next == 24 || next == 25) {
            return;
        }
        // Запуск обычного таймера задержки
        int duration = stage.duration;
        if (duration < 0) duration = calculateStageTime(next);
        m_stageTimer.start(duration);
    }
}

QString formatTime(double t)
{
    int min = static_cast<int>(t) / 60;
    int sec = static_cast<int>(t) % 60;
    return QString("%1:%2").arg(min).arg(sec, 2, 10, QChar('0'));
}


void MainWindow::onStageTimerFinished()
{
    m_stageTimer.stop();

    setStageState(m_currentStage, "done");

    startNextStage(m_currentStage + 1);
}


int MainWindow::calculateStageTime(int stageIndex)
{
    //m_tppTime = 10.0;
    //m_barrTime = 10.0;
    switch(stageIndex)
    {
    case 3: return 2000;  // Расчет ТПП1
    case 8: return 2000;  // О-УБПЛА принял управление
    case 9: return 2000;  // Расчет Тб
    case 24: break;


    default: return 1000;
    }
}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onSimulationTimeUpdated(double timeSeconds)
{
    int minutes = static_cast<int>(timeSeconds) / 60;
    int seconds = static_cast<int>(timeSeconds) % 60;

    QString timeStr = QString("%1:%2")
                          .arg(minutes)
                          .arg(seconds, 2, 10, QChar('0'));

    // например в последнюю строку "tобщее"
    if (auto item = ui->tableStages->item(26, 2)) {
        item->setText(timeStr);
    }
}

void MainWindow::onTPPProgress(double elapsed, double total)
{
    QString text = formatTime(elapsed);

    if (auto item = ui->tableStages->item(7, 2)) {
        item->setText(text);
    }
}

void MainWindow::onBARRProgress(double elapsed, double total)
{
    QString text = formatTime(elapsed);

    if (auto item = ui->tableStages->item(10, 2)) {
        item->setText(text);
    }
}

void MainWindow::onUD500Progress(double elapsed, double total)
{
    ui->tableStages->item(18, 2)->setText(formatTime(elapsed));
}

void MainWindow::onUDTargetProgress(double elapsed, double total)
{
    ui->tableStages->item(20, 2)->setText(formatTime(elapsed));
}
void MainWindow::onReturnTPP2(double elapsed, double total)
{
    ui->tableStages->item(24, 2)->setText(formatTime(elapsed));
}

void MainWindow::onReturnNK(double elapsed, double total)
{
    ui->tableStages->item(25, 2)->setText(formatTime(elapsed));
}
void MainWindow::onTPP2Progress(double current, double total)
{
    if (ui->tableStages->item(23, 1)) {
        ui->tableStages->item(23, 1)->setText(QString::number(current, 'f', 1) + " сек");
    }
}

// Слот для обновления таймера 25 этапа
void MainWindow::onReturnNKProgress(double current, double total)
{
    if (ui->tableStages->item(24, 1)) {
        ui->tableStages->item(24, 1)->setText(QString::number(current, 'f', 1) + " сек");
    }
}


void MainWindow::on_centralwidget_customContextMenuRequested(const QPoint &pos)
{

}

bool MainWindow::validateCoordinates() const {
    // Получаем значения координат
    double nkX = m_editNKX->text().toDouble();
    double nkY = m_editNKY->text().toDouble();
    double bekpX = m_editBEKPX->text().toDouble();
    double bekpY = m_editBEKPY->text().toDouble();

    // Проверяем, заполнены ли все поля
    if (!m_editNKX->text().isEmpty() &&
        !m_editNKY->text().isEmpty() &&
        !m_editBEKPX->text().isEmpty() &&
        !m_editBEKPY->text().isEmpty()) {
        // Возвращаем true, если координаты не совпадают
        return !(nkX == bekpX && nkY == bekpY);
    }

    // Если поля пустые - считаем валидными
    return true;
}

bool MainWindow::validateInput() {
    auto validateAngle = [](QLineEdit* edit) -> bool {
        if (edit->text().isEmpty()) return true;
        double value = edit->text().toDouble();
        return value >= -180 && value <= 360;
    };

    auto validateSpeed = [](QLineEdit* edit) -> bool {
        if (edit->text().isEmpty()) return true;
        double value = edit->text().toDouble();
        return value >= 0 && value <= 30;
    };

    bool isValid =
        validateAngle(m_editBearing) && // Пеленг
        validateAngle(m_editCourseNK) && // Курс НК
        validateAngle(m_editCourseBEKP) && // Курс БЭК-П
        validateSpeed(m_editSpeedNK) && // Скорость НК
        validateSpeed(m_editSpeedBEKP) && // Скорость БЭК-П
        validateCoordinates(); // Проверка координат

    return isValid;
}



void MainWindow::onSendValuesClicked()
{
    if (!m_isInitialized || m_modulationStatus == Data::StatusModulation::InProgress) {
        logToConsole("Отправка значений запрещена", QColor("#e74c3c"));
        return;
    }

    if (!validateInput()) {
        logToConsole("Ошибка: неверные входные данные!", QColor("#e74c3c"));

        if (!validateCoordinates()) {
            m_editNKX->setStyleSheet("border: 1px solid red;");
            m_editNKY->setStyleSheet("border: 1px solid red;");
            m_editBEKPX->setStyleSheet("border: 1px solid red;");
            m_editBEKPY->setStyleSheet("border: 1px solid red;");
        }

        return;
    }
    const auto& currentNK = m_dataManager.GetNK();
    const auto& currentRD = m_dataManager.GetRD();
    const auto& currentUD = m_dataManager.GetUD();
    const auto& currentBEKP = m_dataManager.GetBEKP();

    // 2. Считываем данные. Если поле пустое, используем старое/дефолтное значение.

    // Пеленг на цель
    float bearing = m_editBearing->text().isEmpty() ?
                        currentBEKP.bearing : m_editBearing->text().toFloat();

    // Курс НК
    float courseNK = m_editCourseNK->text().isEmpty() ?
                         currentNK.course : m_editCourseNK->text().toFloat();

    // Скорость НК
    float speedNK = m_editSpeedNK->text().isEmpty() ?
                        currentNK.speed : m_editSpeedNK->text().toFloat();

    // Скорость РД
    float speedRD = m_editSpeedRD->text().isEmpty() ?
                        currentRD.speed : m_editSpeedRD->text().toFloat();

    // Скорость УД
    float speedUD = m_editSpeedUD->text().isEmpty() ?
                        currentUD.speed : m_editSpeedUD->text().toFloat();
    // Скорость БЭК-П
    float speedBEKP = m_editSpeedBEKP->text().isEmpty() ?
                          currentBEKP.speed :
                          m_editSpeedBEKP->text().toFloat();

    // Курс БЭК-П
    float courseBEKP = m_editCourseBEKP->text().isEmpty() ?
                           currentBEKP.course :
                           m_editCourseBEKP->text().toFloat();

    // Координаты НК
    float nkX = m_editNKX->text().isEmpty() ?
                    currentNK.x :
                    m_editNKX->text().toFloat();

    float nkY = m_editNKY->text().isEmpty() ?
                    currentNK.y :
                    m_editNKY->text().toFloat();

    // Координаты БЭК-П
    float bekpX = m_editBEKPX->text().isEmpty() ?
                      currentBEKP.x :
                      m_editBEKPX->text().toFloat();

    float bekpY = m_editBEKPY->text().isEmpty() ?
                      currentBEKP.y :
                      m_editBEKPY->text().toFloat();

    // 3. Отправляем значения в DataManager
    m_dataManager.SetBEKPBearing(bearing);
    m_dataManager.SetNKCourse(courseNK);
    m_dataManager.SetNKSpeed(speedNK);
    m_dataManager.UpdateRDSpeed(speedRD);
    m_dataManager.UpdateUDSpeed(speedUD);
    // БЭК-П
    m_dataManager.UpdateBEKPSpeed(speedBEKP);
    m_dataManager.UpdateBEKPCourse(courseBEKP);

    // НК координаты
    m_dataManager.UpdateNKPosition(nkX, nkY);

    // БЭК-П координаты
    m_dataManager.UpdateBEKPPosition(bekpX, bekpY);
    // 4. Логируем результат для наглядности
    logToConsole("--- Параметры обновлены ---", QColor("#f1c40f"));

    logToConsole(
        QString("Пеленг: %1")
            .arg(bearing));

    logToConsole(
        QString("НК -> Курс: %1 | Скорость: %2 | X: %3 | Y: %4")
            .arg(courseNK)
            .arg(speedNK)
            .arg(nkX)
            .arg(nkY));

    logToConsole(
        QString("БЭК-П -> Курс: %1 | Скорость: %2 | X: %3 | Y: %4")
            .arg(courseBEKP)
            .arg(speedBEKP)
            .arg(bekpX)
            .arg(bekpY));

    logToConsole(
        QString("РД -> Скорость: %1 | УД -> Скорость: %2")
            .arg(speedRD)
            .arg(speedUD));

    if (m_client && m_client->isConnected())
    {
        Data::NK nk =
            ConvertNK(m_dataManager.GetNK());

        Data::RD rd =
            ConvertRD(m_dataManager.GetRD());

        Data::UD ud =
            ConvertUD(m_dataManager.GetUD());

        Data::BEKP bekp =
            ConvertBEKP(m_dataManager.GetBEKP());

        bool ok1 = m_client->sendNK(nk);
        bool ok2 = m_client->sendRD(rd);
        bool ok3 = m_client->sendUD(ud);
        bool ok4 = m_client->sendBEKP(bekp);

        if (ok1 && ok2 && ok3 && ok4)
        {
            logToConsole(
                "Все параметры отправлены в сеть",
                QColor("#27ae60"));
        }
        else
        {
            logToConsole(
                "Ошибка отправки данных",
                QColor("#e74c3c"));
        }
    }
    else
    {
        logToConsole(
            "Нет подключения к серверу",
            QColor("#e74c3c"));
    }
}


void MainWindow::setModulationStatus(Data::StatusModulation status)
{
    m_modulationStatus = status;

    switch (status)
    {
    case Data::StatusModulation::AtTheStart:
        logToConsole("Симуляция: старт");
        break;

    case Data::StatusModulation::InProgress:
        logToConsole("Симуляция запущена",
                     QColor("#27ae60"));
        break;

    case Data::StatusModulation::Pause:
        logToConsole("Симуляция на паузе",
                     QColor("#f39c12"));
        break;

    case Data::StatusModulation::Completed:
        logToConsole("Симуляция завершена",
                     QColor("#e74c3c"));
        break;
    }
    updateButtonsState();
}

void MainWindow::onPauseClicked()
{
    if (!m_client || !m_client->isConnected())
    {
        logToConsole("Нет подключения к серверу",
                     QColor("#e74c3c"));
        return;
    }

    Data::Process process{};

    process.stage =
        static_cast<Data::StageModulation>(m_currentStage);

    process.mode =
        Data::ExecutionMode::Continuous;

    process.mTime =
        static_cast<uint32_t>(m_engine.getSimulationTime());

    // ================= ПАУЗА =================
    if (m_modulationStatus ==
        Data::StatusModulation::InProgress)
    {
        process.status =
            Data::StatusModulation::Pause;

        bool ok =
            m_client->sendProcess(process);

        if (!ok)
        {
            logToConsole("Ошибка отправки PAUSE",
                         QColor("#e74c3c"));
            return;
        }

        setModulationStatus(Data::StatusModulation::Pause);

        m_stageTimer.stop();

        m_engine.pauseTimers();

        btnPause->setText("Продолжить");

        logToConsole("Пауза отправлена в БД",
                     QColor("#f39c12"));

        return;
    }

    // ================= ПРОДОЛЖИТЬ =================
    if (m_modulationStatus ==
        Data::StatusModulation::Pause)
    {
        process.status =
            Data::StatusModulation::InProgress;

        bool ok =
            m_client->sendProcess(process);

        if (!ok)
        {
            logToConsole("Ошибка отправки RESUME",
                         QColor("#e74c3c"));
            return;
        }

        setModulationStatus(Data::StatusModulation::InProgress);

        if (m_currentStage >= 0)
        {
            int duration =
                m_stages[m_currentStage].duration;

            if (duration < 0)
                duration =
                    calculateStageTime(m_currentStage);

            m_stageTimer.start(duration);
        }

        m_engine.resumeTimers();

        btnPause->setText("Пауза");

        logToConsole("Продолжение отправлено в БД",
                     QColor("#27ae60"));

        return;
    }
    updateButtonsState();
}

void MainWindow::onStopClicked()
{
    if (!m_client || !m_client->isConnected())
    {
        logToConsole("Нет подключения к серверу",
                     QColor("#e74c3c"));
        return;
    }

    Data::Process process{};

    process.status =
        Data::StatusModulation::Completed;

    process.stage =
        static_cast<Data::StageModulation>(m_currentStage);

    process.mode =
        Data::ExecutionMode::Continuous;

    process.mTime =
        static_cast<uint32_t>(m_engine.getSimulationTime());

    bool ok =
        m_client->sendProcess(process);

    if (!ok)
    {
        logToConsole(
            "Ошибка отправки завершения",
            QColor("#e74c3c"));

        return;
    }

    // Останавливаем всё локально
    m_stageTimer.stop();

    m_engine.stopSimulationTime();

    setModulationStatus(
        Data::StatusModulation::Completed);

    btnPause->setEnabled(false);

    logToConsole(
        "Симуляция досрочно завершена",
        QColor("#e74c3c"));
    updateButtonsState();
}

void MainWindow::onFlagDetected(Data::UpdateFlagDetected flag)
{
    if (flag.type == Data::EntityType::BEKP)
    {
        m_dataManager.UpdateBEKPDetected(
            flag.hasBeenDetected);

        qDebug() << "Флаг BEKP обновлен:"
                 << flag.hasBeenDetected;
    }
}
