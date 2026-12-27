#include "drivers/max30102.h"
#include <spo2_algorithm.h>

static_assert(FreqS == 25 && BUFFER_SIZE == 100, "Check optical sample rate");
static uint32_t red[BUFFER_SIZE], ir[BUFFER_SIZE];
static unsigned used;

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("MAX30102 at 0x57, red and IR at 25 Hz, preliminary estimates only");
}

static void estimate() {
    int32_t bpm, oxygen;
    int8_t validBpm, validOxygen;
    maxim_heart_rate_and_oxygen_saturation(ir, BUFFER_SIZE, red, &oxygen, &validOxygen,
                                            &bpm, &validBpm);
    if (validBpm && bpm > 0) Serial.printf("Estimated HR: %ld bpm\n", (long)bpm);
    else Serial.println("HR unavailable");
    if (validBpm && validOxygen && oxygen > 0 && oxygen <= 100) {
        Serial.printf("Estimated SpO2: %ld %%\n", (long)oxygen);
    } else {
        Serial.println("SpO2 unavailable");
    }
}

void loop() {
    static bool ready = false;
    static uint32_t lastSample;
    if (!ready) {
        used = 0;
        ready = startBus() && max30102::begin();
        Serial.println(ready ? "Optical acquisition configured" : "Check MAX30102 ID, power and bus");
        lastSample = millis();
        if (!ready) delay(1000);
        return;
    }

    max30102::Sample ppg;
    const auto result = max30102::read(ppg);
    if (result == max30102::Result::error || millis() - lastSample > 500) {
        Serial.println("FIFO read, overflow or timeout, restarting acquisition");
        ready = false;
        return;
    }
    if (result == max30102::Result::empty) {
        delay(5);
        return;
    }

    lastSample = millis();
    const bool contact = ppg.ir >= max30102::contactThreshold;
    const bool clipped = ppg.red >= max30102::fullScale || ppg.ir >= max30102::fullScale;
    Serial.printf("red=%lu ir=%lu %s\n", (unsigned long)ppg.red, (unsigned long)ppg.ir,
                  clipped ? "clipped" : contact ? "finger likely" : "no finger");
    if (!contact || clipped || !ppg.red) {
        used = 0;
        return;
    }
    red[used] = ppg.red;
    ir[used++] = ppg.ir;
    if (used == BUFFER_SIZE) {
        estimate();
        used = 0;
    }
}
