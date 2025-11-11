#include <SPI.h>
#include <LoRa.h>
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>

int counter = 0;
TinyGPSPlus gps;
HardwareSerial SerialGPS(1);

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Ustawienia pinów LoRa dla TTGO T-Beam
  LoRa.setPins(18, 23, 26);
  
  if (!LoRa.begin(868E6))
  {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
  Serial.println("LoRa initialized");

  delay(1000);

  Serial.println("Starting GPS...");

  SerialGPS.begin(9600, SERIAL_8N1, 34, 12);
  Serial.println("GPS started");
}

void loop()
{
  while (SerialGPS.available() > 0) {
    gps.encode(SerialGPS.read());

    if (gps.location.isUpdated()) 
    {
      LoRa.beginPacket();
      LoRa.print("Lat: ");
      LoRa.print(gps.location.lat(), 6);
      LoRa.print("  Lon: ");
      LoRa.print(gps.location.lng(), 6);
      LoRa.print("  Sat: ");
      LoRa.print(gps.satellites.value());
      LoRa.print("  Alt: ");
      LoRa.println(gps.altitude.meters());
      LoRa.endPacket();
    }
  }
  delay(1000);
}