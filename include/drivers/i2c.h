#pragma once
#include <Arduino.h>
#include <Wire.h>
#include "config/board.h"

inline bool startBus(int sda = board::sda, int scl = board::scl) {
    if (sda < 0 || scl < 0) {
        Serial.println("Select WAVESHARE_REVISION in config/board.local.h");
        return false;
    }
    if (!Wire.begin(sda, scl, 100000)) {
        Serial.println("I2C initialization failed");
        return false;
    }
    Wire.setTimeOut(50);
    Serial.printf("I2C SDA=%d SCL=%d at 100 kHz\n", sda, scl);
    return true;
}

inline bool readBytes(uint8_t address, uint8_t reg, uint8_t *data, size_t length) {
    Wire.beginTransmission(address);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0 || Wire.requestFrom(address, length, true) != length) {
        return false;
    }
    return Wire.readBytes(data, length) == length;
}

inline bool readWord(uint8_t address, uint8_t reg, uint16_t &word) {
    uint8_t bytes[2];
    if (!readBytes(address, reg, bytes, sizeof(bytes))) return false;
    word = (bytes[0] << 8) | bytes[1];
    return true;
}

inline bool writeRegister(uint8_t address, uint8_t reg, uint8_t value) {
    Wire.beginTransmission(address);
    Wire.write(reg);
    Wire.write(value);
    return Wire.endTransmission() == 0;
}
