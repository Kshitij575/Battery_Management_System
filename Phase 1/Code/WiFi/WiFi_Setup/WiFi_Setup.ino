#include<WiFi.h>

const char *ssid = "Moto G60";
const char *password = "kshitij06";

void setup(){
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);

  // scanning for wifi networks
  
  Serial.println("\nScanning for WiFi Networks...");
  int n = WiFi.scanNetworks();

  if(n<0){
      Serial.println("Error scanning Networks!");
    }

   if(n==0){
      Serial.println("No networks Found!");
    }

   else{
      for(int i=0;i<n;i++){
          Serial.print("\nNetwork : ");
          Serial.println(WiFi.SSID(i));
          Serial.print("Strength : ");
          Serial.println(WiFi.RSSI(i));
        }
    }

  // connecting to a particular wifi network

    WiFi.begin(ssid,password);
    Serial.println("\nConnecting to Wifi...");

    int cnt=0;

    while(WiFi.status()!=WL_CONNECTED && cnt<20){
        delay(500);
        Serial.print(".");
        cnt++;
      }

     if(WiFi.status()==WL_CONNECTED){
        Serial.println("\nConnected!");
        Serial.print("IP Address : ");
        Serial.println(WiFi.localIP());
        Serial.print("Connected to : ");
        Serial.println(ssid);
      }
      else{
          Serial.println("\nConnection Failed");
        }
}

void loop(){
  // put your main code here, to run repeatedly:

}
