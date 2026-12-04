#include "warmserialization.h"
#include <cstring>

namespace NetworkLib {
namespace Serialization {

const size_t getSerializedSize(const Data::RD&)      { return Sizes::RD; }
const size_t getSerializedSize(const Data::UD&)      { return Sizes::UD; }
const size_t getSerializedSize(const Data::NK&)      { return Sizes::NK; }
const size_t getSerializedSize(const Data::BEKP&)    { return Sizes::BEKP; }
const size_t getSerializedSize(const Data::Meteo&)   { return Sizes::Meteo; }
const size_t getSerializedSize(const Data::Process&) { return Sizes::Process; }
const size_t getSerializedSize(const Data::MainResult&) { return Sizes::MainResult; }

size_t serializeRD(const Data::RD& rd, uint8_t* buffer, size_t bufferSize) {
    const size_t requiredSize = Sizes::RD;
    if (bufferSize < requiredSize) return 0;

    size_t offset = 0;
    buffer[offset++] = static_cast<int8_t>(rd.state);
    std::memcpy(buffer + offset, &rd.x, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &rd.y, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &rd.course, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &rd.speed, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &rd.height, sizeof(float)); offset += sizeof(float);
    buffer[offset++] = static_cast<int8_t>(rd.vVideo);
    std::memcpy(buffer + offset, &rd.bearingCamera, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &rd.pitchCamera, sizeof(float)); offset += sizeof(float);

    return offset;
}

bool deserializeRD(const uint8_t* buffer, size_t bufferSize, Data::RD& out) {
    const size_t requiredSize = Sizes::RD;
    if (bufferSize < requiredSize) return false;

    size_t offset = 0;
    out.state = static_cast<Data::StateRD>(buffer[offset++]);
    std::memcpy(&out.x, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.y, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.course, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.speed, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.height, buffer + offset, sizeof(float)); offset += sizeof(float);
    out.vVideo = static_cast<Data::VideoCameraRD>(buffer[offset++]);
    std::memcpy(&out.bearingCamera, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.pitchCamera, buffer + offset, sizeof(float));

    return true;
}

size_t serializeUD(const Data::UD& ud, uint8_t* buffer, size_t bufferSize) {
    const size_t requiredSize = Sizes::UD;
    if (bufferSize < requiredSize) return 0;

    size_t offset = 0;
    buffer[offset++] = static_cast<int8_t>(ud.state);
    std::memcpy(buffer + offset, &ud.x, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &ud.y, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &ud.course, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &ud.speed, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &ud.height, sizeof(float)); offset += sizeof(float);

    return offset;
}

bool deserializeUD(const uint8_t* buffer, size_t bufferSize, Data::UD& out) {
    const size_t requiredSize = Sizes::UD;
    if (bufferSize < requiredSize) return false;

    size_t offset = 0;
    out.state = static_cast<Data::StateUD>(buffer[offset++]);
    std::memcpy(&out.x, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.y, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.course, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.speed, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.height, buffer + offset, sizeof(float));

    return true;
}

size_t serializeNK(const Data::NK& nk, uint8_t* buffer, size_t bufferSize) {
    const size_t requiredSize = Sizes::NK;
    if (bufferSize < requiredSize) return 0;

    size_t offset = 0;
    buffer[offset++] = static_cast<int8_t>(nk.state);
    std::memcpy(buffer + offset, &nk.x, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &nk.y, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &nk.course, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &nk.speed, sizeof(float)); offset += sizeof(float);

    return offset;
}

bool deserializeNK(const uint8_t* buffer, size_t bufferSize, Data::NK& out) {
    const size_t requiredSize = Sizes::NK;
    if (bufferSize < requiredSize) return false;

    size_t offset = 0;
    out.state = static_cast<Data::State>(buffer[offset++]);
    std::memcpy(&out.x, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.y, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.course, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.speed, buffer + offset, sizeof(float));

    return true;
}

size_t serializeBEKP(const Data::BEKP& bekp, uint8_t* buffer, size_t bufferSize) {
    const size_t requiredSize = Sizes::BEKP;
    if (bufferSize < requiredSize) return 0;

    size_t offset = 0;
    buffer[offset++] = static_cast<int8_t>(bekp.state);
    std::memcpy(buffer + offset, &bekp.x, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &bekp.y, sizeof(float)); offset += sizeof(float);
    buffer[offset++] = bekp.hasBeenDetected ? 1 : 0;
    std::memcpy(buffer + offset, &bekp.course, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &bekp.bearing, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &bekp.speed, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &bekp.trad, sizeof(float)); offset += sizeof(float);

    return offset;
}

bool deserializeBEKP(const uint8_t* buffer, size_t bufferSize, Data::BEKP& out) {
    const size_t requiredSize = Sizes::BEKP;
    if (bufferSize < requiredSize) return false;

    size_t offset = 0;
    out.state = static_cast<Data::State>(buffer[offset++]);
    std::memcpy(&out.x, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.y, buffer + offset, sizeof(float)); offset += sizeof(float);
    out.hasBeenDetected = buffer[offset++] != 0;
    std::memcpy(&out.course, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.bearing, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.speed, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.trad, buffer + offset, sizeof(float));

    return true;
}

size_t serializeMeteo(const Data::Meteo& meteo, uint8_t* buffer, size_t bufferSize) {
    const size_t requiredSize = Sizes::Meteo;
    if (bufferSize < requiredSize) return 0;

    size_t offset = 0;
    std::memcpy(buffer + offset, &meteo.windSpeed, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &meteo.windDirection, sizeof(float)); offset += sizeof(float);
    buffer[offset++] = meteo.seaState;
    std::memcpy(buffer + offset, &meteo.cloudBase, sizeof(float)); offset += sizeof(float);
    std::memcpy(buffer + offset, &meteo.visibility, sizeof(float)); offset += sizeof(float);

    return offset;
}

bool deserializeMeteo(const uint8_t* buffer, size_t bufferSize, Data::Meteo& out) {
    const size_t requiredSize = Sizes::Meteo;
    if (bufferSize < requiredSize) return false;

    size_t offset = 0;
    std::memcpy(&out.windSpeed, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.windDirection, buffer + offset, sizeof(float)); offset += sizeof(float);
    out.seaState = buffer[offset++];
    std::memcpy(&out.cloudBase, buffer + offset, sizeof(float)); offset += sizeof(float);
    std::memcpy(&out.visibility, buffer + offset, sizeof(float));

    return true;
}

size_t serializeProcess(const Data::Process& process, uint8_t* buffer, size_t bufferSize) {
    const size_t requiredSize = Sizes::Process;
    if (bufferSize < requiredSize) return 0;

    size_t offset = 0;
    buffer[offset++] = static_cast<uint8_t>(process.status);
    buffer[offset++] = static_cast<uint8_t>(process.stage);
    buffer[offset++] = static_cast<uint8_t>(process.mode);
    std::memcpy(buffer + offset, &process.mTime, sizeof(uint16_t));
    offset += sizeof(uint16_t);

    return offset;
}

bool deserializeProcess(const uint8_t* buffer, size_t bufferSize, Data::Process& out) {
    const size_t requiredSize = Sizes::Process;
    if (bufferSize < requiredSize) return false;

    size_t offset = 0;
    out.status = static_cast<Data::StatusModulation>(buffer[offset++]);
    out.stage = static_cast<Data::StageModulation>(buffer[offset++]);
    out.mode = static_cast<Data::ExecutionMode>(buffer[offset++]);
    std::memcpy(&out.mTime, buffer + offset, sizeof(uint16_t));

    return true;
}

size_t serializeMainResult(const Data::MainResult& result, uint8_t* buffer, size_t bufferSize) {
    const size_t requiredSize = Sizes::MainResult;
    if (bufferSize < requiredSize) return 0;

    size_t offset = 0;
    buffer[offset++] = result.destructionBEKP ? 1 : 0;
    std::memcpy(buffer + offset, &result.distanceDestructBEKP, sizeof(float));
    offset += sizeof(float);
    std::memcpy(buffer + offset, &result.timeDestructBEKP, sizeof(int64_t));
    offset += sizeof(int64_t);

    return offset;
}

bool deserializeMainResult(const uint8_t* buffer, size_t bufferSize, Data::MainResult& out) {
    const size_t requiredSize = Sizes::MainResult;
    if (bufferSize < requiredSize) return false;

    size_t offset = 0;
    out.destructionBEKP = buffer[offset++] != 0;
    std::memcpy(&out.distanceDestructBEKP, buffer + offset, sizeof(float));
    offset += sizeof(float);
    std::memcpy(&out.timeDestructBEKP, buffer + offset, sizeof(int64_t));

    return true;
}

size_t serializeFullState(const Data::RD& rd, const Data::UD& ud,
                          const Data::Meteo& meteo, const Data::NK& nk,
                          const Data::BEKP& bekp, const Data::Process& process,
                          uint8_t* buffer, size_t bufferSize) {
    const size_t requiredSize = Sizes::FullState;
    if (bufferSize < requiredSize) return 0;

    size_t offset = 0;
    offset += serializeRD(rd, buffer + offset, bufferSize - offset);
    offset += serializeUD(ud, buffer + offset, bufferSize - offset);
    offset += serializeMeteo(meteo, buffer + offset, bufferSize - offset);
    offset += serializeNK(nk, buffer + offset, bufferSize - offset);
    offset += serializeBEKP(bekp, buffer + offset, bufferSize - offset);
    offset += serializeProcess(process, buffer + offset, bufferSize - offset);

    return offset;
}

bool deserializeFullState(const uint8_t* buffer, size_t bufferSize,
                          Data::RD& rd, Data::UD& ud, Data::Meteo& meteo,
                          Data::NK& nk, Data::BEKP& bekp, Data::Process& process) {
    const size_t requiredSize = Sizes::FullState;
    if (bufferSize < requiredSize) return false;

    size_t offset = 0;

    if (!deserializeRD(buffer + offset, Sizes::RD, rd)) return false;
    offset += Sizes::RD;

    if (!deserializeUD(buffer + offset, Sizes::UD, ud)) return false;
    offset += Sizes::UD;

    if (!deserializeMeteo(buffer + offset, Sizes::Meteo, meteo)) return false;
    offset += Sizes::Meteo;

    if (!deserializeNK(buffer + offset, Sizes::NK, nk)) return false;
    offset += Sizes::NK;

    if (!deserializeBEKP(buffer + offset, Sizes::BEKP, bekp)) return false;
    offset += Sizes::BEKP;

    if (!deserializeProcess(buffer + offset, Sizes::Process, process)) return false;

    return true;
}

} // namespace Serialization
} // namespace NetworkLib
