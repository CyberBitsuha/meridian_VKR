#pragma once
#include "../data/types.h"

namespace Data {

    /**
     * Надводный корабль (НК)
     */
    struct NK {
        State state;           // Состояние
        float x;               // Координата X (метры)
        float y;               // Координата Y (метры)
        float course;          // Курс (градусы, 0-360)
        float speed;           // Скорость (м/с)
    };

}
