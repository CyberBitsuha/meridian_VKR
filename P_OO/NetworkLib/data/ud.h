#pragma once
#include "../data/types.h"

namespace Data {

    /**
     * Ударный дрон (УД)
     */
    struct UD {
        StateUD state;           // Состояние УД
        float x;                 // Координата X (метры)
        float y;                 // Координата Y (метры)
        float course;            // Курс (градусы, 0-360)
        float speed;             // Скорость (м/с)
        float height;            // Высота (метры)
    };

}
