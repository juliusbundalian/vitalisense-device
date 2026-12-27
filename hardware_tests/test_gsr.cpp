#include "drivers/ads1115.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.printf("Grove GSR via ADS1115 A0, 0x%02X\n", ads1115::address);
    Serial.println("Use battery-only power for electrodes. Check signal with a resistor first.");
}

void loop() {
    static bool ready = false;
    static float previous;
    int16_t counts;
    float volts;
    if (!ready && !startBus()) {
        delay(1000);
        return;
    }
    if (!ads1115::sample(counts, volts)) {
        Serial.println("GSR acquisition failed, check ADC and wiring");
        ready = false;
        delay(1000);
        return;
    }
    Serial.printf("GSR: %d counts, %.5f V", counts, volts);
    if (ready) Serial.printf(", change %+.5f V", volts - previous);
    if (volts < 0.01f || volts > 3.29f) Serial.print(" near rail, check contact and input");
    Serial.println();
    previous = volts;
    ready = true;
    delay(100);
}
