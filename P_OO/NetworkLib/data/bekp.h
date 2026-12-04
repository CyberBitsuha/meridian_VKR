#pragma once
#include "../data/types.h"

namespace Data {

    /**
     * Безэкипажный катер противника (БЕК-П)
     */
    struct BEKP {
        State state;           // Состояние
        float x;               // Координата X (метры)
        float y;               // Координата Y (метры
        bool hasBeenDetected;  // Флаг: БЕК-П обнаружен
        float course;          // Курс (градусы, 0-360)
        float bearing;         // Пеленг (градусы, 1-3600)
        float speed;           // Скорость (м/с)
        float trad;            // Скорость (колич. секунд в секунде, 1-3600)
    };

}
