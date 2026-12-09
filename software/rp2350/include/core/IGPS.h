#pragma once
#include <cstdint>
#include "core/ISensor.h"

struct vector2f {
    float x;
    float y;
};
class IGPS : public ISensor {
    public:
        virtual ~IGPS() = default;

    protected:
        vector2f position_ = {0.0f, 0.0f};
        float speed_ = 0.0f;
};