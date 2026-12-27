#include "drivers/gauge.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("MAX17048 fuel gauge at 0x36");
}

void loop() {
    static bool ready = false;
    if (!ready) ready = startBus(board::gaugeSda, board::gaugeScl);
    gauge::Reading battery;
    if (ready && gauge::sample(battery)) {
        Serial.printf("Cell %.3f V, SOC %.2f %%, rate %+.2f %%/h, status 0x%04X\n",
                      battery.volts, battery.percent, battery.rate, battery.status);
        if (battery.volts < 2.5f || battery.volts > 4.3f || battery.percent > 100) {
            Serial.println("Check cell presence, voltage and gauge configuration");
        }
    } else {
        Serial.println("Gauge unavailable, check revision and cell");
        ready = false;
    }
    delay(2000);
}
