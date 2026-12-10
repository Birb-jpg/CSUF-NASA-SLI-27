#pragma once
#include <Arduino.h>
#include <TinyGPS++.h>
#include <cstdint>
#include "core/ISensor.h"

class IGPS : public ISensor {
    public:
        virtual ~IGPS() = default;
        double getLatitude() const { return latitude_; }
        double getLongitude() const { return longitude_; }
        double getAltitude_m() const { return altitude_m_; }
        uint8_t getSatellites() const { return satellites_; }

        void setLatitude(double latitude) { latitude_ = latitude; }
        void setLongitude(double longitude) { longitude_ = longitude; }
        void setAltitude_m(double altitude) { altitude_m_ = altitude; }
        void setSatellites(uint8_t satellites) { satellites_ = satellites; }

    protected:
        bool hasFix_ = false;
        double latitude_ = 0.0;
        double longitude_ = 0.0;
        double altitude_m_ = 0.0;
        uint32_t satellites_ = 0;
};