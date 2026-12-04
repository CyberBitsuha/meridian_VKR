#ifndef NETWORKLIB_CORE_CONFIG_H
#define NETWORKLIB_CORE_CONFIG_H

#include <QString>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <cstdint>

namespace NetworkLib {
namespace Core {

/**
     * @brief Общие настройки сети
     */
struct CommonConfig {
    QString protocol;          // "tcp" или "udp"
    uint16_t port;             // Порт по умолчанию
    size_t packetSizeBytes;    // Размер пакета

    CommonConfig()
        : protocol("tcp"), port(9090), packetSizeBytes(256) {}
};

/**
     * @brief Настройки сервера
     */
struct ServerConfig {
    QString listenIp;          // IP для прослушивания
    uint16_t listenPort;       // Порт для прослушивания
    size_t maxClients;         // Максимальное количество клиентов

    ServerConfig()
        : listenIp("127.0.0.1"), listenPort(9090), maxClients(10) {}
};

/**
     * @brief Настройки клиента
     */
struct ClientConfig {
    QString serverIp;          // IP сервера
    uint16_t serverPort;       // Порт сервера
    uint32_t clientId;         // ID клиента
    size_t ringBufferSize;     // Размер кольцевого буфера

    ClientConfig()
        : serverIp("127.0.0.1"), serverPort(9090), clientId(0), ringBufferSize(1024) {}
};

/**
     * @brief Полная сетевая конфигурация
     */
struct NetworkConfig {
    CommonConfig common;
    ServerConfig server;
    ClientConfig client;

    /**
         * @brief Загрузка конфигурации из JSON-файла
         * @param filename Путь к файлу
         * @return Загруженная конфигурация или значения по умолчанию при ошибке
         */
    static NetworkConfig loadFromFile(const QString& filename) {
        NetworkConfig config;

        QFile file(filename);
        if (!file.open(QIODevice::ReadOnly)) {
            return config; // Возвращаем значения по умолчанию
        }

        QByteArray data = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isObject()) {
            return config;
        }

        QJsonObject root = doc.object();

        // common
        if (root.contains("common") && root["common"].isObject()) {
            QJsonObject commonObj = root["common"].toObject();
            config.common.protocol = commonObj["protocol"].toString("tcp");
            config.common.port = static_cast<uint16_t>(commonObj["port"].toInt(9090));
            config.common.packetSizeBytes = static_cast<size_t>(commonObj["packet_size_bytes"].toInt(256));
        }

        // server
        if (root.contains("server") && root["server"].isObject()) {
            QJsonObject serverObj = root["server"].toObject();
            config.server.listenIp = serverObj["listen_ip"].toString("127.0.0.1");
            config.server.listenPort = static_cast<uint16_t>(serverObj["listen_port"].toInt(9090));
            config.server.maxClients = static_cast<size_t>(serverObj["max_clients"].toInt(10));
        }

        // client
        if (root.contains("client") && root["client"].isObject()) {
            QJsonObject clientObj = root["client"].toObject();
            config.client.serverIp = clientObj["server_ip"].toString("127.0.0.1");
            config.client.serverPort = static_cast<uint16_t>(clientObj["server_port"].toInt(9090));
            config.client.clientId = static_cast<uint32_t>(clientObj["client_id"].toInt(0));
            config.client.ringBufferSize = static_cast<size_t>(clientObj["ring_buffer_size"].toInt(1024));
        }

        return config;
    }

    /**
         * @brief Сохранение конфигурации в JSON-файл
         * @param filename Путь к файлу
         */
    void saveToFile(const QString& filename) const {
        QJsonObject root;

        // common
        QJsonObject commonObj;
        commonObj["protocol"] = common.protocol;
        commonObj["port"] = common.port;
        commonObj["packet_size_bytes"] = static_cast<int>(common.packetSizeBytes);
        root["common"] = commonObj;

        // server
        QJsonObject serverObj;
        serverObj["listen_ip"] = server.listenIp;
        serverObj["listen_port"] = server.listenPort;
        serverObj["max_clients"] = static_cast<int>(server.maxClients);
        root["server"] = serverObj;

        // client
        QJsonObject clientObj;
        clientObj["server_ip"] = client.serverIp;
        clientObj["server_port"] = client.serverPort;
        clientObj["client_id"] = static_cast<int>(client.clientId);
        clientObj["ring_buffer_size"] = static_cast<int>(client.ringBufferSize);
        root["client"] = clientObj;

        QJsonDocument doc(root);

        QFile file(filename);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(doc.toJson(QJsonDocument::Indented));
            file.close();
        }
    }
};

} // namespace Core
} // namespace NetworkLib

#endif // NETWORKLIB_CORE_CONFIG_H