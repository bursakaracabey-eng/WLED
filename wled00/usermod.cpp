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
    // 1. Sıcaklık değerini Segment 0'a gönderir (Örn: 24C)
    char tempBuf[16];
    snprintf(tempBuf, sizeof(tempBuf), "%.0fC", temp); // Küsuratlı isterseniz "%.1fC" yapabilirsiniz
    Segment& seg0 = strip.getSegment(0);
    if (seg0.name != nullptr) delete[] seg0.name;
    seg0.name = new char[strlen(tempBuf) + 1];
    strcpy(seg0.name, tempBuf);

    // 2. Nem değerini Segment 1'e gönderir (Örn: %35)
    if (strip.getSegmentsNum() > 1) {
      char humBuf[16];
      snprintf(humBuf, sizeof(humBuf), "%%%d", (int)round(hum));
      Segment& seg1 = strip.getSegment(1);
      if (seg1.name != nullptr) delete[] seg1.name;
      seg1.name = new char[strlen(humBuf) + 1];
      strcpy(seg1.name, humBuf);
    }
  }
}
