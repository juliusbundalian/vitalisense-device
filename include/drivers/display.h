#pragma once
#include <Arduino_GFX_Library.h>
#include <SPI.h>
#include "config/board.h"

namespace display {
inline bool readId() {
    // Optional TFT SDO connection. Probe with touch deselected.
    pinMode(board::touchCs, OUTPUT);
    digitalWrite(board::touchCs, HIGH);
    pinMode(board::displayCs, OUTPUT);
    digitalWrite(board::displayCs, HIGH);
    pinMode(board::displayDc, OUTPUT);
    SPI.begin(board::spiClock, board::spiMiso, board::spiMosi);
    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    digitalWrite(board::displayCs, LOW);
    digitalWrite(board::displayDc, LOW);
    SPI.transfer(0xd3);
    digitalWrite(board::displayDc, HIGH);
    SPI.transfer(0); // Dummy byte
    uint32_t id = 0;
    for (int i = 0; i < 3; ++i) id = (id << 8) | SPI.transfer(0);
    digitalWrite(board::displayCs, HIGH);
    SPI.endTransaction();
    SPI.end();
    Serial.printf("D3 ID: 0x%06lX\n", (unsigned long)id);
    return (id & 0xffff) == 0x9488;
}

inline Arduino_ILI9488_18bit &panel() {
    static Arduino_ESP32SPI bus(board::displayDc, board::displayCs, board::spiClock,
                                board::spiMosi, GFX_NOT_DEFINED);
    static Arduino_ILI9488_18bit screen(&bus, board::displayReset, 1);
    return screen;
}
}
