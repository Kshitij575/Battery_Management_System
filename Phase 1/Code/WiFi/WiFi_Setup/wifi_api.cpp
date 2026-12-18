#include"wifi_api.h"
#include<WiFi.h>    // header file include all WiFi functions

void wifi_init(void){
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);
}

int wifi_scan_networks(void){
    Serial.println("\nScanning for WiFi Networks...");
    int n = WiFi.scanNetworks();      // scan available networks and stores number in n

    if(n < 0){
        Serial.println("Error scanning Networks!");
        return n;
    }

    if(n == 0){
        Serial.println("No networks Found!");
        WiFi.scanDelete();
        return 0;
    }

    for(int i = 0;i < n;i++){         // prints available networks with strength
        Serial.print("\nNetwork : ");
        Serial.println(WiFi.SSID(i));
        Serial.print("Strength : ");
        Serial.print(WiFi.RSSI(i));
        Serial.println(" dBm");
    }

    WiFi.scanDelete(); // frees memory used by scan results
    return n;
}

bool wifi_connect(const char* ssid,const char* password,uint32_t timeout_ms){
    WiFi.begin(ssid, password);
    Serial.println("\nConnecting to Wifi...");

    unsigned long start_time = millis();            // returns the number of milliseconds passed since the esp32 started running the current program
                                                    // it doesn't freezes the system, system runs smoothly      
    while(WiFi.status() != WL_CONNECTED && (millis() - start_time < timeout_ms)){     // runs till esp32 connects to the network or if there is some connection error which cause timeout
        delay(500);
        Serial.print(".");
    }

    if(WiFi.status() == WL_CONNECTED){              // if successful connection then prints IP Address of esp32 with Network name
        Serial.println("\nConnected!");
        Serial.print("IP Address : ");
        Serial.println(WiFi.localIP());
        Serial.print("Connected to : ");
        Serial.println(ssid);
        return true;
    }

    Serial.println("\nConnection Failed");          // if not connected prints this line
    return false;
}
