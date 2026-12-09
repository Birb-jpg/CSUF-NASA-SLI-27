#pragma once
#include <cstdint>
#include "core/ISensor.h"

struct vector3f {
    float x;
    float y;
    float z;
};
// quaternion representation of orientation, w is the scalar part
struct vector4f {
    float x;
    float y;
    float z;
    float w;
};
class IIMU : public ISensor {
    public:
        virtual ~IIMU() = default;

        vector3f getAcceleration_ms2() {return acceleration_ms2_;};
        vector3f getGyroscope_rps() {return gyroscope_rps_;};
        vector4f getQuaternion() {return quaternion_;};
        float getTemperature_C() {return temperature_C_;};
    protected:
        vector3f acceleration_ms2_ = {0.0f, 0.0f, 0.0f};
        vector3f gyroscope_rps_ = {0.0f, 0.0f, 0.0f};
        float temperature_C_ = 0.0f;
        vector4f quaternion_ = {0.0f, 0.0f, 0.0f, 1.0f};
};