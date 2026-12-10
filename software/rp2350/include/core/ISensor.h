#pragma once
#include <Arduino.h>

class ISensor {
    public:
        virtual ~ISensor() = default;
        virtual bool init() = 0;
        virtual bool calibrate(int numReadings, int delay_ms) = 0;
        virtual bool update() = 0;
        virtual bool isAvailable() = 0;

};