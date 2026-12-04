#pragma once
#include <cstdint>
#include "../data/update.h"
#include "../serialization/SerializationSizes.h"

namespace NetworkLib {
namespace Serialization {

size_t serializeTelemetry(const Data::TelemetryUpdate& update, uint8_t* buffer, size_t bufferSize);
bool deserializeTelemetry(const uint8_t* buffer, size_t bufferSize, Data::TelemetryUpdate& out);

size_t serializeTelemetryBatch(const Data::TelemetryUpdate* updates, size_t count,
                               uint8_t* buffer, size_t bufferSize);
size_t deserializeTelemetryBatch(const uint8_t* buffer, size_t bufferSize,
                                 Data::TelemetryUpdate* out, size_t maxCount);

const size_t getSerializedSize(const Data::TelemetryUpdate&);

const size_t getSerializedSizeBatch(size_t count);

} // namespace Serialization
} // namespace NetworkLib
