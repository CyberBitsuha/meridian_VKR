#pragma once
#include "../data/types.h"

namespace Data {

    /**
     * Разведывательный дрон (РД)
     */
    struct RD {
        StateRD state;                  // Состояние РД
        float x;                        // Координата X (метры)
        float y;                        // Координата Y (метры)
        float course;                   // Курс (градусы, 0-360)
        float speed;                    // Скорость (м/с)
        float height;                   // Высота (метры)
        VideoCameraRD vVideo;           // Состояние видеокамеры
        float bearingCamera;            // Пеленг камеры (градусы, 0-360)
        float pitchCamera;              // Тангаж камеры (градусы)
    };

}
