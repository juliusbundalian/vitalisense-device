#pragma once
#include <stdint.h>

inline float temperatureC(uint16_t word) {
    return static_cast<int16_t>(word) / 256.0f;
}

inline float adcVolts(uint16_t word) {
    return static_cast<int16_t>(word) * 0.000125f;
}

inline float cellVolts(uint16_t word) {
    return word * 0.000078125f;
}

inline float chargePercent(uint16_t word) {
    return word / 256.0f;
}

inline float chargeRate(uint16_t word) {
    return static_cast<int16_t>(word) * 0.208f;
}
