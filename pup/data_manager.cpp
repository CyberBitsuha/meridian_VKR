#include "data_manager.h"
#include <cmath>

DataManager::DataManager() {
    m_nk.x = 0.0;
    m_nk.y = 0.0;
    m_nk.course = 90.0; //по умолчанию
    m_nk.speed = 5.0;
    m_nk.state = LocalData::State::NotEntered;

    m_bekp.state = LocalData::State::NotEntered;
    m_bekp.bearing = 45.0; //по умолчанию
    m_bekp.x = 20000.0;
    m_bekp.y = 20000.0;
    m_bekp.course = 275.0; //по умолчанию
    m_bekp.speed = 5.0; //по умолчанию
    m_bekp.hasBeenDetected = false;

    m_rd.state = LocalData::StateRD::NotEntered;
    m_rd.x = 0.0;
    m_rd.y = 0.0;
    m_rd.course = 0.0;
    m_rd.speed = 20.0; //по умолчанию
    m_rd.height = 0.0;
    m_rd.vVideo = LocalData::VideoCameraRD::Disable;

    m_ud.state = LocalData::StateUD::NotEntered;
    m_ud.x = 0.0;
    m_ud.y = 0.0;
    m_ud.course = 0.0;
    m_ud.speed = 20.0; //по умолчанию
    m_ud.height = 0.0;

    m_tpp.distance = 1000.0;
    m_tpp.x = 0.0;
    m_tpp.y = 0.0;

    m_tb.distance = 0.0;
    m_tb.x = 0.0;
    m_tb.y = 0.0;

}
// ------- NK
void DataManager::UpdateNKPosition(float X, float Y) {
    m_nk.x = X;
    m_nk.y = Y;
}

void DataManager::UpdateNKState(int8_t state) {
        m_nk.state = static_cast<LocalData::State>(state);
}

void DataManager::SetNKCourse(float Course) {
    m_nk.course = Course;
}

void DataManager::SetNKSpeed(float Speed) {
    m_nk.speed = Speed;
}



void DataManager::UpdateBEKPPosition(float X, float Y) {
    m_bekp.x = X;
    m_bekp.y = Y;
}
// ------- BEKP
void DataManager::UpdateBEKPState(int8_t state) {
    m_bekp.state = static_cast<LocalData::State>(state);
}

void DataManager::SetBEKPSpeed(float Speed) {
    m_bekp.speed = Speed;
}

void DataManager::SetBEKPCourse(float Course) {
    m_bekp.course = Course;
}

void DataManager::SetBEKPBearing(float bearing) { //меняем пеленг на БЭКП.
    m_bekp.bearing = bearing;
}

void DataManager::SetBEKPDistance(float distance){
    m_bekp.distance = distance;
}

void DataManager::UpdateBEKPSpeed(float speed)
{
    m_bekp.speed = speed;
}

void DataManager::UpdateBEKPCourse(float course)
{
    m_bekp.course = course;
}

void DataManager::UpdateBEKPDetected( bool detected){
    m_bekp.hasBeenDetected = detected;
}

// ------- RD
void DataManager::CreateRD(int8_t state, float X, float Y, float Height) {
    m_rd.state = static_cast<LocalData::StateRD>(state);
    m_rd.x = X;
    m_rd.y = Y;
    m_rd.height = Height;
}

void DataManager::UpdateRDPosition(float X, float Y) {
    m_rd.x = X;
    m_rd.y = Y;
}

void DataManager::UpdateRDCourse(float Course) {
    m_rd.course = Course;
}


void DataManager::UpdateRDSpeed(float Speed) {
    m_rd.speed = Speed;
}

void DataManager::UpdateRDState(int8_t state) {
    m_rd.state = static_cast<LocalData::StateRD>(state);
}

void DataManager::UpdateRDVideoState(int8_t VideoState) {
    m_rd.vVideo = static_cast<LocalData::VideoCameraRD>(VideoState);
}

void DataManager::UpdateRDBearing(float course){
    m_rd.course = course;
}
// ------ UD
void DataManager::UpdateUDDistance(float distance){
    m_ud.distance = distance;
}

void DataManager::CreateUD(int8_t state, float X, float Y, float Height) {
    m_ud.state = static_cast<LocalData::StateUD>(state);
    m_ud.x = X;
    m_ud.y = Y;
    m_ud.height = Height;
}

void DataManager::UpdateUDPosition(float X, float Y) {
    m_ud.x = X;
    m_ud.y = Y;
}

void DataManager::UpdateUDCourse(float Course) {
    m_ud.course = Course;
}

void DataManager::UpdateUDSpeed(float Speed) {
    m_ud.speed = Speed;
}

void DataManager::UpdateUDState(int8_t state) {
    m_ud.state = static_cast<LocalData::StateUD>(state);
}

// ТПП доп. функции

void DataManager::SetTPPDistance(float distance) {
    m_tpp.distance = distance;
}

void DataManager::SetTPPTime(float time) {
    m_tpp.time = time;
}

void DataManager::SetTPP(float x, float y){
    m_tpp.x = x;
    m_tpp.y = y;
}

void DataManager::UpdateTPPBearing(float bearing)
{
    m_tpp.bearing = bearing;
}

// ТБ доп. функции

void DataManager::SetTbarrDistance(float distance) {
    m_tb.distance = distance;
}

void DataManager::SetTbarrTime(float time) {
    m_tb.time = time;
}

void DataManager::SetTbarr(float x, float y){
    m_tb.x = x;
    m_tb.y = y;
}
