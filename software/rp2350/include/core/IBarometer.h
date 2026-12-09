#pragma once
#include <cstdint>
#include "core/ISensor.h"

class IBarometer : public ISensor {
    public:
        virtual ~IBarometer() = default;

        float getPressure_hPa() {return pressure_hPa_;};
        float getAltitude_m() {return altitude_m_;};
        float getTemperature_C() {return temperature_C_;};
        float getSeaLevelPressure_hPa() {return seaLevelPressure_hPa_;};


        void setPressure_hPa(float pressure) {pressure_hPa_ = pressure;};
        void setAltitude_m(float altitude) {altitude_m_ = altitude;};
        void setTemperature_C(float temperature) {temperature_C_ = temperature;};
        void setSeaLevelPressure_hPa(float seaLevelPressure) {seaLevelPressure_hPa_ = seaLevelPressure;};
    protected:
        float pressure_hPa_ = 0.0f;
        float altitude_m_ = 0.0f;
        float temperature_C_ = 0.0f;
        float seaLevelPressure_hPa_ = 1013.25f; // Default sea level pressure in hPa, use calibration to set this value based on local conditions
};