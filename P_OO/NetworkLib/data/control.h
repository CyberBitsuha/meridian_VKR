#pragma once
#include "../data/types.h"
#include "../data/nk.h"
#include "../data/bekp.h"

namespace Data {

    /**
     * Процесс выполнения миссии
     */
    struct Process {
        StatusModulation status;          // Состояние модуляции
        StageModulation stage;            // Этап модуляции
        ExecutionMode mode;               // Режим выполнения
        uint16_t mTime;                   // Масштаб времени (секунды)
    };

    /**
     * Основной результат
     */
    struct MainResult {
        bool destructionBEKP;             // Флаг: БЕК-П уничтожен
        float distanceDestructBEKP;       // Дистанция до уничтожения (метры)
        int64_t timeDestructBEKP;         // Время уничтожения (секунды)
    };

}
