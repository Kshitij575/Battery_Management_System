#include "wifi_api.h"   // included wifi_api which has different functions

const char *ssid = "Moto G60";    // user name of the WiFi network wanted to connect
const char *password = "password";   // password of the network wanted to connect

void setup(){
    Serial.begin(115200);   // set baud rate to 115200

    wifi_init();            // this sets Mode of the WiFi to STA(station mode)
    wifi_scan_networks();   // scans for available networks
    wifi_connect(ssid, password);   // try to connect esp32 with given network credentials
}

void loop() {
    // continuous code goes here, for this it is empty
}
