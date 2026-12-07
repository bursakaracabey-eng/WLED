#include "wled.h"
#include <DHT.h>

#define DHTPIN 26
#define DHTTYPE DHT22

DHT dhtSensor(DHTPIN, DHTTYPE);
unsigned long lastDhtReadTime = 0;

void userSetup()
{
  dhtSensor.begin();
}

void userConnected()
{
}

void userLoop()
{
  if (lastDhtReadTime != 0 && millis() - lastDhtReadTime < 15000) return;
  if (lastDhtReadTime == 0 && millis() < 5000) return;
  lastDhtReadTime = millis();

  float hum  = dhtSensor.readHumidity();
  float temp = dhtSensor.readTemperature();

  if (!isnan(temp) && !isnan(hum)) {
    // Tüm açık segmentleri tek tek kontrol eder
    for (uint8_t i = 0; i < strip.getSegmentsNum(); i++) {
      Segment& seg = strip.getSegment(i);
      if (seg.name == nullptr) continue;

      // Eğer segment adı "T" ise veya sonunda "C" varsa (eski saat "#HHMM" ise DOKUNMAZ!)
      if (strcmp(seg.name, "T") == 0 || strchr(seg.name, 'C') != nullptr) {
        char tempBuf[16];
        snprintf(tempBuf, sizeof(tempBuf), "%.0fC", temp);
        delete[] seg.name;
        seg.name = new char[strlen(tempBuf) + 1];
        strcpy(seg.name, tempBuf);
      }
      // Eğer segment adı "H" ise veya içinde "%" varsa nem yazar
      else if (strcmp(seg.name, "H") == 0 || strchr(seg.name, '%') != nullptr) {
        char humBuf[16];
        snprintf(humBuf, sizeof(humBuf), "%%%d", (int)round(hum));
        delete[] seg.name;
        seg.name = new char[strlen(humBuf) + 1];
        strcpy(seg.name, humBuf);
      }
    }
  }
}
