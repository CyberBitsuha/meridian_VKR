#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H


#include "structures.h"
#include <cstdint>

class DataManager {
public:
    DataManager();

    //НК
    void UpdateNKPosition(float X, float Y);
    void SetNKCourse(float Course);
    void SetNKSpeed(float Speed);
    void UpdateNKState(int8_t state);

    //БЭК-П
    void UpdateBEKPPosition(float X, float Y);
    void UpdateBEKPState(int8_t state);
    void SetBEKPSpeed(float Speed);
    void SetBEKPCourse(float Course);
    void SetBEKPBearing(float bearing);
    void SetBEKPDistance(float distance);
    void UpdateBEKPSpeed(float speed);
    void UpdateBEKPCourse(float course);
    void UpdateBEKPDetected( bool detected);

    //РД
    void CreateRD(int8_t state, float X, float Y, float Height);
    void UpdateRDPosition(float X, float Y);
    void UpdateRDCourse(float Course);
    void UpdateRDSpeed(float Speed);
    void UpdateRDState(int8_t state);
    void UpdateRDVideoState(int8_t VideoState);
    void UpdateRDBearing(float course);

    //УД
    void CreateUD(int8_t state, float X, float Y, float Height);
    void SetRDCourse(float Course);
    void UpdateUDPosition(float X, float Y);
    void UpdateUDCourse(float Course);
    void UpdateUDDistance(float Distance);
    void UpdateUDSpeed(float Speed);
    void UpdateUDState(int8_t state);

    void HandleBEKPDetection(double bearingDeg);

    //ТПП
    void SetTPPDistance(float distance);
    void SetTPPTime(float time);
    void SetTPP(float x, float y);
    void UpdateTPPBearing(float bearing);

    //Tbarr
    void SetTbarrDistance(float distance);
    void SetTbarrTime(float time);
    void SetTbarr(float x, float y);

    //Геттеры
    const NK& GetNK() const { return m_nk; }
    const BEKP& GetBEKP() const { return m_bekp; }
    const RD& GetRD() const { return m_rd; }
    const UD& GetUD() const { return m_ud; }
    const TPP& GetTPP() const {return m_tpp; }
    const Tbarr& GetTbarr() const {return m_tb; }

private:
    NK m_nk;
    BEKP m_bekp;
    RD m_rd;
    UD m_ud;
    TPP m_tpp;
    Tbarr m_tb;


};

#endif // DATA_MANAGER_H

