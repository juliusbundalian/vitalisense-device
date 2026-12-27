#pragma once
#include "i2c.h"
#include "conversions.h"

namespace max30205 {
constexpr uint8_t address = 0x48;

inline bool begin() {
    // Continuous conversion, normal signed format.
    uint8_t config;
    return writeRegister(address, 0x01, 0) &&
           readBytes(address, 0x01, &config, 1) && config == 0;
}

inline bool sample(float &celsius) {
    uint16_t raw;
    if (!readWord(address, 0x00, raw)) return false;
    celsius = temperatureC(raw);
    return true;
}
}
