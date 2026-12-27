#include "drivers/gauge.h"
#include <esp_system.h>

void setup() {
    Serial.begin(115200);
    delay(500);
    const auto reason = esp_reset_reason();
    Serial.printf("Power diagnostic started, reset reason %d%s\n", reason,
                  reason == ESP_RST_BROWNOUT ? " (brownout)" : "");
    neopixelWrite(board::statusLed, 0, 0, 16);
    delay(500);
}

void loop() {
    static bool ready = false;
    static float minimum = 0;
    static float maximum = 0;
    if (!ready) ready = startBus(board::gaugeSda, board::gaugeScl);
    gauge::Reading battery;
    Serial.printf("Uptime %lu ms, free heap %u bytes", millis(), ESP.getFreeHeap());
    if (ready && gauge::sample(battery)) {
        if (!minimum || battery.volts < minimum) minimum = battery.volts;
        if (battery.volts > maximum) maximum = battery.volts;
        Serial.printf(", cell %.3f V, observed range %.3f-%.3f V\n",
                      battery.volts, minimum, maximum);
        neopixelWrite(board::statusLed, 0, 12, 0);
    } else {
        Serial.println(", gauge unavailable");
        ready = false;
        neopixelWrite(board::statusLed, 12, 0, 0);
    }
    delay(150);
    neopixelWrite(board::statusLed, 0, 0, 0);
    delay(850);
}
