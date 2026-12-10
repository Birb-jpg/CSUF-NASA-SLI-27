#pragma once
#include <Arduino.h>
#include <cstdint>

class IRadio {
    public:
        virtual ~IRadio() = default;

        // RYLR998 caps a payload at 240 B, SX1262 at 255; size buffers to the smaller
        static constexpr size_t MAX_PAYLOAD = 240;

        virtual bool init() = 0;
        // Returns false if len > MAX_PAYLOAD or the radio rejects the packet
        virtual bool send(const uint8_t* data, size_t len) = 0;
        // Non-blocking poll: copies up to maxLen bytes, returns bytes received (0 = no packet)
        virtual size_t receive(uint8_t* buf, size_t maxLen) = 0;

        // Link quality of the last received packet
        int16_t getRssi_dBm() const {return rssi_dBm_;};
        float getSnr_dB() const {return snr_dB_;};
    protected:
        int16_t rssi_dBm_ = 0;
        float snr_dB_ = 0.0f;
};
