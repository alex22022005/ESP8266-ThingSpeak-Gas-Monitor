#include "ThingSpeak.h"
#include <ESP8266WiFi.h>

#define Gas A0
#define Temperature D1


 
char ssid[] = "IOTPROJECT";   // your network SSID (name)
char pass[] = "12345678";   // your network password
int keyIndex = 0;            // your network key Index number (needed only for WEP)
WiFiClient  client;
 
unsigned long myChannelNumber = 2580148;
const char * myWriteAPIKey = "0N3MG5K1YMMFNXKB";

 
void setup()
{
  Serial.begin(9600);  // Initialize serial
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);  // Initialize ThingSpeak
  // Connect or reconnect to WiFi
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(ssid);
    while (WiFi.status() != WL_CONNECTED)
    {
      WiFi.begin(ssid, pass);  
      Serial.print(".");
      delay(5000);
    }
    Serial.println("\nConnected.");
  }
}
 
void loop()
{

  int Gas_value = analogRead(A0);
  int Temp_value = analogRead(D1);
  
  
 Serial.print("Gas level :");
 Serial.println(Gas_value);
     
 Serial.print("Temperature:");
 Serial.print(Temp_value);
 Serial.println("");
 delay(2000); 
 

 ThingSpeak.setField(1, Gas_value);
 ThingSpeak.setField(2, Temp_value);
 
 
 
 
    
 
    // write to the ThingSpeak channel
    int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey );
    if (x == 200)
    {
      Serial.println("Channel update successful.");
    }
    else
    {
      Serial.println("Problem updating channel. HTTP error code " + String(x));
    }
 
    delay(1000); // Wait 20 seconds to update the channel again 
    }