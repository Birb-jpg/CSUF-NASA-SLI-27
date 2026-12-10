#pragma once
#include <Arduino.h>
#include "core/IRadio.h"

class RYLR998 : public IRadio {
    public:
        explicit RYLR998(HardwareSerial& serial);
        bool init() override;
        bool send(const uint8_t* data, size_t len) override;
        size_t receive(uint8_t* buf, size_t maxLen) override;
    private:
        HardwareSerial& serial_;
};