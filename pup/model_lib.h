#ifndef MODEL_LIB
#define MODEL_LIB


#include <cmath>

namespace MathUtils {

//Р - пеленг, радианы
//D - дистанция, метры
//Все координаты относительно центра (400;300)
//Скорость измеряется в м/с
const double PI = 3.4159265358979323846;
const double DEG_TO_RAD = PI/180.0;
const double RAD_TO_DEG = 180.0/PI;
const double KNOTS = 0.514444;
const double MS_TO_KNOTS = 1/KNOTS;


inline double DegToRad(float deg) { return deg*DEG_TO_RAD; }
inline double RadToDeg(float rad) { return rad*RAD_TO_DEG; }
inline double KnotsToMps(float knots) { return knots*KNOTS; }
inline double MpsToKnots(float ms) { return ms*MS_TO_KNOTS; }

void LKStoMKS(float Xlocal, float Ylocal, float Xcenter,
              float Ycenter, float &Xglobal, float &Yglobal);

void MKStoLKS(float Xglobal, float Yglobal, float Xcenter,
              float Ycenter, float &Xlocal, float &Ylocal);

void POLtoCART(float P, float D, float &X, float &Y);

void CARTtoPOL(float X, float Y, float &P, float &D);

}

#endif // MODEL_LIB

