#include <Arduino.h>
#include <Wire.h>

#include "config.h"
#include "drivers/bmp581.h"
#include "drivers/lsm6dsox.h"
#include "drivers/atgm336h.h"


BMP581 barometer{Wire};
LSM6DSOX imu{Wire};
ATGM336H gps{GPS_SERIAL};


void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 2000) {}
    Serial.println("Starting up...");
    Wire.setSCL(BARO_SCL_PIN);
    Wire.setSDA(BARO_SDA_PIN);
    Wire.begin();

    // Serial1 defaults to GP0/GP1 = the I2C pins; begin() would remux them to UART and kill I2C
    GPS_SERIAL.setTX(GPS_RX_PIN);
    GPS_SERIAL.setRX(GPS_TX_PIN);
    GPS_SERIAL.setFIFOSize(256);  // default 32 B overflows at 9600 baud during the 100 ms loop delay
    GPS_SERIAL.begin(GPS_BAUD);

    delay(1000);
    Serial.println("Initializing barometer...");
    if (!barometer.init()) {
        Serial.println("Failed to initialize barometer!");
        while (1) {
            delay(1000);
        }
    }
    Serial.println("Barometer initialized.");
    Serial.println("Initializing IMU...");
    if (!imu.init()) {
        Serial.println("Failed to initialize IMU!");
        while (1) {
            delay(1000);
        }
    }
    Serial.println("IMU initialized.");
}

void loop() {
    // drivers keep their last reading, so a not-ready sensor just prints its previous values
    barometer.update();
    imu.update();
    gps.update();

    const vector3f a = imu.getAcceleration_ms2();
    const vector3f g = imu.getGyroscope_rps();
    Serial.printf("Pressure: %.2f hPa, Alt: %.2f m, Temp: %.2f C, Accel: (%.2f, %.2f, %.2f) m/s^2, Gyro: (%.2f, %.2f, %.2f) rad/s, Temp: %.2f C, GPS: Lat: %.6f, Lon: %.6f, Alt: %.2f m, Sats: %u\n",
                  barometer.getPressure_hPa(), barometer.getAltitude_m(), barometer.getTemperature_C(),
                  a.x, a.y, a.z, g.x, g.y, g.z, imu.getTemperature_C(),
                  gps.getLatitude(), gps.getLongitude(), gps.getAltitude_m(), gps.getSatellites());
    delay(100);
}
