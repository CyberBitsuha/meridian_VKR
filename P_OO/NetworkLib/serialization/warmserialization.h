#pragma once
#include <cstdint>
#include "../data/meteo.h"
#include "../data/nk.h"
#include "../data/rd.h"
#include "../data/ud.h"
#include "../data/bekp.h"
#include "../data/control.h"
#include "../serialization/SerializationSizes.h"

namespace NetworkLib {
namespace Serialization {

size_t serializeRD(const Data::RD& rd, uint8_t* buffer, size_t bufferSize);
bool deserializeRD(const uint8_t* buffer, size_t bufferSize, Data::RD& out);

size_t serializeUD(const Data::UD& ud, uint8_t* buffer, size_t bufferSize);
bool deserializeUD(const uint8_t* buffer, size_t bufferSize, Data::UD& out);

size_t serializeNK(const Data::NK& nk, uint8_t* buffer, size_t bufferSize);
bool deserializeNK(const uint8_t* buffer, size_t bufferSize, Data::NK& out);

size_t serializeBEKP(const Data::BEKP& bekp, uint8_t* buffer, size_t bufferSize);
bool deserializeBEKP(const uint8_t* buffer, size_t bufferSize, Data::BEKP& out);

size_t serializeMeteo(const Data::Meteo& meteo, uint8_t* buffer, size_t bufferSize);
bool deserializeMeteo(const uint8_t* buffer, size_t bufferSize, Data::Meteo& out);

size_t serializeProcess(const Data::Process& process, uint8_t* buffer, size_t bufferSize);
bool deserializeProcess(const uint8_t* buffer, size_t bufferSize, Data::Process& out);

size_t serializeMainResult(const Data::MainResult& result, uint8_t* buffer, size_t bufferSize);
bool deserializeMainResult(const uint8_t* buffer, size_t bufferSize, Data::MainResult& out);

size_t serializeFullState(const Data::RD& rd, const Data::UD& ud,
                          const Data::Meteo& meteo, const Data::NK& nk,
                          const Data::BEKP& bekp, const Data::Process& process,
                          uint8_t* buffer, size_t bufferSize);

bool deserializeFullState(const uint8_t* buffer, size_t bufferSize,
                          Data::RD& rd, Data::UD& ud, Data::Meteo& meteo,
                          Data::NK& nk, Data::BEKP& bekp, Data::Process& process);

const size_t getSerializedSize(const Data::RD&);
const size_t getSerializedSize(const Data::UD&);
const size_t getSerializedSize(const Data::NK&);
const size_t getSerializedSize(const Data::BEKP&);
const size_t getSerializedSize(const Data::Meteo&);
const size_t getSerializedSize(const Data::Process&);
const size_t getSerializedSize(const Data::MainResult&);

} // namespace Serialization
} // namespace NetworkLib
