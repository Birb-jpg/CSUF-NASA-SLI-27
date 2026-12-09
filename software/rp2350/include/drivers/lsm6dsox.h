#pragma once
#include "core/IIMU.h"
#include <Adafruit_Sensor.h>
#include <Adafruit_LSM6DSOX.h>

struct IMUConfig {
    lsm6ds_accel_range_t accelRange;
    lsm6ds_data_rate_t accelDataRate;

    lsm6ds_gyro_range_t gyroRange;
    lsm6ds_data_rate_t gyroDataRate;
};

class LSM6DSOX : public IIMU {
    public:
        explicit LSM6DSOX(TwoWire& wire);
        bool init() override;
        void config(IMUConfig config);
        bool calibrate(int numReadings = 100, int delay_ms = 100) override;
        bool update() override;
        bool isAvailable() override;
        

    private:
        Adafruit_LSM6DSOX lsm6dsox_;
        TwoWire& wire_;
};