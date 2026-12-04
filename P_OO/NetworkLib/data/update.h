#pragma once
#include "../data/types.h"

namespace Data {

    /**
     * Обновление телеметрии
     */
    struct TelemetryUpdate {
        EntityType type;         // Тип объекта
        float x;                 // Координата X (метры)
        float y;                 // Координата Y (метры)
    };

    struct UpdateFlagDetected{
        EntityType type;         // Тип объекта
        bool hasBeenDetected;    // Флаг: БЕК-П обнаружен
    };
}
