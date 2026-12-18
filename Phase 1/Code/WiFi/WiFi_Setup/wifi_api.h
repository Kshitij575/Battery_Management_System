#ifndef WIFI_API_H          // header guard
#define WIFI_API_H

#include <Arduino.h>

void wifi_init(void);       // initializes esp32 WiFi in Station mode

int wifi_scan_networks(void);   // scans nearby available networks and prints them

bool wifi_connect(const char* ssid, const char* password, uint32_t timeout_ms = 10000);   // connects to given network(SSID & password) with a timeout (default 10s)

#endif
