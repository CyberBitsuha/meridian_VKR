#include "../interface/pm_sod.h"
#include <QDataStream>
#include <QDateTime>
#include <QTcpServer>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QHostAddress>

namespace NetworkLib {
namespace Interface {

    PM_SOD::PM_SOD(QObject* parent)
        : QObject(parent)
        , m_tcpServer(nullptr)
        , m_udpSocket(nullptr)
        , m_udpPort(0)
        , m_nextClientId(1)
        , m_running(false)
    {
    }

    PM_SOD::~PM_SOD()
    {
        stop();
    }

    bool PM_SOD::isRunning() const { return m_running; }

    size_t PM_SOD::clientCount() const { return m_clients.size(); }

    void PM_SOD::setCallbacks(const ServerCallbacks& callbacks)
    {
        m_callbacks = callbacks;
    }

    bool PM_SOD::initialize(const QString& configFile)
    {
        m_config = Core::NetworkConfig::loadFromFile(configFile);
        return true;
    }

    bool PM_SOD::start()
    {
        if (m_running) return false;

        m_tcpServer = new QTcpServer(this);
        m_udpSocket = new QUdpSocket(this);

        // Подключаем сигналы TCP-сервера
        connect(m_tcpServer, &QTcpServer::newConnection, this, &PM_SOD::onNewConnection);

        // Запускаем TCP-сервер
        if (!m_tcpServer->listen(QHostAddress(m_config.server.listenIp), m_config.server.listenPort)) {
            emitError("Не удалось запустить TCP-сервер: " + m_tcpServer->errorString());
            return false;
        }

        // Биндим UDP на тот же порт + 1 (или фиксированный)
        quint16 udpPort = m_config.server.listenPort + 1;
        if (!m_udpSocket->bind(QHostAddress::Any, udpPort)) {
            emitError("Не удалось привязать UDP-сокет");
            return false;
        }
        m_udpPort = udpPort;

        m_running = true;
        m_nextClientId = 1;

        return true;
    }

    void PM_SOD::stop()
    {
        m_running = false;

        // Отключаем всех клиентов
        QList<QTcpSocket*> sockets = m_socketToId.keys();
        for (QTcpSocket* socket : sockets) {
            if (socket->state() == QAbstractSocket::ConnectedState) {
                socket->disconnectFromHost();
            }
            socket->deleteLater();
        }
        m_idToSocket.clear();
        m_socketToId.clear();
        m_clients.clear();

        // Останавливаем сервер
        if (m_tcpServer) {
            m_tcpServer->close();
            m_tcpServer->deleteLater();
            m_tcpServer = nullptr;
        }

        if (m_udpSocket) {
            m_udpSocket->close();
            m_udpSocket->deleteLater();
            m_udpSocket = nullptr;
        }
    }

    void PM_SOD::onNewConnection()
    {
        while (m_tcpServer->hasPendingConnections()) {
            QTcpSocket* clientSocket = m_tcpServer->nextPendingConnection();

            uint32_t clientId = m_nextClientId++;

            m_socketToId[clientSocket] = clientId;
            m_idToSocket[clientId] = clientSocket;

            ClientInfo info;
            info.id = clientId;
            info.ip = clientSocket->peerAddress().toString();
            info.tcpPort = clientSocket->peerPort();
            info.udpPort = 0; // Клиент сообщит свой UDP-порт позже
            info.connected = true;
            info.lastHeartbeatMs = QDateTime::currentMSecsSinceEpoch();
            m_clients[clientId] = info;

            connect(clientSocket, &QTcpSocket::readyRead, this, &PM_SOD::onClientReadyRead);
            connect(clientSocket, &QTcpSocket::disconnected, this, &PM_SOD::onClientDisconnected);
            connect(clientSocket, SIGNAL(error(QAbstractSocket::SocketError)),
                    this, SLOT(onClientError(QAbstractSocket::SocketError)));

            emit clientConnected(clientId);
            if (m_callbacks.onClientConnected) {
                m_callbacks.onClientConnected(clientId);
            }
        }
    }

    void PM_SOD::onClientDisconnected()
    {
        QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
        if (!socket) return;

        uint32_t clientId = m_socketToId.value(socket, 0);
        if (clientId == 0) return;

        m_idToSocket.remove(clientId);
        m_socketToId.remove(socket);
        m_clients.remove(clientId);

        socket->deleteLater();

        emit clientDisconnected(clientId);
        if (m_callbacks.onClientDisconnected) {
            m_callbacks.onClientDisconnected(clientId);
        }
    }

    void PM_SOD::onClientError(QAbstractSocket::SocketError /*socketError*/)
    {
        QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
        if (!socket) return;

        uint32_t clientId = m_socketToId.value(socket, 0);
        QString error = QString("Клиент %1: %2").arg(clientId).arg(socket->errorString());
        emitError(error);
    }

    void PM_SOD::onClientReadyRead()
    {
        QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
        if (!socket) return;

        uint32_t clientId = m_socketToId.value(socket, 0);
        if (clientId == 0) return;

        QByteArray data = socket->readAll();
        processClientData(socket, clientId, data);
    }

    void PM_SOD::processClientData(QTcpSocket* /*socket*/, uint32_t clientId, const QByteArray& data)
    {
        const uint8_t* buffer = reinterpret_cast<const uint8_t*>(data.constData());
        size_t bufferSize = static_cast<size_t>(data.size());

        size_t offset = 0;
        while (offset + 5 <= bufferSize) {
            uint8_t commandCode = buffer[offset];
            uint32_t payloadSize;
            std::memcpy(&payloadSize, buffer + offset + 1, sizeof(uint32_t));

            if (offset + 5 + payloadSize > bufferSize) break;

            const uint8_t* payload = buffer + offset + 5;

            switch (static_cast<Core::CommandCode>(commandCode)) {
            case Core::CommandCode::INIT_COMPONENTS: {
                qDebug() << "[PM_SOD] INIT_COMPONENTS: payloadSize=" << payloadSize;

                Data::NK nk;
                Data::BEKP bekp;
                Data::Meteo meteo;

                // Флаги, что успешно десериализовано
                bool hasNK = false;
                bool hasBEKP = false;
                bool hasMeteo = false;

                size_t localOffset = 0;

                // Десериализация NK
                if (localOffset + Serialization::Sizes::NK <= payloadSize) {
                    if (Serialization::deserializeNK(payload + localOffset, Serialization::Sizes::NK, nk)) {
                        hasNK = true;
                        localOffset += Serialization::Sizes::NK;
                        qDebug() << "  NK deserialized: x=" << nk.x << " y=" << nk.y;
                    }
                }

                // Десериализация BEKP
                if (localOffset + Serialization::Sizes::BEKP <= payloadSize) {
                    if (Serialization::deserializeBEKP(payload + localOffset, Serialization::Sizes::BEKP, bekp)) {
                        hasBEKP = true;
                        localOffset += Serialization::Sizes::BEKP;
                        qDebug() << "  BEKP deserialized: x=" << bekp.x << " y=" << bekp.y;
                    }
                }

                // Десериализация Meteo
                if (localOffset + Serialization::Sizes::Meteo <= payloadSize) {
                    if (Serialization::deserializeMeteo(payload + localOffset, Serialization::Sizes::Meteo, meteo)) {
                        hasMeteo = true;
                        qDebug() << "  Meteo deserialized";
                    }
                }

                // ========== РАССЫЛКА ВСЕМ КРОМЕ ОТПРАВИТЕЛЯ ==========
                if (hasNK) {
                    uint8_t nkBuffer[64];
                    size_t nkSize = Serialization::serializeNK(nk, nkBuffer, sizeof(nkBuffer));
                    broadcastToAll(Core::CommandCode::NK_UPDATE, nkBuffer, nkSize, clientId);

                    if (m_callbacks.onNKReceived) {
                        m_callbacks.onNKReceived(clientId, nk);
                    }
                }

                if (hasBEKP) {
                    uint8_t bekpBuffer[64];
                    size_t bekpSize = Serialization::serializeBEKP(bekp, bekpBuffer, sizeof(bekpBuffer));
                    broadcastToAll(Core::CommandCode::BEKP_UPDATE, bekpBuffer, bekpSize, clientId);

                    if (m_callbacks.onBEKPReceived) {
                        m_callbacks.onBEKPReceived(clientId, bekp);
                    }
                }

                if (hasMeteo) {
                    uint8_t meteoBuffer[64];
                    size_t meteoSize = Serialization::serializeMeteo(meteo, meteoBuffer, sizeof(meteoBuffer));
                    broadcastToAll(Core::CommandCode::METEO_UPDATE, meteoBuffer, meteoSize, clientId);

                    if (m_callbacks.onMeteoReceived) {
                        m_callbacks.onMeteoReceived(clientId, meteo);
                    }
                }

                // Обновляем warmBuffer (все три структуры одной транзакцией)
                if (hasNK || hasBEKP || hasMeteo) {
                    auto transaction = m_warmBuffer.beginWrite();
                    if (transaction) {
                        if (hasNK) transaction->nk = nk;
                        if (hasBEKP) transaction->bekp = bekp;
                        if (hasMeteo) transaction->meteo = meteo;
                        transaction.commit();
                    }
                }

                emit initializationReceived(clientId, nk, bekp, meteo);
                if (m_callbacks.onInitialization) {
                    m_callbacks.onInitialization(clientId, nk, bekp, meteo);
                }

                break;
            }
            case Core::CommandCode::PROCESS: {
                Data::Process process;
                if (Serialization::deserializeProcess(payload, payloadSize, process)) {
                    emit processReceived(clientId, process);
                    if (m_callbacks.onProcessReceived) {
                        m_callbacks.onProcessReceived(clientId, process);
                    }
                    broadcastToAll(Core::CommandCode::PROCESS, payload, payloadSize, clientId);
                    updateWarmBufferFromData(clientId, process);
                }
                break;
            }
            case Core::CommandCode::MAIN_RESULT: {
                Data::MainResult result;
                if (Serialization::deserializeMainResult(payload, payloadSize, result)) {
                    emit resultReceived(clientId, result);
                    if (m_callbacks.onMainResultReceived) {
                        m_callbacks.onMainResultReceived(clientId, result);
                    }
                    broadcastToAll(Core::CommandCode::MAIN_RESULT, payload, payloadSize, clientId);
                }
                break;
            }
            case Core::CommandCode::RD_UPDATE: {
                Data::RD rd;
                if (Serialization::deserializeRD(payload, payloadSize, rd)) {
                    emit rdReceived(clientId, rd);
                    if (m_callbacks.onRDReceived) {
                        m_callbacks.onRDReceived(clientId, rd);
                    }
                    broadcastToAll(Core::CommandCode::RD_UPDATE, payload, payloadSize, clientId);
                    updateWarmBufferFromData(clientId, rd);
                }
                break;
            }
            case Core::CommandCode::UD_UPDATE: {
                Data::UD ud;
                if (Serialization::deserializeUD(payload, payloadSize, ud)) {
                    emit udReceived(clientId, ud);
                    if (m_callbacks.onUDReceived) {
                        m_callbacks.onUDReceived(clientId, ud);
                    }
                    broadcastToAll(Core::CommandCode::UD_UPDATE, payload, payloadSize, clientId);
                    updateWarmBufferFromData(clientId, ud);
                }
                break;
            }
            case Core::CommandCode::NK_UPDATE: {
                Data::NK nk;
                if (Serialization::deserializeNK(payload, payloadSize, nk)) {
                    emit nkReceived(clientId, nk);
                    if (m_callbacks.onNKReceived) {
                        m_callbacks.onNKReceived(clientId, nk);
                    }
                    broadcastToAll(Core::CommandCode::NK_UPDATE, payload, payloadSize, clientId);
                    updateWarmBufferFromData(clientId, nk);
                }
                break;
            }
            case Core::CommandCode::BEKP_UPDATE: {
                Data::BEKP bekp;
                if (Serialization::deserializeBEKP(payload, payloadSize, bekp)) {
                    emit bekpReceived(clientId, bekp);
                    if (m_callbacks.onBEKPReceived) {
                        m_callbacks.onBEKPReceived(clientId, bekp);
                    }
                    broadcastToAll(Core::CommandCode::BEKP_UPDATE, payload, payloadSize, clientId);
                    updateWarmBufferFromData(clientId, bekp);
                }
                break;
            }
            case Core::CommandCode::METEO_UPDATE: {
                Data::Meteo meteo;
                if (Serialization::deserializeMeteo(payload, payloadSize, meteo)) {
                    emit meteoReceived(clientId, meteo);
                    if (m_callbacks.onMeteoReceived) {
                        m_callbacks.onMeteoReceived(clientId, meteo);
                    }
                    broadcastToAll(Core::CommandCode::METEO_UPDATE, payload, payloadSize, clientId);
                    updateWarmBufferFromData(clientId, meteo);
                }
                break;
            }
            case Core::CommandCode::FLAG_DETECTED: {
                if (payloadSize >= 2) {
                    Data::UpdateFlagDetected flag;
                    flag.type = static_cast<Data::EntityType>(payload[0]);
                    flag.hasBeenDetected = payload[1] != 0;

                    qDebug() << "[PM_SOD] FLAG_DETECTED: type=" << (int)flag.type
                             << "detected=" << flag.hasBeenDetected;

                    emit flagDetected(clientId, flag);
                    if (m_callbacks.onFlagDetected) {
                        m_callbacks.onFlagDetected(clientId, flag);
                    }
                    broadcastToAll(Core::CommandCode::FLAG_DETECTED, payload, payloadSize, clientId);
                }
                break;
            }
            case Core::CommandCode::CLIENT_UDP_PORT: {
                if (payloadSize >= 2) {
                    quint16 clientUdpPort = payload[0] | (payload[1] << 8);
                    if (m_clients.contains(clientId)) {
                        m_clients[clientId].udpPort = clientUdpPort;
                        qDebug() << "[PM_SOD] Client" << clientId << "UDP port set to" << clientUdpPort;
                    }
                }
                break;
            }
            default:
                break;
            }

            offset += 5 + payloadSize;
        }
    }

    bool PM_SOD::sendCommand(QTcpSocket* socket, Core::CommandCode code, const uint8_t* payload, size_t payloadSize)
    {
        if (!socket || socket->state() != QAbstractSocket::ConnectedState) return false;

        uint8_t packet[512];
        packet[0] = static_cast<uint8_t>(code);
        std::memcpy(packet + 1, &payloadSize, sizeof(uint32_t));
        std::memcpy(packet + 5, payload, payloadSize);

        qint64 written = socket->write(reinterpret_cast<const char*>(packet), 5 + payloadSize);
        return written == static_cast<qint64>(5 + payloadSize);
    }

    void PM_SOD::broadcastToAll(Core::CommandCode code, const uint8_t* payload, size_t payloadSize, uint32_t excludeClientId)
    {
        for (auto it = m_idToSocket.begin(); it != m_idToSocket.end(); ++it) {
            if (it.key() != excludeClientId) {
                sendCommand(it.value(), code, payload, payloadSize);
            }
        }
    }

    bool PM_SOD::sendToClient(uint32_t clientId, const Data::NK& nk, const Data::BEKP& bekp, const Data::Meteo& meteo)
    {
        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket) return false;

        uint8_t buffer[256];
        size_t offset = 0;
        offset += Serialization::serializeNK(nk, buffer + offset, sizeof(buffer) - offset);
        offset += Serialization::serializeBEKP(bekp, buffer + offset, sizeof(buffer) - offset);
        offset += Serialization::serializeMeteo(meteo, buffer + offset, sizeof(buffer) - offset);

        return sendCommand(socket, Core::CommandCode::INIT_COMPONENTS, buffer, offset);
    }

    bool PM_SOD::sendToClient(uint32_t clientId, const Data::Process& process)
    {
        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket) return false;

        uint8_t buffer[32];
        size_t size = Serialization::serializeProcess(process, buffer, sizeof(buffer));
        return sendCommand(socket, Core::CommandCode::PROCESS, buffer, size);
    }

    bool PM_SOD::sendToClient(uint32_t clientId, const Data::MainResult& result)
    {
        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket) return false;

        uint8_t buffer[32];
        size_t size = Serialization::serializeMainResult(result, buffer, sizeof(buffer));
        return sendCommand(socket, Core::CommandCode::MAIN_RESULT, buffer, size);
    }

    bool PM_SOD::sendToClient(uint32_t clientId, const Data::RD& rd)
    {
        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket) return false;

        uint8_t buffer[64];
        size_t size = Serialization::serializeRD(rd, buffer, sizeof(buffer));
        return sendCommand(socket, Core::CommandCode::RD_UPDATE, buffer, size);
    }

    bool PM_SOD::sendToClient(uint32_t clientId, const Data::UD& ud)
    {
        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket) return false;

        uint8_t buffer[64];
        size_t size = Serialization::serializeUD(ud, buffer, sizeof(buffer));
        return sendCommand(socket, Core::CommandCode::UD_UPDATE, buffer, size);
    }

    bool PM_SOD::sendToClient(uint32_t clientId, const Data::Meteo& meteo)
    {
        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket) return false;

        uint8_t buffer[32];
        size_t size = Serialization::serializeMeteo(meteo, buffer, sizeof(buffer));
        return sendCommand(socket, Core::CommandCode::METEO_UPDATE, buffer, size);
    }

    bool PM_SOD::sendToClient(uint32_t clientId, const Data::BEKP& bekp)
    {
        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket) return false;

        uint8_t buffer[64];
        size_t size = Serialization::serializeBEKP(bekp, buffer, sizeof(buffer));
        return sendCommand(socket, Core::CommandCode::BEKP_UPDATE, buffer, size);
    }

    bool PM_SOD::sendToClient(uint32_t clientId, const Data::NK& nk)
    {
        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket) return false;

        uint8_t buffer[32];
        size_t size = Serialization::serializeNK(nk, buffer, sizeof(buffer));
        return sendCommand(socket, Core::CommandCode::NK_UPDATE, buffer, size);
    }

    bool PM_SOD::sendToClient(uint32_t clientId, const Data::UpdateFlagDetected& flag)
    {
        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket) return false;

        uint8_t buffer[2];
        buffer[0] = static_cast<uint8_t>(flag.type);
        buffer[1] = flag.hasBeenDetected ? 1 : 0;
        return sendCommand(socket, Core::CommandCode::FLAG_DETECTED, buffer, 2);
    }

    bool PM_SOD::sendUDPCommand(const QHostAddress& clientAddress, quint16 clientPort,
                                 Core::CommandCode code, const uint8_t* payload, size_t payloadSize)
    {
        if (!m_udpSocket || !m_udpSocket->isOpen()) return false;

        size_t totalSize = 5 + payloadSize;
        QByteArray packet;
        packet.resize(static_cast<int>(totalSize));

        uint8_t* buffer = reinterpret_cast<uint8_t*>(packet.data());
        buffer[0] = static_cast<uint8_t>(code);
        std::memcpy(buffer + 1, &payloadSize, sizeof(uint32_t));
        std::memcpy(buffer + 5, payload, payloadSize);

        qint64 written = m_udpSocket->writeDatagram(packet, clientAddress, clientPort);
        return written == static_cast<qint64>(totalSize);
    }



    void PM_SOD::updateWarmBufferFullState(const Data::RD& rd, const Data::UD& ud,
                                           const Data::Meteo& meteo, const Data::NK& nk,
                                           const Data::BEKP& bekp, const Data::Process& process)
    {
        auto transaction = m_warmBuffer.beginWrite();
        if (transaction) {
            transaction->rd = rd;
            transaction->ud = ud;
            transaction->meteo = meteo;
            transaction->nk = nk;
            transaction->bekp = bekp;
            transaction->process = process;
            transaction.commit();
        }
    }

    void PM_SOD::updateWarmBufferFromData(uint32_t clientId, const Data::NK& nk,
                                          const Data::BEKP& bekp, const Data::Meteo& meteo)
    {
        auto transaction = m_warmBuffer.beginWrite();
        if (transaction) {
            transaction->nk = nk;
            transaction->bekp = bekp;
            transaction->meteo = meteo;
            transaction.commit();
        }
    }

    void PM_SOD::updateWarmBufferFromData(uint32_t /*clientId*/, const Data::RD& rd)
    {
        auto transaction = m_warmBuffer.beginWrite();
        if (transaction) {
            transaction->rd = rd;
            transaction.commit();
        }
    }

    void PM_SOD::updateWarmBufferFromData(uint32_t /*clientId*/, const Data::UD& ud)
    {
        auto transaction = m_warmBuffer.beginWrite();
        if (transaction) {
            transaction->ud = ud;
            transaction.commit();
        }
    }

    void PM_SOD::updateWarmBufferFromData(uint32_t /*clientId*/, const Data::NK& nk)
    {
        auto transaction = m_warmBuffer.beginWrite();
        if (transaction) {
            transaction->nk = nk;
            transaction.commit();
        }
    }

    void PM_SOD::updateWarmBufferFromData(uint32_t /*clientId*/, const Data::BEKP& bekp)
    {
        auto transaction = m_warmBuffer.beginWrite();
        if (transaction) {
            transaction->bekp = bekp;
            transaction.commit();
        }
    }

    void PM_SOD::updateWarmBufferFromData(uint32_t /*clientId*/, const Data::Meteo& meteo)
    {
        auto transaction = m_warmBuffer.beginWrite();
        if (transaction) {
            transaction->meteo = meteo;
            transaction.commit();
        }
    }

    void PM_SOD::updateWarmBufferFromData(uint32_t /*clientId*/, const Data::Process& process)
    {
        auto transaction = m_warmBuffer.beginWrite();
        if (transaction) {
            transaction->process = process;
            transaction.commit();
        }
    }

    void PM_SOD::emitError(const QString& error)
    {
        emit errorOccurred(error);
        if (m_callbacks.onError) {
            m_callbacks.onError(error);
        }
    }

    bool PM_SOD::broadcastProcess(const Data::Process& process)
    {
        uint8_t buffer[32];
        size_t size = Serialization::serializeProcess(process, buffer, sizeof(buffer));

        bool allSuccess = true;
        for (auto it = m_idToSocket.begin(); it != m_idToSocket.end(); ++it) {
            if (!sendCommand(it.value(), Core::CommandCode::PROCESS, buffer, size)) {
                allSuccess = false;
            }
        }
        return allSuccess;
    }
    bool PM_SOD::broadcastResult(const Data::MainResult& result)
    {
        uint8_t buffer[32];
        size_t size = Serialization::serializeMainResult(result, buffer, sizeof(buffer));

        bool allSuccess = true;
        for (auto it = m_idToSocket.begin(); it != m_idToSocket.end(); ++it) {
            if (!sendCommand(it.value(), Core::CommandCode::MAIN_RESULT, buffer, size)) {
                allSuccess = false;
            }
        }
        return allSuccess;
    }


    bool PM_SOD::broadcastTelemetry(const Data::TelemetryUpdate& telemetry)
    {
        // ВРЕМЕННОЕ РЕШЕНИЕ: отправка телеметрии по TCP вместо UDP
        return broadcastTelemetryTCP(telemetry);

        /* Оригинальная UDP реализация (закомментирована)
    qDebug() << "[PM_SOD] broadcastTelemetry: type=" << (int)telemetry.type
             << "x=" << telemetry.x << "y=" << telemetry.y;

    uint8_t buffer[32];
    size_t size = Serialization::serializeTelemetry(telemetry, buffer, sizeof(buffer));

    bool allSuccess = true;
    for (auto& client : m_clients) {
        if (client.udpPort > 0) {
            QHostAddress addr(client.ip);
            qDebug() << "  sending to" << client.ip << ":" << client.udpPort;
            if (!sendUDPCommand(addr, client.udpPort,
                                Core::CommandCode::TELEMETRY_UPDATE, buffer, size)) {
                allSuccess = false;
            }
        } else {
            qDebug() << "  client" << client.id << "has no UDP port";
        }
    }
    return allSuccess;
    */
    }

    bool PM_SOD::broadcastTelemetryTCP(const Data::TelemetryUpdate& telemetry)
    {
        qDebug() << "[PM_SOD] broadcastTelemetryTCP: type=" << (int)telemetry.type
                 << " x=" << telemetry.x << " y=" << telemetry.y;

        uint8_t buffer[32];
        size_t size = Serialization::serializeTelemetry(telemetry, buffer, sizeof(buffer));

        if (size == 0) {
            qDebug() << "[PM_SOD] Failed to serialize telemetry";
            return false;
        }

        bool allSuccess = true;

        // Отправляем всем подключенным клиентам через TCP
        for (auto it = m_idToSocket.begin(); it != m_idToSocket.end(); ++it) {
            QTcpSocket* socket = it.value();
            if (socket && socket->state() == QAbstractSocket::ConnectedState) {
                qDebug() << "[PM_SOD] Sending telemetry to client" << it.key()
                << "via TCP";
                if (!sendCommand(socket, Core::CommandCode::TELEMETRY_UPDATE, buffer, size)) {
                    qDebug() << "[PM_SOD] Failed to send telemetry to client" << it.key();
                    allSuccess = false;
                }
            }
        }

        return allSuccess;
    }


    bool PM_SOD::sendTelemetryUDP(uint32_t clientId, const Data::TelemetryUpdate& telemetry)
    {
        // ВРЕМЕННОЕ РЕШЕНИЕ: отправка через TCP
        qDebug() << "[PM_SOD] sendTelemetryUDP -> using TCP for client" << clientId;

        QTcpSocket* socket = m_idToSocket.value(clientId, nullptr);
        if (!socket || socket->state() != QAbstractSocket::ConnectedState) {
            qDebug() << "[PM_SOD] Client" << clientId << "not connected via TCP";
            return false;
        }

        uint8_t buffer[32];
        size_t size = Serialization::serializeTelemetry(telemetry, buffer, sizeof(buffer));

        return sendCommand(socket, Core::CommandCode::TELEMETRY_UPDATE, buffer, size);

        /* Оригинальная UDP реализация
    if (!m_clients.contains(clientId)) return false;

    const ClientInfo& client = m_clients[clientId];
    if (client.udpPort == 0) return false;

    uint8_t buffer[32];
    size_t size = Serialization::serializeTelemetry(telemetry, buffer, sizeof(buffer));

    QHostAddress clientAddress(client.ip);
    return sendUDPCommand(clientAddress, client.udpPort,
                          Core::CommandCode::TELEMETRY_UPDATE, buffer, size);
    */

    }

} // namespace Interface
} // namespace NetworkLib
