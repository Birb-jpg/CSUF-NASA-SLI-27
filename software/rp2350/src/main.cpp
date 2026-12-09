#include <Arduino.h>
#include <Wire.h>

#include "config.h"
#include "drivers/bmp581.h"
#include "drivers/lsm6dsox.h"

BMP581 barometer{Wire};
LSM6DSOX imu{Wire};

void setup() {
    Serial.begin(115200);
    Serial.println("Starting up...");
    while (!Serial && millis() < 3000) {}
    Wire.setSCL(BARO_SCL_PIN);
    Wire.setSDA(BARO_SDA_PIN);
    Wire.begin();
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
    float data[10] = {};
    if (barometer.update()) {
        data[0] = barometer.getPressure_hPa();
        data[1] = barometer.getAltitude_m();
        data[2] = barometer.getTemperature_C();
    } else {
        Serial.println("Barometer data not ready.");
    }
    if (imu.update()) {
        data[3] = imu.getAcceleration_ms2().x;
        data[4] = imu.getAcceleration_ms2().y;
        data[5] = imu.getAcceleration_ms2().z;
        data[6] = imu.getGyroscope_rps().x;
        data[7] = imu.getGyroscope_rps().y;
        data[8] = imu.getGyroscope_rps().z;
        data[9] = imu.getTemperature_C();
    } else {
        Serial.println("IMU data not ready.");
    }
    Serial.printf("Pressure: %.2f hPa, Altitude: %.2f m, Temperature: %.2f C, Acceleration: (%.2f, %.2f, %.2f) m/s^2, Gyroscope: (%.2f, %.2f, %.2f) rad/s, Temperature: %.2f C\n", data[0], data[1], data[2], data[3], data[4], data[5], data[6], data[7], data[8], data[9]);
    delay(100);
}
