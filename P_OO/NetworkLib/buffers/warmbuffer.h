#pragma once
#include <atomic>
#include <cstring>
#include "../data/meteo.h"
#include "../data/nk.h"
#include "../data/rd.h"
#include "../data/ud.h"
#include "../data/bekp.h"
#include "../data/control.h"
#include "../serialization/SerializationSizes.h"

namespace NetworkLib {
namespace Buffers {

struct SystemState {
    Data::RD rd;
    Data::UD ud;
    Data::Meteo meteo;
    Data::NK nk;
    Data::BEKP bekp;
    Data::Process process;

    SystemState() {
        reset();
    }

    void reset() {
        rd = Data::RD{};
        ud = Data::UD{};
        meteo = Data::Meteo{};
        nk = Data::NK{};
        bekp = Data::BEKP{};
        process = Data::Process{};
    }

    bool isValid() const {
        return true;
    }
};

class WarmBuffer {
public:
    WarmBuffer()
        : m_frontIndex(0)
        , m_updatePending(false)
        , m_writeActive(false) {
        m_buffers[0] = SystemState{};
        m_buffers[1] = SystemState{};
    }

    ~WarmBuffer() = default;

    WarmBuffer(const WarmBuffer&) = delete;
    WarmBuffer& operator=(const WarmBuffer&) = delete;

    class WriteTransaction {
        friend class WarmBuffer;
        WriteTransaction(SystemState* state, WarmBuffer* buffer)
            : m_state(state), m_buffer(buffer), m_active(true) {}
    public:
        ~WriteTransaction() {
            if (m_active) {
                m_buffer->cancelWrite();
            }
        }

        WriteTransaction(const WriteTransaction&) = delete;
        WriteTransaction& operator=(const WriteTransaction&) = delete;

        WriteTransaction(WriteTransaction&& other)
            : m_state(other.m_state), m_buffer(other.m_buffer), m_active(other.m_active) {
            other.m_active = false;
        }

        WriteTransaction& operator=(WriteTransaction&& other) {
            if (this != &other) {
                if (m_active) m_buffer->cancelWrite();
                m_state = other.m_state;
                m_buffer = other.m_buffer;
                m_active = other.m_active;
                other.m_active = false;
            }
            return *this;
        }

        explicit operator bool() const {
            return m_active && m_state != nullptr;
        }

        SystemState* operator->() { return m_state; }
        SystemState& operator*() { return *m_state; }

        bool commit() {
            if (!m_active) return false;
            m_active = false;
            return m_buffer->commitWrite();
        }

    private:
        SystemState* m_state;
        WarmBuffer* m_buffer;
        bool m_active;
    };

    WriteTransaction beginWrite() {
        if (m_writeActive) return WriteTransaction(nullptr, this);
        m_writeActive = true;
        return WriteTransaction(&m_buffers[getBackIndex()], this);
    }

    bool writeRD(const Data::RD& rd) {
        if (!m_writeActive) return false;
        m_buffers[getBackIndex()].rd = rd;
        return true;
    }

    bool writeUD(const Data::UD& ud) {
        if (!m_writeActive) return false;
        m_buffers[getBackIndex()].ud = ud;
        return true;
    }

    bool writeMeteo(const Data::Meteo& meteo) {
        if (!m_writeActive) return false;
        m_buffers[getBackIndex()].meteo = meteo;
        return true;
    }

    bool writeNK(const Data::NK& nk) {
        if (!m_writeActive) return false;
        m_buffers[getBackIndex()].nk = nk;
        return true;
    }

    bool writeBEKP(const Data::BEKP& bekp) {
        if (!m_writeActive) return false;
        m_buffers[getBackIndex()].bekp = bekp;
        return true;
    }

    bool writeProcess(const Data::Process& process) {
        if (!m_writeActive) return false;
        m_buffers[getBackIndex()].process = process;
        return true;
    }

    bool commitWrite() {
        if (!m_writeActive) return false;
        swapBuffers();
        m_writeActive = false;
        m_updatePending = true;
        return true;
    }

    void cancelWrite() {
        m_writeActive = false;
    }

    const SystemState& readState() const {
        return m_buffers[m_frontIndex];
    }

    void readState(SystemState& out) const {
        out = m_buffers[m_frontIndex];
    }

    bool hasUpdate() const {
        return m_updatePending;
    }

    void markUpdateConsumed() {
        m_updatePending = false;
    }

    void reset() {
        m_buffers[0].reset();
        m_buffers[1].reset();
        m_frontIndex = 0;
        m_updatePending = false;
        m_writeActive = false;
    }

    static const size_t singleSetSize() {
        return Serialization::Sizes::FullState;
    }

    static const size_t bufferSize() {
        return 2 * Serialization::Sizes::FullState;
    }

private:
    int getBackIndex() const {
        return (m_frontIndex == 0) ? 1 : 0;
    }

    void swapBuffers() {
        m_frontIndex = getBackIndex();
    }

    SystemState m_buffers[2];
    int m_frontIndex;
    bool m_updatePending;
    bool m_writeActive;
};

} // namespace Buffers
} // namespace NetworkLib
