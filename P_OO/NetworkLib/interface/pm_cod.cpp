#include "pm_cod.h"
#include <QDataStream>

namespace NetworkLib {
namespace Interface {

    PM_COD::PM_COD(QObject* parent)
        : QObject(parent)
        , m_tcpSocket(nullptr)
        , m_udpSocket(new QUdpSocket(this))
        , m_udpPort(0)
        , m_connected(false)
        , m_sequenceNum(0)
    {
        connect(m_udpSocket, &QUdpSocket::readyRead, this, &PM_COD::onUdpReadyRead);
    }

    PM_COD::~PM_COD()
    {
        disconnectFromServer();
    }

    void PM_COD::setCallbacks(const ClientCallbacks& callbacks)
    {
        m_callbacks = callbacks;
    }

    bool PM_COD::initialize(const QString& configFile)
    {
        m_config = Core::NetworkConfig::loadFromFile(configFile);
        return true;
    }

    bool PM_COD::connectToServer()
    {
        qDebug() << "[PM_COD] === connectToServer() START ===";

        if (m_tcpSocket) {
            disconnectFromServer();
        }

        // НЕ создаём m_udpSocket!
        // Просто закрываем старый и биндим заново
        if (m_udpSocket->isOpen()) {
            m_udpSocket->close();
        }

        // Биндим
        if (!m_udpSocket->bind(QHostAddress(QHostAddress::LocalHost), 0)) {
            QString err = "UDP bind failed: " + m_udpSocket->errorString();
            qDebug() << "[PM_COD]" << err;
            emitError(err);
            return false;
        }

        m_udpPort = m_udpSocket->localPort();
        qDebug() << "[PM_COD] UDP bound to port:" << m_udpPort;

        // TCP
        m_tcpSocket = new QTcpSocket(this);
        connect(m_tcpSocket, &QTcpSocket::connected, this, &PM_COD::onTcpConnected);
        connect(m_tcpSocket, &QTcpSocket::disconnected, this, &PM_COD::onTcpDisconnected);
        connect(m_tcpSocket, &QTcpSocket::readyRead, this, &PM_COD::onTcpReadyRead);
        connect(m_tcpSocket,SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(error(QAbstractSocket::SocketError)));
        //connect(m_tcpSocket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error), this, &PM_COD::onTcpError);
        //connect(m_tcpSocket, &QTcpSocket::error, this, &PM_COD::onTcpError);

        m_tcpSocket->connectToHost(m_config.client.serverIp, m_config.client.serverPort);

        if (m_tcpSocket->waitForConnected(3000)) {
            qDebug() << "[PM_COD] TCP connected!";
            return true;
        } else {
            qDebug() << "[PM_COD] TCP failed:" << m_tcpSocket->errorString();
            return false;
        }
    }

    void PM_COD::onTcpError(QAbstractSocket::SocketError /*socketError*/)
    {
        QString error = m_tcpSocket->errorString();
        emitError(error);
    }

    void PM_COD::onTcpReadyRead()
    {
        m_tcpBuffer.append(m_tcpSocket->readAll());
        processTcpData(m_tcpBuffer);

        // Если processTcpData обработал не всё (оборванное сообщение в конце),
        // сохраняем остаток
        // Но processTcpData теперь работает с offset и не модифицирует буфер,
        // поэтому нужно очищать буфер после обработки

        // Пока оставим упрощённый вариант — буфер очищается,
        // а неполные пакеты отбрасываются
        m_tcpBuffer.clear();
    }

    void PM_COD::onUdpReadyRead()
    {
        static int callCount = 0;
        callCount++;
        qDebug() << "[PM_COD] ===== onUdpReadyRead CALLED #" << callCount << " =====";

        while (m_udpSocket->hasPendingDatagrams()) {
            QByteArray datagram;
            datagram.resize(m_udpSocket->pendingDatagramSize());

            QHostAddress senderAddr;
            quint16 senderPort;
            m_udpSocket->readDatagram(datagram.data(), datagram.size(), &senderAddr, &senderPort);

            qDebug() << "[PM_COD] UDP received from" << senderAddr.toString() << ":" << senderPort
                     << "size:" << datagram.size() << "hex:" << datagram.toHex();

            processUdpData(datagram);
        }
    }

    void PM_COD::processTcpData(const QByteArray& data)
    {
        const uint8_t* buffer = reinterpret_cast<const uint8_t*>(data.constData());
        size_t bufferSize = static_cast<size_t>(data.size());
        size_t offset = 0;

        while (offset + 5 <= bufferSize) {
            uint8_t commandCode = buffer[offset];
            uint32_t payloadSize;
            std::memcpy(&payloadSize, buffer + offset + 1, sizeof(uint32_t));

            if (offset + 5 + payloadSize > bufferSize) {
                // Неполное сообщение — сохраняем остаток на следующий раз
                break;
            }

            const uint8_t* payload = buffer + offset + 5;

            QString cmdName;
            switch (static_cast<Core::CommandCode>(commandCode)) {
            case Core::CommandCode::PROCESS: cmdName = "PROCESS"; break;
            case Core::CommandCode::MAIN_RESULT: cmdName = "MAIN_RESULT"; break;
            case Core::CommandCode::RD_UPDATE: cmdName = "RD_UPDATE"; break;
            case Core::CommandCode::UD_UPDATE: cmdName = "UD_UPDATE"; break;
            case Core::CommandCode::NK_UPDATE: cmdName = "NK_UPDATE"; break;
            case Core::CommandCode::BEKP_UPDATE: cmdName = "BEKP_UPDATE"; break;
            case Core::CommandCode::METEO_UPDATE: cmdName = "METEO_UPDATE"; break;
            case Core::CommandCode::FLAG_DETECTED: cmdName = "FLAG_DETECTED"; break;
            case Core::CommandCode::INIT_COMPONENTS: cmdName = "INIT_COMPONENTS"; break;
            case Core::CommandCode::TELEMETRY_UPDATE: cmdName = "TELEMETRY_UPDATE"; break;
            default: cmdName = QString("UNKNOWN(0x%1)").arg(commandCode, 2, 16, QChar('0')); break;
            }
            qDebug() << "[PM_COD] TCP RX:" << cmdName << "payloadSize=" << payloadSize;

            switch (static_cast<Core::CommandCode>(commandCode)) {
            case Core::CommandCode::PROCESS: {
                Data::Process process;
                if (Serialization::deserializeProcess(payload, payloadSize, process)) {
                    emit processReceived(process);
                    if (m_callbacks.onProcessReceived) {
                        m_callbacks.onProcessReceived(process);
                    }
                }
                break;
            }
            case Core::CommandCode::MAIN_RESULT: {
                Data::MainResult result;
                if (Serialization::deserializeMainResult(payload, payloadSize, result)) {
                    emit resultReceived(result);
                    if (m_callbacks.onModulationComplete) {
                        m_callbacks.onModulationComplete(result);
                    }
                }
                break;
            }
            case Core::CommandCode::RD_UPDATE: {
                Data::RD rd;
                if (Serialization::deserializeRD(payload, payloadSize, rd)) {
                    emit rdReceived(rd);
                    if (m_callbacks.onRDReceived) {
                        m_callbacks.onRDReceived(rd);
                    }
                }
                break;
            }
            case Core::CommandCode::UD_UPDATE: {
                Data::UD ud;
                if (Serialization::deserializeUD(payload, payloadSize, ud)) {
                    emit udReceived(ud);
                    if (m_callbacks.onUDReceived) {
                        m_callbacks.onUDReceived(ud);
                    }
                }
                break;
            }
            case Core::CommandCode::NK_UPDATE: {
                Data::NK nk;
                if (Serialization::deserializeNK(payload, payloadSize, nk)) {
                    emit nkReceived(nk);
                    if (m_callbacks.onNKReceived) {
                        m_callbacks.onNKReceived(nk);
                    }
                }
                break;
            }
            case Core::CommandCode::BEKP_UPDATE: {
                Data::BEKP bekp;
                if (Serialization::deserializeBEKP(payload, payloadSize, bekp)) {
                    emit bekpReceived(bekp);
                    if (m_callbacks.onBEKPReceived) {
                        m_callbacks.onBEKPReceived(bekp);
                    }
                }
                break;
            }
            case Core::CommandCode::METEO_UPDATE: {
                Data::Meteo meteo;
                if (Serialization::deserializeMeteo(payload, payloadSize, meteo)) {
                    emit meteoReceived(meteo);
                    if (m_callbacks.onMeteoReceived) {
                        m_callbacks.onMeteoReceived(meteo);
                    }
                }
                break;
            }
            case Core::CommandCode::FLAG_DETECTED: {
                if (payloadSize >= 2) {
                    Data::UpdateFlagDetected flag;
                    flag.type = static_cast<Data::EntityType>(payload[0]);
                    flag.hasBeenDetected = payload[1] != 0;
                    emit flagDetected(flag);
                    if (m_callbacks.onFlagDetected) {
                        m_callbacks.onFlagDetected(flag);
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


    void PM_COD::sendUdpPortToServer()
    {
        if (!m_connected || !m_tcpSocket) return;

        uint8_t buffer[2];
        buffer[0] = static_cast<uint8_t>(m_udpPort & 0xFF);
        buffer[1] = static_cast<uint8_t>((m_udpPort >> 8) & 0xFF);

        sendCommand(Core::CommandCode::CLIENT_UDP_PORT, buffer, 2);
    }
    bool PM_COD::sendInitialization(const Data::NK& nk, const Data::BEKP& bekp, const Data::Meteo& meteo)
    {
        uint8_t buffer[256];
        size_t offset = 0;

        offset += Serialization::serializeNK(nk, buffer + offset, sizeof(buffer) - offset);
        offset += Serialization::serializeBEKP(bekp, buffer + offset, sizeof(buffer) - offset);
        offset += Serialization::serializeMeteo(meteo, buffer + offset, sizeof(buffer) - offset);

        return sendCommand(Core::CommandCode::INIT_COMPONENTS, buffer, offset);
    }

    bool PM_COD::sendNK(const Data::NK& nk)
    {
        uint8_t buffer[64];
        size_t size = Serialization::serializeNK(nk, buffer, sizeof(buffer));
        return sendCommand(Core::CommandCode::NK_UPDATE, buffer, size);
    }

    bool PM_COD::sendBEKP(const Data::BEKP& bekp)
    {
        uint8_t buffer[64];
        size_t size = Serialization::serializeBEKP(bekp, buffer, sizeof(buffer));
        return sendCommand(Core::CommandCode::BEKP_UPDATE, buffer, size);
    }

    bool PM_COD::sendMeteo(const Data::Meteo& meteo)
    {
        uint8_t buffer[64];
        size_t size = Serialization::serializeMeteo(meteo, buffer, sizeof(buffer));
        return sendCommand(Core::CommandCode::METEO_UPDATE, buffer, size);
    }

    bool PM_COD::sendRD(const Data::RD& rd)
    {
        uint8_t buffer[64];
        size_t size = Serialization::serializeRD(rd, buffer, sizeof(buffer));
        return sendCommand(Core::CommandCode::RD_UPDATE, buffer, size);
    }

    bool PM_COD::sendUD(const Data::UD& ud)
    {
        uint8_t buffer[64];
        size_t size = Serialization::serializeUD(ud, buffer, sizeof(buffer));
        return sendCommand(Core::CommandCode::UD_UPDATE, buffer, size);
    }

    bool PM_COD::sendProcess(const Data::Process& process)
    {
        uint8_t buffer[32];
        size_t size = Serialization::serializeProcess(process, buffer, sizeof(buffer));
        return sendCommand(Core::CommandCode::PROCESS, buffer, size);
    }

    bool PM_COD::sendFlagDetected(const Data::UpdateFlagDetected& flag)
    {
        uint8_t buffer[3];  // было 2
        buffer[0] = static_cast<uint8_t>(flag.type);
        buffer[1] = flag.hasBeenDetected ? 1 : 0;
        buffer[2] = 0;  // фиктивный байт, чтобы размер стал 3
        return sendCommand(Core::CommandCode::FLAG_DETECTED, buffer, 3);
    }

    bool PM_COD::writeFullStateToWarmBuffer(const Data::RD& rd, const Data::UD& ud,
                                             const Data::Meteo& meteo, const Data::NK& nk,
                                             const Data::BEKP& bekp, const Data::Process& process)
    {
        auto transaction = m_warmBuffer.beginWrite();
        if (!transaction) return false;

        transaction->rd = rd;
        transaction->ud = ud;
        transaction->meteo = meteo;
        transaction->nk = nk;
        transaction->bekp = bekp;
        transaction->process = process;

        return transaction.commit();
    }

    void PM_COD::emitError(const QString& error)
    {
        emit errorOccurred(error);
        if (m_callbacks.onError) {
            m_callbacks.onError(error);
        }
    }

    void PM_COD::disconnectFromServer()
    {
        m_connected = false;

        if (m_tcpSocket) {
            m_tcpSocket->disconnectFromHost();
            m_tcpSocket->deleteLater();
            m_tcpSocket = nullptr;
        }

        if (m_udpSocket) {
            m_udpSocket->close();
        }

        // Сбрасываем состояние
        m_connected = false;
    }

    void PM_COD::onTcpConnected()
    {
        qDebug() << "[PM_COD] TCP Connected!";
        m_connected = true;

        // Отправляем серверу наш UDP-порт для приема телеметрии
        sendUdpPortToServer();

        // Вызываем сигналы и колбэки
        emit connected();
        if (m_callbacks.onConnected) {
            m_callbacks.onConnected();
        }
    }

    void PM_COD::onTcpDisconnected()
    {
        qDebug() << "[PM_COD] TCP Disconnected!";

        // Вызываем сигналы и колбэки
        emit disconnected();
        if (m_callbacks.onDisconnected) {
            m_callbacks.onDisconnected();
        }

        // Очищаем ресурсы
        if (m_tcpSocket) {
            m_tcpSocket->deleteLater();
            m_tcpSocket = nullptr;
        }
        if (m_udpSocket) {
            m_udpSocket->close();
        }

        m_connected = false;
        m_udpPort = 0;
    }

    bool PM_COD::sendCommand(Core::CommandCode code, const uint8_t* payload, size_t payloadSize)
    {
        return sendCommandDynamic(code, payload, payloadSize);
    }

    bool PM_COD::sendCommandDynamic(Core::CommandCode code, const uint8_t* payload, size_t payloadSize)
    {
        if (!m_connected || !m_tcpSocket) return false;

        size_t totalSize = 5 + payloadSize;
        QByteArray packet;
        packet.resize(static_cast<int>(totalSize));

        uint8_t* buffer = reinterpret_cast<uint8_t*>(packet.data());
        buffer[0] = static_cast<uint8_t>(code);

        // Увеличиваем sequenceNum, но пока не используем в пакете
        ++m_sequenceNum;

        std::memcpy(buffer + 1, &payloadSize, sizeof(uint32_t));
        std::memcpy(buffer + 5, payload, payloadSize);

        qint64 written = m_tcpSocket->write(packet);
        return written == static_cast<qint64>(totalSize);
    }

    void PM_COD::processUdpData(const QByteArray& data)
    {
        // Этот метод теперь также обрабатывает TCP данные телеметрии
        processTelemetryData(data);

        /*    void PM_COD::processUdpData(const QByteArray& data)
    {
        qDebug() << "[PM_COD] UDP RX:" << data.size() << "bytes";

        const uint8_t* buffer = reinterpret_cast<const uint8_t*>(data.constData());
        size_t bufferSize = static_cast<size_t>(data.size());
        size_t offset = 0;

        // Обрабатываем все пакеты в датаграмме (на случай, если их несколько)
        while (offset + 5 <= bufferSize) {
            // Читаем заголовок: 1 байт — код команды, 4 байта — размер payload
            uint8_t commandCode = buffer[offset];
            uint32_t payloadSize;
            std::memcpy(&payloadSize, buffer + offset + 1, sizeof(uint32_t));

            // Проверяем, что весь пакет помещается в буфер
            if (offset + 5 + payloadSize > bufferSize) {
                qDebug() << "[PM_COD] UDP: incomplete packet, breaking";
                break;
            }

            const uint8_t* payload = buffer + offset + 5;

            // Обрабатываем только команды телеметрии
            if (static_cast<Core::CommandCode>(commandCode) == Core::CommandCode::TELEMETRY_UPDATE) {
                Data::TelemetryUpdate update;
                if (Serialization::deserializeTelemetry(payload, payloadSize, update)) {
                    qDebug() << "[PM_COD] Telemetry OK: type=" << (int)update.type
                             << " x=" << update.x << " y=" << update.y;

                    m_hotBuffer.writeTelemetry(update);
                    emit telemetryReceived(update);
                    if (m_callbacks.onTelemetryReceived) {
                        m_callbacks.onTelemetryReceived(update);
                    }
                } else {
                    qDebug() << "[PM_COD] Telemetry deserialize FAILED, payloadSize=" << payloadSize;
                }
            } else {
                qDebug() << "[PM_COD] UDP: unexpected command code:" << commandCode;
            }

            offset += 5 + payloadSize;
        }
    }


*/
    }

    void PM_COD::processTelemetryData(const QByteArray& data)
    {
        qDebug() << "[PM_COD] Processing telemetry data:" << data.size() << "bytes";

        const uint8_t* buffer = reinterpret_cast<const uint8_t*>(data.constData());
        size_t bufferSize = static_cast<size_t>(data.size());
        size_t offset = 0;

        while (offset + 5 <= bufferSize) {
            uint8_t commandCode = buffer[offset];
            uint32_t payloadSize;
            std::memcpy(&payloadSize, buffer + offset + 1, sizeof(uint32_t));

            if (offset + 5 + payloadSize > bufferSize) {
                qDebug() << "[PM_COD] Incomplete packet, breaking";
                break;
            }

            const uint8_t* payload = buffer + offset + 5;

            if (static_cast<Core::CommandCode>(commandCode) == Core::CommandCode::TELEMETRY_UPDATE) {
                Data::TelemetryUpdate update;
                if (Serialization::deserializeTelemetry(payload, payloadSize, update)) {
                    qDebug() << "[PM_COD] Telemetry OK: type=" << (int)update.type
                             << " x=" << update.x << " y=" << update.y;

                    m_hotBuffer.writeTelemetry(update);
                    emit telemetryReceived(update);
                    if (m_callbacks.onTelemetryReceived) {
                        m_callbacks.onTelemetryReceived(update);
                    }
                } else {
                    qDebug() << "[PM_COD] Telemetry deserialize FAILED";
                }
            }

            offset += 5 + payloadSize;
        }
    }

} // namespace Interface
} // namespace NetworkLib
