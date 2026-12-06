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
  // İlk açılıştan 5 saniye sonra ve sonrasında her 15 saniyede bir okur
  if (lastDhtReadTime != 0 && millis() - lastDhtReadTime < 15000) return;
  if (lastDhtReadTime == 0 && millis() < 5000) return;
  lastDhtReadTime = millis();

  float hum  = dhtSensor.readHumidity();
  float temp = dhtSensor.readTemperature();

  if (!isnan(temp) && !isnan(hum)) {
    char textBuf[32];
    snprintf(textBuf, sizeof(textBuf), "%.1fC  %%%d", temp, (int)round(hum));
    
    Segment& seg = strip.getSegment(0);
    if (seg.name != nullptr) delete[] seg.name;
    seg.name = new char[strlen(textBuf) + 1];
    strcpy(seg.name, textBuf);
  }
}
