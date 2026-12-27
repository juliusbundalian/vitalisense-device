#include "drivers/a7670e.h"
#include "services/connectivity.h"
#include "services/lte_response.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    modem::begin();
    Serial.println("A7670E UART started. Enable 4G power and use the onboard power key.");
}

static bool connectLte() {
    if (!modem::command("AT", nullptr, nullptr, 2000) || !modem::command("ATE0")) {
        Serial.println("Check modem power, UART and baud rate");
        return false;
    }
    Serial.println("Modem responding");
    String line;
    if (!modem::command("AT+CPIN?", "+CPIN:", &line) || line != "+CPIN: READY") {
        Serial.println("SIM unavailable or locked. Check card and PIN state.");
        return false;
    }
    Serial.println("SIM ready");
    if (!modem::command("AT+CEREG?", "+CEREG:", &line, 9000) || !registered(line.c_str())) {
        Serial.println("Awaiting LTE registration. Check antenna, plan and coverage.");
        return false;
    }
    if (!modem::command("AT+CPSI?", "+CPSI:", &line) || !line.startsWith("+CPSI: LTE,Online")) {
        Serial.println("LTE online mode unconfirmed");
        return false;
    }
    Serial.println("LTE registered and online");
    if (!*TEST_LTE_APN) {
        Serial.println("Set TEST_LTE_APN in config/network.local.h for data probe");
        return false;
    }
    const String apn = TEST_LTE_APN;
    if (apn.length() > 100 || apn.indexOf('"') >= 0 || apn.indexOf('\r') >= 0 || apn.indexOf('\n') >= 0) {
        Serial.println("Invalid APN");
        return false;
    }
    const String context = "AT+CGDCONT=1,\"IP\",\"" + apn + "\"";
    if (!modem::command(context) || !modem::command("AT+CGATT?", "+CGATT:", &line) ||
        line != "+CGATT: 1") {
        Serial.println("Packet data unavailable. Check APN and SIM data service.");
        return false;
    }
    return true;
}

static bool probe() {
    const String url = String("AT+HTTPPARA=\"URL\",\"") + probeUrl + "\"";
    if (!modem::command(url) || !modem::command("AT+HTTPACTION=0")) return false;
    const uint32_t start = millis();
    String line;
    while (modem::readLine(line, start, 60000)) {
        if (line.startsWith("+HTTPACTION:")) {
            Serial.println(line);
            return reachable(line.c_str());
        }
    }
    return false;
}

void loop() {
    if (connectLte()) {
        if (modem::command("AT+HTTPINIT", nullptr, nullptr, 120000)) {
            Serial.println(probe() ? "HTTP 204, endpoint reachable" : "HTTP probe failed, expected 204");
        } else {
            Serial.println("HTTP initialization failed. Check data context.");
        }
        if (!modem::command("AT+HTTPTERM", nullptr, nullptr, 120000)) {
            Serial.println("HTTP cleanup unconfirmed");
        }
    }
    delay(30000);
}
