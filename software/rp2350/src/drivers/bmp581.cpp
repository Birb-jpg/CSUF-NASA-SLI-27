#include <Arduino.h>
#include "drivers/bmp581.h"
#include <Adafruit_Sensor.h>
#include <Wire.h>

BMP581::BMP581(TwoWire& wire) : wire_(wire) {};

bool BMP581::init() {
    // 0x47: breakout pulls SDO high (0x46 is the library default, SDO low)
    if (!bmp_.begin(BMP5XX_ALTERNATIVE_ADDRESS, &wire_)) return false;
    // Adafruit BMP5xx 1.0.3 bug: begin() enables the DRDY source, then calls
    // bmp5_configure_interrupt(), which zeroes INT_SOURCE. dataReady() would never
    // be true. configureInterrupt() sets pin config first, then sources.
    return bmp_.configureInterrupt(BMP5XX_INTERRUPT_LATCHED, BMP5XX_INTERRUPT_ACTIVE_HIGH,
                                   BMP5XX_INTERRUPT_PUSH_PULL, BMP5XX_INTERRUPT_DATA_READY, true);
}

void BMP581::config(BaroConfig config) {
    bmp_.setTemperatureOversampling(config.tempOversampling);
    bmp_.setPressureOversampling(config.pressureOversampling);
    bmp_.setIIRFilterCoeff(config.iirFilterCoeff);
    bmp_.setOutputDataRate(config.outputDataRate);
    bmp_.setPowerMode(config.powerMode);
}

bool BMP581::calibrate(int numReadings, int delay_ms) {
    // Perform a reading to get the current pressure and temperature
    int i = 0;
    float sum = 0;
    while (i < numReadings) {
        if (!update()) {
            delay(10);
            continue;
        }
        sum += getPressure_hPa();
        i++;
        delay(delay_ms);
    }
    float average = sum / (float)numReadings;
    setSeaLevelPressure_hPa(average);

    return true;
}

bool BMP581::update() {
    if (!bmp_.dataReady()) {
        return false;
    }

    // Data is ready, perform reading
    if (!bmp_.performReading()) {
        return false;
    }
    setPressure_hPa(bmp_.pressure);
    setTemperature_C(bmp_.temperature);

    const float pressure_hPa = bmp_.pressure;
    const float seaLevel_hPa = getSeaLevelPressure_hPa();
    const float altitude_m = 44330.0f * (1.0f - powf(pressure_hPa / seaLevel_hPa, 0.1903f));

    setAltitude_m(altitude_m);
    return true;
}

bool BMP581::isAvailable() {
    return bmp_.dataReady();
}



