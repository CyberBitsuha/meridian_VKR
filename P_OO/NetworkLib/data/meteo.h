#pragma once
#include <cstdint>

namespace Data {

    /**
     * Метеорологические данные
     */
    struct Meteo {
        float windSpeed;       // Скорость ветра (м/с)
        float windDirection;   // Направление ветра (градусы, 0-360)
        uint8_t seaState;      // Состояние моря (баллы, 0-9)
        float cloudBase;       // Высота облачности (метры)
        float visibility;      // Видимость (метры)
    };

}