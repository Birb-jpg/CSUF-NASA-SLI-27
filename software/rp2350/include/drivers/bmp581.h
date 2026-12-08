#include "core/IBarometer.h"

class BMP581 : public IBarometer {
    public:
        BMP581();
        ~BMP581() override; 
}