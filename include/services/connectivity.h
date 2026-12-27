#pragma once

#if __has_include("config/network.local.h")
#include "config/network.local.h"
#endif

#ifndef TEST_WIFI_SSID
#define TEST_WIFI_SSID ""
#endif
#ifndef TEST_WIFI_PASSWORD
#define TEST_WIFI_PASSWORD ""
#endif
#ifndef TEST_LTE_APN
#define TEST_LTE_APN ""
#endif

// Public reachability probe only. Never send credentials or measurements here.
constexpr char probeUrl[] = "http://connectivitycheck.gstatic.com/generate_204";
