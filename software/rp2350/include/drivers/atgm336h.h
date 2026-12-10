#pragma once
#include "core/IGPS.h"

class ATGM336H : public IGPS {
    public:
        explicit ATGM336H(HardwareSerial& serial);
        bool init() override;
        bool update() override;
        bool isAvailable() override;
        bool calibrate(int numReadings, int delay_ms) override { return true; } // No calibration needed for GPS
    private:
        HardwareSerial& serial_;
        TinyGPSPlus gps_;
};