#include "model_lib.h"

namespace MathUtils {

void LKStoMKS(float Xlocal, float Ylocal, float Xcenter,
              float Ycenter, float &Xglobal, float &Yglobal) {
    Xglobal = Xlocal + Xcenter;
    Yglobal = Ylocal + Ycenter;
}

void MKStoLKS(float Xglobal, float Yglobal, float Xcenter,
              float Ycenter, float &Xlocal, float &Ylocal) {
    Xlocal = Xglobal - Xcenter;
    Ylocal = Yglobal - Ycenter;
}

void POLtoCART(float P_deg, float D, float &X, float &Y) {
    float P_rad = P_deg * DEG_TO_RAD;
    X = D * std::sin(P_rad);
    Y = D * std::cos(P_rad);
}

void CARTtoPOL(float X, float Y, float &P_deg, float &D) {
    D = std::sqrt(X * X + Y * Y);
    float P_rad = std::atan2(X, Y);
    if (P_rad < 0) P_rad += 2 * PI;
    P_deg = P_rad * RAD_TO_DEG;
}

} // namespace MathUtils
