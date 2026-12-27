#pragma once

#if __has_include("board.local.h")
#include "board.local.h"
#endif

namespace board {
// Proposed external header mapping. Leave the camera disconnected.
#ifndef ADS1115_ADDRESS
#define ADS1115_ADDRESS 0x48
#endif
static_assert(ADS1115_ADDRESS >= 0x48 && ADS1115_ADDRESS <= 0x4b, "Check ADS1115 ADDR");
constexpr int sda = 1;
constexpr int scl = 8;
constexpr int spiClock = 12;
constexpr int spiMosi = 11;
constexpr int spiMiso = 13;
constexpr int displayCs = 10;
constexpr int displayDc = 9;
constexpr int displayReset = 14;
constexpr int touchCs = 7;
constexpr int modemRx = 17;
constexpr int modemTx = 18;
constexpr int statusLed = 38;

#if !defined(WAVESHARE_REVISION)
constexpr int gaugeSda = -1;
constexpr int gaugeScl = -1;
#elif WAVESHARE_REVISION == 1
constexpr int gaugeSda = 3;
constexpr int gaugeScl = 2;
#elif WAVESHARE_REVISION == 2
constexpr int gaugeSda = 15;
constexpr int gaugeScl = 16;
#else
#error "WAVESHARE_REVISION must be 1 or 2"
#endif
}
