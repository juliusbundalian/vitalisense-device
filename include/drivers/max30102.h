#pragma once
#include "i2c.h"

namespace max30102 {
constexpr uint8_t address = 0x57;
constexpr uint32_t contactThreshold = 50000; // Tune against the actual breakout.
constexpr uint32_t fullScale = 0x3ffff;

struct Sample {
    uint32_t red;
    uint32_t ir;
};

inline bool begin() {
    uint8_t id;
    if (!readBytes(address, 0xff, &id, 1) || id != 0x15) return false;
    if (!writeRegister(address, 0x09, 0x40)) return false;
    const uint32_t start = millis();
    uint8_t mode;
    do {
        delay(2);
        if (!readBytes(address, 0x09, &mode, 1) || millis() - start > 100) return false;
    } while (mode & 0x40);

    // Four-sample averaging, 100 samples/s, 411 us, 4096 nA, red + IR.
    return writeRegister(address, 0x08, 0x40) &&
           writeRegister(address, 0x0a, 0x27) &&
           writeRegister(address, 0x0c, 0x3c) &&
           writeRegister(address, 0x0d, 0x3c) &&
           writeRegister(address, 0x09, 0x03);
}

enum class Result { empty, sample, error };

inline uint32_t unpack(const uint8_t *bytes) {
    return ((bytes[0] << 16) | (bytes[1] << 8) | bytes[2]) & fullScale;
}

inline Result read(Sample &out) {
    uint8_t pointers[3];
    if (!readBytes(address, 0x04, pointers, 3) || pointers[1] != 0) return Result::error;
    if (pointers[0] == pointers[2]) return Result::empty;
    uint8_t data[6];
    if (!readBytes(address, 0x07, data, 6)) return Result::error;
    out = {unpack(data), unpack(data + 3)};
    return Result::sample;
}
}
