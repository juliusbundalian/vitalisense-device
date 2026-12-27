#include <WiFi.h>
#include <HTTPClient.h>
#include "services/connectivity.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    WiFi.persistent(false);
    if (!WiFi.mode(WIFI_STA)) {
        Serial.println("Station initialization failed");
        return;
    }
    Serial.println("Wi-Fi station initialized, scanning 2.4 GHz");
    const int count = WiFi.scanNetworks();
    if (count < 0) Serial.printf("Scan error %d\n", count);
    else Serial.printf("Networks found: %d\n", count);
    for (int i = 0; i < count; ++i) {
        Serial.printf("%s, channel %d, %d dBm\n", WiFi.SSID(i).c_str(),
                      WiFi.channel(i), WiFi.RSSI(i));
    }
    WiFi.scanDelete();
}

void loop() {
    if (!*TEST_WIFI_SSID) {
        Serial.println("Scan only. Set TEST_WIFI_SSID and TEST_WIFI_PASSWORD in config/network.local.h");
        delay(10000);
        return;
    }
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("Connecting to configured network");
        WiFi.begin(TEST_WIFI_SSID, TEST_WIFI_PASSWORD);
        const uint32_t start = millis();
        while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) delay(250);
        if (WiFi.status() != WL_CONNECTED) {
            Serial.printf("Connection failed, status %d. Check SSID, password and signal.\n", WiFi.status());
            WiFi.disconnect();
            delay(10000);
            return;
        }
    }
    Serial.printf("Connected, IP %s, %d dBm\n", WiFi.localIP().toString().c_str(), WiFi.RSSI());
    WiFiClient client;
    HTTPClient http;
    http.setConnectTimeout(5000);
    http.setTimeout(5000);
    if (http.begin(client, probeUrl)) {
        const int status = http.GET();
        Serial.printf("HTTP probe: %d, %s\n", status,
                      status == 204 ? "endpoint reachable" : "expected 204, check DNS or captive portal");
        http.end();
    } else {
        Serial.println("HTTP initialization failed");
    }
    delay(30000);
}
