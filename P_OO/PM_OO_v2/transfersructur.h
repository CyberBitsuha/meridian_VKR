#ifndef TRANSFERSRUCTUR_H
#define TRANSFERSRUCTUR_H

#include <cstdint>

class TransferSructur
{
public:
    TransferSructur();

    // --- Энумы ---
    enum class StateRD : int8_t { Destruction = -1, NotEntered = 0, InBoarding = 1, GoToTPP1 = 2, InTPP1 = 3, GoToTB = 4, InTB = 5, HoldPosition = 6, GoToTPP2 = 7, InTPP2 = 8 };
    enum class VideoCameraRD : int8_t { Disable = 0, EnabledSearch = 1, EnabledCatch = 2 };
    enum class StateUD : int8_t { Destruction = -1, NotEntered = 0, InBoarding = 1, GoByTask = 2, InTheDistanceFromTheBEKP = 3, GoToBEKP = 4 };
    enum class StateNK : int8_t { Destruction = -1, NotEntered = 0, Exists_MarchingSpeed = 1, Exists_MaxSpeed = 2 };
    enum class EntityType : uint8_t { NK = 0, BEKP = 1, PD = 2, UD = 3 };
    enum class ExecutionMode : uint8_t { Continuous = 0, StepByStep = 1, Staged = 2 };

    // --- Структуры входящих данных ---
    struct RD {
        StateRD state;
        float x; float y; float course; float speed; float height;
        VideoCameraRD fVideo; float bearingCamera; float pitchCamera;
    };

    struct UD {
        StateUD state;
        float x; float y; float course; float speed; float height;
    };

    struct NK {
        StateNK state;
        float x; float y; float course; float speed;
    };

    struct BEKP {
        int8_t state; // На схеме State без конкретного энума
        float x; float y; float course; float bearing; float speed; float trad;
    };

    struct Meteo {
        float windSpeed; float windDirection; uint8_t seaState; float cloudBase; float visibility;
    };

    struct TelemetryUpdate {
        EntityType type; float x; float y;
    };
};

#endif // TRANSFERSRUCTUR_H
