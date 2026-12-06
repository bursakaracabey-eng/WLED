#pragma once
#include "wled.h"

class DHTMatrixUsermod : public Usermod {
  private:
    unsigned long lastTime = 0;

  public:
    void loop() {
      if (millis() - lastTime < 30000) return; // Her 30 saniyede bir günceller
      lastTime = millis();

      Usermod* dht = usermods.lookup(USERMOD_ID_DHT);
      if (dht != nullptr) {
        DynamicJsonDocument doc(256);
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
};
