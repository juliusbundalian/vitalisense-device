#include "drivers/max30205.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("MAX30205 temperature at 0x48");
}

void loop() {
    static bool ready = false;
    if (!ready) {
        ready = startBus() && max30205::begin();
        Serial.println(ready ? "Continuous conversion configured" : "Check MAX30205 wiring and address");
        delay(1000);
        return;
    }
    float celsius;
    if (max30205::sample(celsius)) {
        Serial.printf("Contact sensor: %.3f C\n", celsius);
    } else {
        Serial.println("Temperature read failed, retrying");
        ready = false;
    }
    delay(1000);
}
