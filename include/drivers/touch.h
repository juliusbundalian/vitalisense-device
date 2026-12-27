#pragma once
#include <Arduino.h>
#include <SPI.h>
#include "config/board.h"

namespace touch {
struct Point {
    int x;
    int y;
    int pressure;
};

inline void begin() {
    pinMode(board::displayCs, OUTPUT);
    digitalWrite(board::displayCs, HIGH);
    pinMode(board::touchCs, OUTPUT);
    digitalWrite(board::touchCs, HIGH);
    SPI.begin(board::spiClock, board::spiMiso, board::spiMosi);
    pinMode(board::spiMiso, INPUT_PULLUP);
}

inline int convert(uint8_t command) {
    SPI.transfer(command);
    return (SPI.transfer16(0) >> 3) & 0xfff;
}

enum class Result { idle, pressed, unresponsive };

inline Result read(Point &point) {
    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    digitalWrite(board::touchCs, LOW);
    const int z1 = convert(0xb0);
    const int z2 = convert(0xc0);
    const int x = convert(0xd0);
    const int y = convert(0x90);
    digitalWrite(board::touchCs, HIGH);
    SPI.endTransaction();

    if ((z1 == 4095 && z2 == 4095 && x == 4095 && y == 4095) ||
        (z1 == 0 && z2 == 0 && x == 0 && y == 0)) {
        return Result::unresponsive;
    }
    const int pressure = z1 + 4095 - z2;
    if (pressure < 400 || z1 == 0) return Result::idle;
    point = {x, y, pressure};
    return Result::pressed;
}
}
