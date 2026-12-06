#include "wled.h"

unsigned long lastDhtMatrixTime = 0;

void userSetup()
{
}

void userConnected()
{
}

void userLoop()
{
  if (millis() - lastDhtMatrixTime < 30000) return; // 30 saniyede bir günceller
  lastDhtMatrixTime = millis();

  Usermod* dht = UsermodManager::lookup(USERMOD_ID_DHT);
  if (dht != nullptr) {
    StaticJsonDocument<256> doc;
    JsonObject root = doc.to<JsonObject>();
    dht->addToJsonInfo(root);

    JsonArray tArr = root["u"]["Temperature"];
    JsonArray hArr = root["u"]["Humidity"];

    if (!tArr.isNull() && !hArr.isNull()) {
      float temp = tArr[0];
      float hum  = hArr[0];

      if (!isnan(temp) && !isnan(hum)) {
        char textBuf[32];
        snprintf(textBuf, sizeof(textBuf), "%.1fC  %%%d", temp, (int)round(hum));
        
        Segment& seg = strip.getSegment(0);
        if (seg.name != nullptr) delete[] seg.name;
        seg.name = new char[strlen(textBuf) + 1];
        strcpy(seg.name, textBuf);
      }
    }
  }
}
