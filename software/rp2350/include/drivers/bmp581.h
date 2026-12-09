#pragma once
#include "core/IBarometer.h"
#include <Adafruit_Sensor.h>
#include "Adafruit_BMP5xx.h"

struct BaroConfig {
    bmp5xx_oversampling_t tempOversampling;
    bmp5xx_oversampling_t pressureOversampling;
    bmp5xx_iir_filter_t iirFilterCoeff;
    bmp5xx_odr_t outputDataRate;
    bmp5xx_powermode_t powerMode;
};

class BMP581 : public IBarometer {
    public:
        explicit BMP581(TwoWire& wire);
        bool init() override;
        void config(BaroConfig config);
        bool calibrate(int numReadings = 30, int delay_ms = 10) override;
        bool update() override;
        bool isAvailable() override;

    private:
        Adafruit_BMP5xx bmp_;
        TwoWire& wire_;

};