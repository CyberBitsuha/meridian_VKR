#ifndef NETWORKLIB_INTERFACE_PM_SOD_H
#define NETWORKLIB_INTERFACE_PM_SOD_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QHostAddress>
#include <QTimer>
#include <QMap>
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
     * @brief Информация о подключённом клиенте
     */
struct ClientInfo {
    uint32_t id;
    QString ip;
    quint16 tcpPort;
    quint16 udpPort;
    bool connected;
    qint64 lastHeartbeatMs;

    ClientInfo() : id(0), tcpPort(0), udpPort(0), connected(false), lastHeartbeatMs(0) {}
};

/**
     * @brief Колбэки для сервера
     */
struct ServerCallbacks {
    std::function<void(uint32_t clientId)> onClientConnected;
    std::function<void(uint32_t clientId)> onClientDisconnected;
    std::function<void(uint32_t clientId, const Data::NK& nk,
                       const Data::BEKP& bekp, const Data::Meteo& meteo)> onInitialization;
    std::function<void(uint32_t clientId, const Data::Process& process)> onProcessReceived;
    std::function<void(uint32_t clientId, const Data::MainResult& result)> onMainResultReceived;
    std::function<void(uint32_t clientId, const Data::RD& rd)> onRDReceived;
    std::function<void(uint32_t clientId, const Data::UD& ud)> onUDReceived;
    std::function<void(uint32_t clientId, const Data::NK& nk)> onNKReceived;
    std::function<void(uint32_t clientId, const Data::BEKP& bekp)> onBEKPReceived;
    std::function<void(uint32_t clientId, const Data::Meteo& meteo)> onMeteoReceived;
    std::function<void(uint32_t clientId, const Data::UpdateFlagDetected& flag)> onFlagDetected;
    std::function<void(const QString& error)> onError;
};

/**
     * @brief Сервер обмена данными (ПМ-СОД)
     *
     * Принимает подключения клиентов, обрабатывает команды,
     * рассылает телеметрию и управляющие сигналы.
     */
class PM_SOD : public QObject {
    Q_OBJECT

public:
    explicit PM_SOD(QObject* parent = nullptr);
    ~PM_SOD();

    /**
         * @brief Инициализация из JSON-конфига
         */
    bool initialize(const QString& configFile);

    /**
         * @brief Запуск сервера
         */
    bool start();

    /**
         * @brief Остановка сервера
         */
    void stop();

    /**
         * @brief Установка колбэков
         */
    void setCallbacks(const ServerCallbacks& callbacks);

    /**
         * @brief Отправка данных конкретному клиенту
         */
    bool sendToClient(uint32_t clientId, const Data::NK& nk, const Data::BEKP& bekp, const Data::Meteo& meteo);
    bool sendToClient(uint32_t clientId, const Data::Process& process);
    bool sendToClient(uint32_t clientId, const Data::MainResult& result);
    bool sendToClient(uint32_t clientId, const Data::RD& rd);
    bool sendToClient(uint32_t clientId, const Data::UD& ud);
    bool sendToClient(uint32_t clientId, const Data::Meteo& meteo);
    bool sendToClient(uint32_t clientId, const Data::BEKP& bekp);
    bool sendToClient(uint32_t clientId, const Data::NK& nk);
    bool sendToClient(uint32_t clientId, const Data::UpdateFlagDetected& flag);

    /**
         * @brief Широковещательная рассылка
         */
    bool broadcastProcess(const Data::Process& process);
    bool broadcastTelemetry(const Data::TelemetryUpdate& telemetry);
    bool broadcastResult(const Data::MainResult& result);
    bool broadcastState(const Data::RD& rd, const Data::UD& ud,
                        const Data::Meteo& meteo, const Data::NK& nk,
                        const Data::BEKP& bekp, const Data::Process& process);

    /**
         * @brief UDP-порт для телеметрии
         */
    quint16 udpPort() const { return m_udpPort; }

    /**
         * @brief Состояние сервера
         */
    bool isRunning() const;
    size_t clientCount() const;
    QList<ClientInfo> getConnectedClients() const { return m_clients.values(); }

    /**
         * @brief Доступ к буферам
         */
    Buffers::HotBuffer& hotBuffer() { return m_hotBuffer; }
    Buffers::WarmBuffer& warmBuffer() { return m_warmBuffer; }

    /**
    * @brief Широковещательная рассылка телеметрии по UDP
     */
    bool broadcastTelemetryUDP(const Data::TelemetryUpdate& telemetry);

    /**
    * @brief Отправка телеметрии конкретному клиенту по UDP
     */
    bool sendTelemetryUDP(uint32_t clientId, const Data::TelemetryUpdate& telemetry);


signals:
    void clientConnected(uint32_t clientId);
    void clientDisconnected(uint32_t clientId);
    void errorOccurred(const QString& error);
    void initializationReceived(uint32_t clientId, const Data::NK& nk,
                                const Data::BEKP& bekp, const Data::Meteo& meteo);
    void processReceived(uint32_t clientId, const Data::Process& process);
    void resultReceived(uint32_t clientId, const Data::MainResult& result);
    void rdReceived(uint32_t clientId, const Data::RD& rd);
    void udReceived(uint32_t clientId, const Data::UD& ud);
    void nkReceived(uint32_t clientId, const Data::NK& nk);
    void bekpReceived(uint32_t clientId, const Data::BEKP& bekp);
    void meteoReceived(uint32_t clientId, const Data::Meteo& meteo);
    void flagDetected(uint32_t clientId, const Data::UpdateFlagDetected& flag);

private slots:
    void onNewConnection();
    void onClientDisconnected();
    void onClientReadyRead();
    void onClientError(QAbstractSocket::SocketError socketError);

private:
    // Серверные сокеты
    QTcpServer* m_tcpServer;
    QUdpSocket* m_udpSocket;

    // Клиенты
    QMap<uint32_t, QTcpSocket*> m_idToSocket;
    QMap<QTcpSocket*, uint32_t> m_socketToId;
    QMap<uint32_t, ClientInfo> m_clients;

    // Конфигурация
    Core::NetworkConfig m_config;
    quint16 m_udpPort;
    uint32_t m_nextClientId;
    bool m_running;

    // Буферы
    Buffers::HotBuffer m_hotBuffer;
    Buffers::WarmBuffer m_warmBuffer;

    // Колбэки
    ServerCallbacks m_callbacks;

    // Вспомогательные методы
    void processClientData(QTcpSocket* socket, uint32_t clientId, const QByteArray& data);
    bool sendCommand(QTcpSocket* socket, Core::CommandCode code, const uint8_t* payload, size_t payloadSize);
    void broadcastToAll(Core::CommandCode code, const uint8_t* payload, size_t payloadSize, uint32_t excludeClientId = 0);


    void emitError(const QString& error);
    /**
 * @brief Обновление warmBuffer из полученных данных
 */
    void updateWarmBufferFromData(uint32_t clientId, const Data::RD& rd);
    void updateWarmBufferFromData(uint32_t clientId, const Data::UD& ud);
    void updateWarmBufferFromData(uint32_t clientId, const Data::NK& nk);
    void updateWarmBufferFromData(uint32_t clientId, const Data::BEKP& bekp);
    void updateWarmBufferFromData(uint32_t clientId, const Data::Meteo& meteo);
    void updateWarmBufferFromData(uint32_t clientId, const Data::Process& process);
    void updateWarmBufferFromData(uint32_t clientId, const Data::NK& nk,
                                  const Data::BEKP& bekp, const Data::Meteo& meteo);
    void updateWarmBufferFullState(const Data::RD& rd, const Data::UD& ud,
                                   const Data::Meteo& meteo, const Data::NK& nk,
                                   const Data::BEKP& bekp, const Data::Process& process);
    bool sendUDPCommand(const QHostAddress& clientAddress, quint16 clientPort,
                        Core::CommandCode code, const uint8_t* payload, size_t payloadSize);
    bool broadcastTelemetryTCP(const Data::TelemetryUpdate& telemetry);
};

} // namespace Interface
} // namespace NetworkLib

#endif // NETWORKLIB_INTERFACE_PM_SOD_H
