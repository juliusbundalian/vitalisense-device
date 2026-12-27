#pragma once
#include "i2c.h"
#include "conversions.h"

namespace gauge {
constexpr uint8_t address = 0x36;

struct Reading {
    float volts;
    float percent;
    float rate;
    uint16_t status;
};

inline bool sample(Reading &out) {
    uint16_t voltage, soc, rate, status;
    if (!readWord(address, 0x02, voltage) || !readWord(address, 0x04, soc) ||
        !readWord(address, 0x16, rate) || !readWord(address, 0x1a, status)) {
        return false;
    }
    out = {cellVolts(voltage), chargePercent(soc), chargeRate(rate), status};
    return true;
}
}
