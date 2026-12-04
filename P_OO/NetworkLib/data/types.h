#pragma once
#include <cstdint>

namespace Data {
    /**
     * Состояние разведывательного дрона (РД)
     */
    enum class StateRD : int8_t {
        Destruction = -1,               // Уничтожен
        NotEntered = 0,                 // Не введен
        InBoarding = 1,                 // На борту
        GoToTPP1 = 2,                   // В точку барражирования 1
        InTPP1 = 3,                     // В ТПП 1
        GoToTB = 4,                     // На точку
        InTB = 5,                       // В ТБ
        HoldPosition = 6,               // Удерживать
        GoToTPP2 = 7,                   // В точку барражирования 2
        InTPP2 = 8                      // В ТПП 2
    };

    /**
     * Состояние видеокамеры РД
     */
    enum class VideoCameraRD : int8_t {
        Disable = 0,                    // Не включена
        EnabledSearch = 1,              // Включена, осуществляется поиск
        EnabledCatch = 2                // Включена, хватает цели
    };

    /**
     * Состояние ударного дрона (УД)
     */
    enum class StateUD : int8_t {
        Destruction = -1,               // Уничтожен
        NotEntered = 0,                 // Не введен
        InBoarding = 1,                 // На борту
        GoByTask = 2,                   // Следует по задаче
        InTheDistanceFromTheBEKP = 3,   // В зоне поражения БЕК-П
        GoToBEKP = 4                    // Следует к БЕК-П
    };


    /**
     * Состояние объекта (для NK и BEKP)
     */
    enum class State : int8_t {
        Destruction = -1,               // Уничтожен
        NotEntered = 0,                 // Не введен
        Exists_MarchingSpeed = 1,       // Существует, идет маршевой скоростью
        Exists_MaxSpeed = 2             // Существует, идет максимальной скоростью
    };

    /**
     * Состояние модуляции
     */
    enum class StatusModulation : uint8_t {
        AtTheStart = 0,                 // На старте
        InProgress = 1,                 // Выполняется
        Pause = 2,                      // На паузе
        Completed = 3                   // Завершен
    };

    /**
     * Этапы модуляции
     */
    enum class StageModulation : uint8_t {
        EnteringDefaultParameters = 0,  // Ввод начальных параметров
        HKPerformsTheDeployment = 1,    // НК выполняет развертывание
        PreparingForTheLaunchPD = 2,    // Подготовка РД к старту
        LaunchPD = 3,                   // Старт РД и полет в точку ТП
        PDFightToTB = 4,                // Полет РД в точку барражирования (ТБ)
        FindBEKP = 5,                   // Поиск и обнаружение БЕК-П
        PreparingForTheLaunchUD = 6,    // Подготовка УД к старту
        UDLaunchAndFlight = 7,          // Старт и полет УД
        DestructionBEKP = 8,            // Уничтожение БЕК-П
        BoardingPD = 9                  // Возвращение и посадка РД
    };

    /**
     * Режим выполнения
     */
    enum class ExecutionMode : uint8_t {
        Continuous = 0,                 // Непрерывный
        StepByStep = 1,                 // Пошаговый
        Staged = 2                      // Поэтапный
    };

    /**
	 * Тип объекта
     */
    enum class EntityType : uint8_t {
        NK = 0,                         // Надводный корабль (Surface Ship)
        BEKP = 1,                       // Безэкипажный катер противника (Enemy Unmanned Boat)
        PD = 2,                         // Разведывательный дрон (Recon Drone)
        UD = 3                          // Ударный дрон (Strike Drone)
    };

}