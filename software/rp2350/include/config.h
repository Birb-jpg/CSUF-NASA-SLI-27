#pragma once
#include <Arduino.h>
// Global config defines

#define BUZZER_PIN 15

// Flags
#define ANNOY_CYAN 1

// Sensor pin definitions
#define BARO_SDA_PIN 0
#define BARO_SCL_PIN 1

#define IMU_SDA_PIN 0
#define IMU_SCL_PIN 1

#define GPS_RX_PIN 16 // RX from GPS to TX on master
#define GPS_TX_PIN 17 // TX from GPS to RX on master
#define GPS_BAUD 9600
#define GPS_SERIAL Serial1

// SD card pin definitions

#define SD_SCK_PIN 10
#define SD_MOSI_PIN 11
#define SD_MISO_PIN 12
#define SD_CS_PIN 13
// Radio pin definitions

