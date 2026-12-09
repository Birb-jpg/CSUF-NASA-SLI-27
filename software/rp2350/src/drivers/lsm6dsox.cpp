#include <Arduino.h>
#include "drivers/lsm6dsox.h"
#include <Adafruit_Sensor.h>
#include <Wire.h>

LSM6DSOX::LSM6DSOX(TwoWire& wire) : wire_(wire) {};

bool LSM6DSOX::init() {
    return lsm6dsox_.begin_I2C(0x6A, &wire_);
}

void LSM6DSOX::config(IMUConfig config) {
    lsm6dsox_.setAccelRange(config.accelRange);
    lsm6dsox_.setGyroRange(config.gyroRange);
    lsm6dsox_.setAccelDataRate(config.accelDataRate);
    lsm6dsox_.setGyroDataRate(config.gyroDataRate);
}

bool LSM6DSOX::calibrate(int numReadings, int delay_ms) {
    return false;  // not implemented yet
}

bool LSM6DSOX::update() {
    sensors_event_t accel, gyro, temp;

    if (!lsm6dsox_.accelerationAvailable() || !lsm6dsox_.gyroscopeAvailable()) return false;
    lsm6dsox_.getEvent(&accel, &gyro, &temp);
    acceleration_ms2_ = {accel.acceleration.x, accel.acceleration.y, accel.acceleration.z};
    gyroscope_rps_ = {gyro.gyro.x, gyro.gyro.y, gyro.gyro.z};
    temperature_C_ = temp.temperature;
    return true;
}

bool LSM6DSOX::isAvailable() {
    return lsm6dsox_.accelerationAvailable() && lsm6dsox_.gyroscopeAvailable();
}

