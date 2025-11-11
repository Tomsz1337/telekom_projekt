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

  pinMode(12, OUTPUT);      // pin EN GPS
  digitalWrite(12, HIGH);   // włącz zasilanie GPS
  SerialGPS.begin(9600, SERIAL_8N1, 34, 12);
  Serial.println("GPS started");
}

void loop()
{
  // Serial.print("Sending Packet: ");
  // Serial.println(counter);
  
  // LoRa.beginPacket();
  // LoRa.print("hello");
  // LoRa.print(counter);
  // LoRa.endPacket();

  // counter++;

  // delay(5000);
  while (SerialGPS.available() > 0) {
    gps.encode(SerialGPS.read());

    if (gps.location.isUpdated()) {
      Serial.print("Lat: ");
      Serial.print(gps.location.lat(), 6);
      Serial.print("  Lon: ");
      Serial.print(gps.location.lng(), 6);
      Serial.print("  Sat: ");
      Serial.print(gps.satellites.value());
      Serial.print("  Alt: ");
      Serial.println(gps.altitude.meters());
    }
  }
}