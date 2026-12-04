#ifndef NETWORKLIB_CORE_COMMANDS_H
#define NETWORKLIB_CORE_COMMANDS_H

#include <cstdint>
#include "../data/control.h"
#include "../data/nk.h"
#include "../data/bekp.h"
#include "../data/rd.h"
#include "../data/ud.h"
#include "../data/meteo.h"
#include "../data/update.h"

namespace NetworkLib {
namespace Core {

/**
 * @brief Коды команд сетевого протокола
 */
enum class CommandCode : uint8_t {
    INIT_COMPONENTS = 0x01,      // Инициализация компонентов
    PROCESS = 0x02,              // Управление процессом (старт/стоп/этап)
    METEO_UPDATE = 0x03,         // Обновление метеоданных
    BEKP_UPDATE = 0x04,          // Обновление данных БЭК-П
    MAIN_RESULT = 0x05,          // Финальный результат
    TELEMETRY_UPDATE = 0x06,     // Телеметрия (горячий поток)
    NK_UPDATE = 0x07,            // Обновление данных НК
    RD_UPDATE = 0x08,            // Обновление данных РД
    UD_UPDATE = 0x09,            // Обновление данных УД
    FLAG_DETECTED = 0x0A,        // Флаг обнаружения
    CLIENT_UDP_PORT = 0x0B       // Сообщения клиента о своём UDP-порте
};

/**
 * @brief Заголовок команды (всегда 9 байт с упаковкой)
 */
#pragma pack(push, 1)
struct CommandHeader {
    CommandCode code;       // Код команды (1 байт)
    uint32_t payloadSize;   // Размер полезной нагрузки (4 байта)
    uint32_t sequenceNum;   // Номер последовательности (4 байта)

    CommandHeader() : code(CommandCode::INIT_COMPONENTS), payloadSize(0), sequenceNum(0) {}
    CommandHeader(CommandCode c, uint32_t size, uint32_t seq)
        : code(c), payloadSize(size), sequenceNum(seq) {}
};
#pragma pack(pop)

// ========== Структуры команд с полезной нагрузкой ==========

/**
 * @brief Команда инициализации компонентов
 * Полезная нагрузка идёт отдельно (последовательность структур)
 */
struct InitComponentsCommand {
    CommandHeader header;

    InitComponentsCommand() : header(CommandCode::INIT_COMPONENTS, 0, 0) {}

    InitComponentsCommand(uint32_t seq) : header(CommandCode::INIT_COMPONENTS, 0, seq) {}
};

/**
 * @brief Команда управления процессом (старт)
 */
struct ProcessCommand {
    CommandHeader header;
    Data::Process process;

    ProcessCommand() : header(CommandCode::PROCESS, sizeof(Data::Process), 0) {}

    ProcessCommand(uint32_t seq) : header(CommandCode::PROCESS, sizeof(Data::Process), seq) {}
};

/**
 * @brief Команда с результатом
 */
struct MainResultCommand {
    CommandHeader header;
    Data::MainResult result;

    MainResultCommand() : header(CommandCode::MAIN_RESULT, sizeof(Data::MainResult), 0) {}

    MainResultCommand(uint32_t seq) : header(CommandCode::MAIN_RESULT, sizeof(Data::MainResult), seq) {}
};

/**
 * @brief Команда обновления НК
 */
struct NKCommand {
    CommandHeader header;
    Data::NK nk;

    NKCommand() : header(CommandCode::NK_UPDATE, sizeof(Data::NK), 0) {}

    NKCommand(uint32_t seq) : header(CommandCode::NK_UPDATE, sizeof(Data::NK), seq) {}
};

/**
 * @brief Команда обновления БЭК-П
 */
struct BEKPCommand {
    CommandHeader header;
    Data::BEKP bekp;

    BEKPCommand() : header(CommandCode::BEKP_UPDATE, sizeof(Data::BEKP), 0) {}

    BEKPCommand(uint32_t seq) : header(CommandCode::BEKP_UPDATE, sizeof(Data::BEKP), seq) {}
};

/**
 * @brief Команда обновления РД
 */
struct RDCommand {
    CommandHeader header;
    Data::RD rd;

    RDCommand() : header(CommandCode::RD_UPDATE, sizeof(Data::RD), 0) {}

    RDCommand(uint32_t seq) : header(CommandCode::RD_UPDATE, sizeof(Data::RD), seq) {}
};

/**
 * @brief Команда обновления УД
 */
struct UDCommand {
    CommandHeader header;
    Data::UD ud;

    UDCommand() : header(CommandCode::UD_UPDATE, sizeof(Data::UD), 0) {}

    UDCommand(uint32_t seq) : header(CommandCode::UD_UPDATE, sizeof(Data::UD), seq) {}
};

/**
 * @brief Команда обновления метеоданных
 */
struct MeteoCommand {
    CommandHeader header;
    Data::Meteo meteo;

    MeteoCommand() : header(CommandCode::METEO_UPDATE, sizeof(Data::Meteo), 0) {}

    MeteoCommand(uint32_t seq) : header(CommandCode::METEO_UPDATE, sizeof(Data::Meteo), seq) {}
};

/**
 * @brief Команда телеметрии
 */
struct TelemetryCommand {
    CommandHeader header;
    Data::TelemetryUpdate telemetry;

    TelemetryCommand() : header(CommandCode::TELEMETRY_UPDATE, sizeof(Data::TelemetryUpdate), 0) {}

    TelemetryCommand(uint32_t seq) : header(CommandCode::TELEMETRY_UPDATE, sizeof(Data::TelemetryUpdate), seq) {}
};

/**
 * @brief Команда флага обнаружения
 */
struct FlagDetectedCommand {
    CommandHeader header;
    Data::UpdateFlagDetected flag;

    FlagDetectedCommand() : header(CommandCode::FLAG_DETECTED, sizeof(Data::UpdateFlagDetected), 0) {}

    FlagDetectedCommand(uint32_t seq) : header(CommandCode::FLAG_DETECTED, sizeof(Data::UpdateFlagDetected), seq) {}
};

} // namespace Core
} // namespace NetworkLib

#endif // NETWORKLIB_CORE_COMMANDS_H