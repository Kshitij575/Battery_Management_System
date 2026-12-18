# ESP32 Wi-Fi Setup (Scanning & Connection)

This folder contains code for **ESP32 Wi-Fi Setup**, showing how to scan for available Wi-Fi networks nearby and how to connect to the desired network using **SSID** and **Password**.

Instead of writing all Wi-Fi code inside the main file, I have separated it into a custom API (`wifi_api.h` and `wifi_api.cpp`) so it can be easily reused in our BMS project.

The code is tested and written using **ArduinoIDE** software.

## Files

- **`wifi_api.h`** – Contains the declarations of all Wi-Fi API functions.
- **`wifi_api.cpp`** – Contains the actual implementation for initializing, scanning, and connecting to Wi-Fi.
- **`WiFi_Setup.ino`** – Main file that includes `wifi_api.h` and calls these functions.

## Functions

- **`void wifi_init(void)`**  
  Sets the ESP32 to Station Mode (`WIFI_STA`) and disconnects any previous connection so scanning and connecting start cleanly.

- **`int wifi_scan_networks(void)`**  
  Scans for nearby 2.4 GHz Wi-Fi networks, prints each network's name (`SSID`) and signal strength (`RSSI` in dBm) on the Serial Monitor and frees the scan memory using `WiFi.scanDelete()`. Returns the number of networks found.

- **`bool wifi_connect(const char* ssid,const char* password,uint32_t timeout_ms = 10000)`**  
  Connects the ESP32 to the given Wi-Fi network using `SSID` and `Password`. Uses a non-blocking `millis()` timeout (default 10 seconds) so the code does not get stuck if the hotspot/router is off. Prints the assigned IP address on success.

## How to Test

1. Open `WiFi_Setup.ino` in **ArduinoIDE** (make sure `wifi_api.h` and `wifi_api.cpp` are in the same folder).
2. Enter your 2.4 GHz Wi-Fi **SSID** and **Password** in `WiFi_Setup.ino`.
3. Select your ESP32 board and COM port under **Tools**, then click **Upload**.
4. Open the **Serial Monitor** at **115200** baud rate and press the **RST** button on the ESP32 to see the scanned networks and connection status.
