#ifndef STRUCTURES_H
#define STRUCTURES_H

#include "state.h"

struct NK {
    LocalData::State state;           // Состояние
    float x;               // Координата X (метры)
    float y;               // Координата Y (метры)
    float course;          // Курс (градусы, 0-360)
    float speed;           // Скорость (м/с)
};

struct BEKP {
    LocalData::State state;           // Состояние
    float x;               // Координата X (метры)
    float y;               // Координата Y (метры)
    float course;          // Курс (градусы, 0-360)
    float bearing;         // Пеленг (градусы, 1-3600)
    float speed;           // Скорость (м/с)
    float distance;
    float trad;
    bool hasBeenDetected;  // Флаг: БЕК-П обнаружен
};

struct RD {
    LocalData::StateRD state;                  // Состояние РД
    float x;                        // Координата X (метры)
    float y;                        // Координата Y (метры)
    float course;                   // Курс (градусы, 0-360)
    float speed;                    // Скорость (м/с)
    float height;                   // Высота (метры)
    LocalData::VideoCameraRD vVideo;           // Состояние видеокамеры
    float bearingCamera;            // Пеленг камеры (градусы, 0-360)
    float pitchCamera;              // Тангаж камеры (градусы)
};

struct UD {
    LocalData::StateUD state;           // Состояние УД
    float x;                 // Координата X (метры)
    float y;                 // Координата Y (метры)
    float course;            // Курс (градусы, 0-360)
    float speed;             // Скорость (м/с)
    float height;            // Высота (метры)
    float distance;
};

struct TPP{
    float x;
    float y;
    float distance;
    float time;
    float bearing;
};

struct Tbarr{
    float x;
    float y;
    float distance;
    float time;
    float bearing;
};

struct MainResult {
    bool Fdesct; //?
    double Ddesct; //?
    double Tdesct; //?
};
#endif //STRUCTURES_H
