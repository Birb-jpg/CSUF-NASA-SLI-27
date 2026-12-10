#include "drivers/atgm336h.h"

ATGM336H::ATGM336H(HardwareSerial& serial) : serial_(serial) {};

bool ATGM336H::init() {
    const unsigned long lastInit = millis();
    while (!serial_) {
        delay(10);
        if (millis() - lastInit > 5000) {
            return false; // Timeout after 5 seconds
        }
    }
    return true;
}

bool ATGM336H::update() {
    const unsigned long lastUpdate = millis();
    while (serial_.available() > 0) {
        if (millis() - lastUpdate > 2000) {
            return false; // Timeout after 2 seconds
        }
        gps_.encode(serial_.read());
    }
    if (gps_.location.isUpdated()) {
        setLatitude(gps_.location.lat());
        setLongitude(gps_.location.lng());
        setAltitude_m(gps_.altitude.meters());
        setSatellites((uint8_t)gps_.satellites.value());
        hasFix_ = gps_.location.isValid();
        return true;
    }
    return false;
}

bool ATGM336H::isAvailable() {
    return hasFix_;
}