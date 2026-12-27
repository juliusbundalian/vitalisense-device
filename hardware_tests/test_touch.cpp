#include "drivers/touch.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    touch::begin();
    Serial.println("XPT2046 SPI configured. Tap the corners and center to verify raw coordinates.");
}

void loop() {
    static bool pressed = false;
    static uint32_t lastMessage = 0;
    touch::Point point;
    const auto result = touch::read(point);
    if (result == touch::Result::pressed) {
        Serial.printf("Touch x=%d y=%d pressure=%d\n", point.x, point.y, point.pressure);
        pressed = true;
    } else if (pressed || millis() - lastMessage >= 3000) {
        if (result == touch::Result::unresponsive) {
            Serial.println("SPI stuck high/low, check T_DO, T_CS and controller");
        } else {
            Serial.println(pressed ? "Released" : "Waiting for touch");
        }
        pressed = false;
        lastMessage = millis();
    }
    delay(100);
}
