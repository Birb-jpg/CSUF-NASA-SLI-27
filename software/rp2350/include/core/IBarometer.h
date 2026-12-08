#pragma once
#include <cstdint>

struct BarometerData {
    float pressure_hPa;
    float altitude_ft;
};

class IBarometer {
    virtual ~IBarometer() = default;
    virtual bool isAvailable() = 0;
    virtual bool calibrate(float seaLevelPressure) = 0;
    

    virtual float getPressure_hPa() = 0;
    virtual float getAltitude_ft() = 0;
}