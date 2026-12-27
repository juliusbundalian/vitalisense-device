#include "drivers/ads1115.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("ADS1115 at 0x48, A0 single-ended");
}

void loop() {
    static bool ready = false;
    if (!ready) ready = startBus();
    int16_t counts;
    float volts;
    if (ready && ads1115::sample(counts, volts)) {
        Serial.printf("A0: %d counts, %.5f V\n", counts, volts);
    } else {
        Serial.println("ADC read failed, check ADDR, power and bus");
        ready = false;
    }
    delay(500);
}
