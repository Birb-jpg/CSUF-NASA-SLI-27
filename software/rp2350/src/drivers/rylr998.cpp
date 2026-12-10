#include "drivers/rylr998.h"

RYLR998::RYLR998(HardwareSerial& serial) : serial_(serial) {}

bool RYLR998::init() {
    serial_.write("AT+ADDRESS");
    serial_.write("AT+NETWORKID");
    serial_.write("AT+BAND");
    serial_.write("AT+PARAMETER");

    return true;
}

bool RYLR998::send(const uint8_t* data, size_t len) {
    serial_.write("AT+SEND=");
    return true;
}

size_t RYLR998::receive(uint8_t* buf, size_t maxLen) {
    return 0;
}