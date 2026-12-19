#include "wled.h"
#include <DHT.h>

#define DHTPIN 26
#define DHTTYPE DHT22

DHT dhtSensor(DHTPIN, DHTTYPE);
unsigned long lastDhtReadTime = 0;
unsigned long lastSegCheckTime = 0;
float cachedTemp = NAN;
float cachedHum  = NAN;

void userSetup()
{
  dhtSensor.begin();
}

void userConnected()
{
}

void userLoop()
{
  // 1. Sensörü arka planda her 15 saniyede bir okur ve hafızada hazır tutar
  if (lastDhtReadTime == 0 || millis() - lastDhtReadTime >= 15000) {
    if (millis() >= 3000) {
      lastDhtReadTime = millis();
      float h = dhtSensor.readHumidity();
      float t = dhtSensor.readTemperature();
      if (!isnan(t) && !isnan(h)) {
        cachedTemp = t;
        cachedHum  = h;
      }
    }
  }

  // 2. Preset değiştiğinde beklemeden ANINDA (200 ms içinde) ekrana basar
  if (millis() - lastSegCheckTime < 200) return;
  lastSegCheckTime = millis();

  if (!isnan(cachedTemp) && !isnan(cachedHum)) {
    for (uint8_t i = 0; i < strip.getSegmentsNum(); i++) {
      Segment& seg = strip.getSegment(i);
      if (seg.name == nullptr) continue;

      if (strcmp(seg.name, "T") == 0 || strchr(seg.name, 'C') != nullptr) {
        char tempBuf[16];
        snprintf(tempBuf, sizeof(tempBuf), "%.0fC", cachedTemp);
        if (strcmp(seg.name, tempBuf) != 0) {
          delete[] seg.name;
          seg.name = new char[strlen(tempBuf) + 1];
          strcpy(seg.name, tempBuf);
        }
      }
      else if (strcmp(seg.name, "H") == 0 || strchr(seg.name, '%') != nullptr) {
        char humBuf[16];
        snprintf(humBuf, sizeof(humBuf), "%%%d", (int)round(cachedHum));
        if (strcmp(seg.name, humBuf) != 0) {
          delete[] seg.name;
          seg.name = new char[strlen(humBuf) + 1];
          strcpy(seg.name, humBuf);
        }
      }
    }
  }
}
