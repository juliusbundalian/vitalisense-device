#include "drivers/display.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("ILI9488 SPI, 480x320 landscape");
    if (!display::readId()) {
        Serial.println("ID unconfirmed. Check SDO or use visual check on write-only panels.");
    }
}

void loop() {
    auto &screen = display::panel();
    static bool initialized = false;
    if (!initialized) {
        initialized = screen.begin(10000000);
        if (!initialized) {
            Serial.println("SPI initialization failed, retrying");
            delay(2000);
            return;
        }
        Serial.println("Display commands initialized. Verify pattern visually.");
    }

    const uint16_t colors[] = {RED, GREEN, BLUE, WHITE, BLACK};
    for (auto color : colors) {
        screen.fillScreen(color);
        delay(600);
    }
    screen.drawRect(0, 0, screen.width(), screen.height(), WHITE);
    screen.setCursor(25, 25);
    screen.setTextColor(WHITE);
    screen.setTextSize(3);
    screen.print("Vitali-Sense ILI9488");
    screen.fillCircle(120, 170, 55, RED);
    screen.fillRect(220, 115, 110, 110, GREEN);
    screen.drawLine(350, 115, 450, 225, BLUE);
    Serial.println("Pattern sent. Check frame, text, circle, square and line.");
    delay(5000);
}
