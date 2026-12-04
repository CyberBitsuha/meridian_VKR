#include "hotserialization.h"
#include <cstring>

namespace NetworkLib {
namespace Serialization {
const size_t getSerializedSize(const Data::TelemetryUpdate&) {
    return Sizes::Telemetry;
}

const size_t getSerializedSizeBatch(size_t count) {
    return count * Sizes::Telemetry;
}

size_t serializeTelemetry(const Data::TelemetryUpdate& update, uint8_t* buffer, size_t bufferSize) {
    const size_t requiredSize = Sizes::Telemetry;
    if (bufferSize < requiredSize) return 0;

    size_t offset = 0;
    buffer[offset++] = static_cast<uint8_t>(update.type);
    std::memcpy(buffer + offset, &update.x, sizeof(float));
    offset += sizeof(float);
    std::memcpy(buffer + offset, &update.y, sizeof(float));
    offset += sizeof(float);

    return offset;
}

bool deserializeTelemetry(const uint8_t* buffer, size_t bufferSize, Data::TelemetryUpdate& out) {
    const size_t requiredSize = Sizes::Telemetry;
    if (bufferSize < requiredSize) return false;

    size_t offset = 0;
    out.type = static_cast<Data::EntityType>(buffer[offset++]);
    std::memcpy(&out.x, buffer + offset, sizeof(float));
    offset += sizeof(float);
    std::memcpy(&out.y, buffer + offset, sizeof(float));

    return true;
}

size_t serializeTelemetryBatch(const Data::TelemetryUpdate* updates, size_t count,
                               uint8_t* buffer, size_t bufferSize) {
    const size_t entrySize = Sizes::Telemetry;
    size_t needed = count * entrySize;
    if (bufferSize < needed) return 0;

    size_t offset = 0;
    for (size_t i = 0; i < count; ++i) {
        offset += serializeTelemetry(updates[i], buffer + offset, bufferSize - offset);
    }
    return offset;
}

size_t deserializeTelemetryBatch(const uint8_t* buffer, size_t bufferSize,
                                 Data::TelemetryUpdate* out, size_t maxCount) {
    const size_t entrySize = Sizes::Telemetry;
    size_t offset = 0;
    size_t count = 0;

    while (offset + entrySize <= bufferSize && count < maxCount) {
        if (deserializeTelemetry(buffer + offset, bufferSize - offset, out[count])) {
            offset += entrySize;
            ++count;
        } else {
            break;
        }
    }
    return count;
}

} // namespace Serialization
} // namespace NetworkLib
