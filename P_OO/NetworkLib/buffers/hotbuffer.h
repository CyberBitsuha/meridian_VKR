#pragma once
#include <array>
#include <cstring>
#include <chrono>
#include "../data/update.h"
#include "../data/types.h"
#include "../serialization/SerializationSizes.h"

namespace NetworkLib {
namespace Buffers {

class HotBuffer {
public:
    HotBuffer(): m_lostPackets(0) {
        reset();
    }

    ~HotBuffer() = default;

    HotBuffer(const HotBuffer&) = delete;
    HotBuffer& operator=(const HotBuffer&) = delete;

    bool writeTelemetry(const Data::TelemetryUpdate& update) {
        size_t idx = getEntityIndex(static_cast<Data::EntityType>(update.type));
        if (idx >= Serialization::Sizes::MAX_HOT_ENTITIES) return false;

        if (m_entries[idx].valid && !m_entries[idx].consumed) {
            ++m_lostPackets;
        }

        m_entries[idx].data = update;
        m_entries[idx].timestampMs = getCurrentTimestampMs();
        m_entries[idx].valid = true;
        m_entries[idx].consumed = false;
        return true;
    }

    bool readTelemetry(Data::EntityType type, Data::TelemetryUpdate& out) {
        size_t idx = getEntityIndex(type);
        if (idx >= Serialization::Sizes::MAX_HOT_ENTITIES || !m_entries[idx].valid) return false;

        out = m_entries[idx].data;
        m_entries[idx].consumed = true;
        return true;
    }

    size_t getAllTelemetry(std::array<Data::TelemetryUpdate, Serialization::Sizes::MAX_HOT_ENTITIES>& out,
                           std::array<bool, Serialization::Sizes::MAX_HOT_ENTITIES>& valid) const {
        size_t count = 0;
        for (size_t i = 0; i < Serialization::Sizes::MAX_HOT_ENTITIES; ++i) {
            if (m_entries[i].valid) {
                out[i] = m_entries[i].data;
                valid[i] = true;
                ++count;
            } else {
                valid[i] = false;
            }
        }
        return count;
    }

    bool isDataFresh(Data::EntityType type, uint32_t maxAgeMs = Serialization::Sizes::TELEMETRY_FRESHNESS_MS) const {
        size_t idx = getEntityIndex(type);
        if (idx >= Serialization::Sizes::MAX_HOT_ENTITIES || !m_entries[idx].valid) return false;

        uint64_t now = getCurrentTimestampMs();
        return (now - m_entries[idx].timestampMs) < maxAgeMs;
    }

    void reset() {
        for (size_t i = 0; i < Serialization::Sizes::MAX_HOT_ENTITIES; ++i) {
            m_entries[i].data = Data::TelemetryUpdate{};
            m_entries[i].timestampMs = 0;
            m_entries[i].valid = false;
            m_entries[i].consumed = false;
        }
        m_lostPackets = 0;
    }

    size_t getLostPacketsCount() const {
        return m_lostPackets;
    }

    void resetStatistics() {
        m_lostPackets = 0;
    }

private:
    size_t getEntityIndex(Data::EntityType type) const {
        switch (type) {
        case Data::EntityType::NK:   return 0;
        case Data::EntityType::BEKP: return 1;
        case Data::EntityType::PD:   return 2;
        case Data::EntityType::UD:   return 3;
        default: return Serialization::Sizes::MAX_HOT_ENTITIES;
        }
    }
    uint64_t getCurrentTimestampMs() const {
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
    }

    struct EntityEntry {
        Data::TelemetryUpdate data;
        uint64_t timestampMs;
        bool valid;
        bool consumed;
    };

    std::array<EntityEntry, Serialization::Sizes::MAX_HOT_ENTITIES> m_entries;
    size_t m_lostPackets;
};

} // namespace Buffers
} // namespace NetworkLib