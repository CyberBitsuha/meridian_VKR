#pragma once
#include <cstddef>

namespace NetworkLib {
namespace Serialization {
namespace Sizes {

const size_t RD = 30;           // state(1) + 5×float(20) + vVideo(1) + 2×float(8)
const size_t UD = 21;           // state(1) + 5×float(20)
const size_t NK = 17;           // state(1) + 4×float(16)
const size_t BEKP = 26;         // state(1) + 3×float(12) + bool(1) + 3×float(12)
const size_t Meteo = 17;        // 4×float(16) + seaState(1)
const size_t Process = 5;       // 3×uint8(3) + uint16(2)
const size_t MainResult = 13;   // bool(1) + float(4) + int64(8)

const size_t FullState = RD + UD + Meteo + NK + BEKP + Process;
const size_t Telemetry = 9;     // type(1) + x(4) + y(4)

const size_t MAX_HOT_ENTITIES = 4;
const size_t HOT_BUFFER_SIZE = MAX_HOT_ENTITIES * Telemetry;
const size_t TELEMETRY_FRESHNESS_MS = 100;

} // namespace Sizes
} // namespace Serialization
} // namespace NetworkLib
