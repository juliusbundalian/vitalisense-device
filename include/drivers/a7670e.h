#pragma once
#include <Arduino.h>
#include "config/board.h"

namespace modem {
inline void begin() {
    Serial1.begin(115200, SERIAL_8N1, board::modemRx, board::modemTx);
}

inline bool readLine(String &line, uint32_t start, uint32_t timeout) {
    line = "";
    while (millis() - start < timeout) {
        if (!Serial1.available()) {
            delay(5);
            continue;
        }
        const char byte = Serial1.read();
        if (byte == '\r') continue;
        if (byte == '\n') {
            line.trim();
            if (line.length()) return true;
        } else if (line.length() < 256) {
            line += byte;
        } else {
            return false;
        }
    }
    return false;
}

// A query needs both its response line and the final OK.
inline bool command(const String &request, const char *prefix = nullptr,
                    String *response = nullptr, uint32_t timeout = 5000) {
    while (Serial1.available()) Serial1.read();
    Serial1.println(request);
    const uint32_t start = millis();
    bool matched = !prefix;
    String line;
    while (readLine(line, start, timeout)) {
        if (line == "OK") return matched;
        if (line == "ERROR" || line.startsWith("+CME ERROR:")) {
            Serial.printf("Modem error: %s\n", line.c_str());
            return false;
        }
        if (prefix && line.startsWith(prefix)) {
            matched = true;
            if (response) *response = line;
        }
    }
    Serial.println("Modem response timed out or exceeded line limit");
    return false;
}
}
