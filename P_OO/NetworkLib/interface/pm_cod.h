#ifndef NETWORKLIB_INTERFACE_PM_COD_H
#define NETWORKLIB_INTERFACE_PM_COD_H

#include <QObject>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QHostAddress>
#include <QTimer>
#include <functional>

#include "../data/meteo.h"
#include "../data/nk.h"
#include "../data/rd.h"
#include "../data/types.h"
#include "../data/ud.h"
#include "../data/bekp.h"
#include "../data/update.h"
#include "../data/control.h"
#include "../serialization/hotserialization.h"
#include "../serialization/warmserialization.h"
#include "../core/Commands.h"
#include "../core/Config.h"
#include "../buffers/hotbuffer.h"
#include "../buffers/warmbuffer.h"

namespace NetworkLib {
namespace Interface {

/**
 * @brief Колбэки для клиента (вызываются при событиях)
 */
struct ClientCallbacks {
    std::function<void()> onConnected;
    std::function<void()> onDisconnected;
    std::function<void(const QString& error)> onError;
    std::function<void(const Data::Process& process)> onProcessReceived;
    std::function<void(const Data::MainResult& result)> onModulationComplete;
    std::function<void(const Data::TelemetryUpdate& update)> onTelemetryReceived;
    std::function<void(const Data::RD& rd)> onRDReceived;
    std::function<void(const Data::UD& ud)> onUDReceived;
    std::function<void(const Data::NK& nk)> onNKReceived;
    std::function<void(const Data::BEKP& bekp)> onBEKPReceived;
    std::function<void(const Data::Meteo& meteo)> onMeteoReceived;
    std::function<void(const Data::UpdateFlagDetected& flag)> onFlagDetected;
};

/**
 * @brief Клиент обмена данными (ПМ-КОД)
 *
 * Подключается к серверу, отправляет данные инициализации,
 * принимает телеметрию и команды управления.
 */
class PM_COD : public QObject {
    Q_OBJECT

public:
    explicit PM_COD(QObject* parent = nullptr);
    ~PM_COD();

    /**
     * @brief Инициализация из JSON-конфига
     */
    bool initialize(const QString& configFile);

    /**
     * @brief Установка колбэков
     */
    void setCallbacks(const ClientCallbacks& callbacks);

    /**
     * @brief Подключение к серверу
     */
    bool connectToServer();

    /**
     * @brief Отключение от сервера
     */
    void disconnectFromServer();

    /**
     * @brief Отправка данных инициализации
     */
    bool sendInitialization(const Data::NK& nk, const Data::BEKP& bekp, const Data::Meteo& meteo);

    /**
     * @brief Отправка отдельных структур
     */
    bool sendNK(const Data::NK& nk);
    bool sendBEKP(const Data::BEKP& bekp);
    bool sendMeteo(const Data::Meteo& meteo);
    bool sendRD(const Data::RD& rd);
    bool sendUD(const Data::UD& ud);
    bool sendProcess(const Data::Process& process);
    bool sendFlagDetected(const Data::UpdateFlagDetected& flag);

    /**
     * @brief Состояние подключения
     */
    bool isConnected() const { return m_connected; }

    /**
     * @brief Получение UDP-порта для телеметрии
     */
    quint16 udpPort() const { return m_udpPort; }

    /**
     * @brief Доступ к warmBuffer для чтения полного состояния
     */
    const Buffers::WarmBuffer& getWarmBuffer() const { return m_warmBuffer; }
    Buffers::WarmBuffer& getWarmBuffer() { return m_warmBuffer; }

    /**
     * @brief Запись полного состояния в warmBuffer
     */
    bool writeFullStateToWarmBuffer(const Data::RD& rd, const Data::UD& ud,
                                    const Data::Meteo& meteo, const Data::NK& nk,
                                    const Data::BEKP& bekp, const Data::Process& process);

signals:
    /**
     * @brief Сигналы для Qt-интеграции (альтернатива колбэкам)
     */
    void connected();
    void disconnected();
    void errorOccurred(const QString& error);
    void processReceived(const Data::Process& process);
    void resultReceived(const Data::MainResult& result);
    void telemetryReceived(const Data::TelemetryUpdate& update);
    void rdReceived(const Data::RD& rd);
    void udReceived(const Data::UD& ud);
    void nkReceived(const Data::NK& nk);
    void bekpReceived(const Data::BEKP& bekp);
    void meteoReceived(const Data::Meteo& meteo);
    void flagDetected(const Data::UpdateFlagDetected& flag);

private slots:
    void onTcpConnected();
    void onTcpDisconnected();
    void onTcpReadyRead();
    void onTcpError(QAbstractSocket::SocketError socketError);
    void onUdpReadyRead();

private:
    // Сокеты
    QTcpSocket* m_tcpSocket;
    QUdpSocket* m_udpSocket;
    QByteArray m_tcpBuffer;  // Буфер для неполных TCP-сообщений

    // Конфигурация
    Core::NetworkConfig m_config;
    quint16 m_udpPort;

    // Состояние
    bool m_connected;
    uint32_t m_sequenceNum;

    // Буферы
    Buffers::HotBuffer m_hotBuffer;
    Buffers::WarmBuffer m_warmBuffer;

    // Колбэки
    ClientCallbacks m_callbacks;

    // Вспомогательные методы
    void processTcpData(const QByteArray& data);
    void processUdpData(const QByteArray& data);
    bool sendCommand(Core::CommandCode code, const uint8_t* payload, size_t payloadSize);
    bool sendCommandDynamic(Core::CommandCode code, const uint8_t* payload, size_t payloadSize);
    void sendUdpPortToServer();

    void emitError(const QString& error);

    void processTelemetryData(const QByteArray& data);
};

} // namespace Interface
} // namespace NetworkLib

#endif // NETWORKLIB_INTERFACE_PM_COD_H