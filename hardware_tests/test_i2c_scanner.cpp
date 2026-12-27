#include "drivers/i2c.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("I2C scanner");
}

void loop() {
    if (!startBus()) {
        delay(2000);
        return;
    }
    unsigned found = 0;
    for (uint8_t address = 0x08; address <= 0x77; ++address) {
        Wire.beginTransmission(address);
        const uint8_t status = Wire.endTransmission();
        if (status == 0) {
            Serial.printf("ACK 0x%02X\n", address);
            ++found;
        } else if (status != 2) {
            Serial.printf("Bus error %u at 0x%02X, scan stopped\n", status, address);
            break;
        }
    }
    Serial.printf("Devices found: %u\n", found);
    if (!found) Serial.println("Check power, bus pins and pull-ups");
    delay(4000);
}
