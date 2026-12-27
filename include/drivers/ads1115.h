#pragma once
#include "i2c.h"
#include "conversions.h"

namespace ads1115 {
constexpr uint8_t address = ADS1115_ADDRESS;

// Single-shot A0 to GND, +/-4.096 V, 128 SPS, comparator disabled.
inline bool sample(int16_t &counts, float &volts) {
    constexpr uint16_t config = 0xc383;
    Wire.beginTransmission(address);
    Wire.write(0x01);
    Wire.write(config >> 8);
    Wire.write(config & 0xff);
    if (Wire.endTransmission() != 0) return false;

    const uint32_t start = millis();
    while (millis() - start < 40) {
        delay(2);
        uint16_t status;
        if (!readWord(address, 0x01, status) || (status & 0x7fff) != (config & 0x7fff)) {
            return false;
        }
        if (status & 0x8000) {
            uint16_t raw;
            if (!readWord(address, 0x00, raw)) return false;
            counts = static_cast<int16_t>(raw);
            volts = adcVolts(raw);
            return true;
        }
    }
    return false;
}
}
