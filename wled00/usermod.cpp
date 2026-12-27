#include "wled.h"
#include <DHT.h>

#define DHTPIN 26
#define DHTTYPE DHT22

DHT dhtSensor(DHTPIN, DHTTYPE);
unsigned long lastDhtReadTime = 0;
unsigned long lastSegCheckTime = 0;
unsigned long lastClockDrawTime = 0;
float cachedTemp = NAN;
float cachedHum  = NAN;

const uint8_t digitSegs[10] = {
  0b0111111, // 0
  0b0000110, // 1
  0b1011011, // 2
  0b1001111, // 3
  0b1100110, // 4
  0b1101101, // 5
  0b1111101, // 6
  0b0000111, // 7
  0b1111111, // 8
  0b1101111  // 9
};

void drawBigDigit(int x0, int y0, int num, uint32_t color) {
  if (num < 0 || num > 9) return;
  uint8_t mask = digitSegs[num];
  int w = 15, h = 17, t = 3;

  auto fillRect = [&](int rx, int ry, int rw, int rh) {
    for (int y = ry; y < ry + rh; y++) {
      for (int x = rx; x < rx + rw; x++) {
        if (x >= 0 && x < 42 && y >= 0 && y < 42) {
          strip.setPixelColorXY(x, y, color);
        }
      }
    }
  };

  if (mask & 0b0000001) fillRect(x0 + 1, y0, w - 2, t);
  if (mask & 0b0000010) fillRect(x0 + w - t, y0 + 1, t, h / 2 - 1);
  if (mask & 0b0000100) fillRect(x0 + w - t, y0 + h / 2 + 1, t, h / 2 - 1);
  if (mask & 0b0001000) fillRect(x0 + 1, y0 + h - t, w - 2, t);
  if (mask & 0b0010000) fillRect(x0, y0 + h / 2 + 1, t, h / 2 - 1);
  if (mask & 0b0100000) fillRect(x0, y0 + 1, t, h / 2 - 1);
  if (mask & 0b1000000) fillRect(x0 + 1, y0 + h / 2 - 1, w - 2, t);
}

void userSetup()
{
  dhtSensor.begin();
}

void userConnected()
{
}

void userLoop()
{
  // 1. DHT22 sensörünü her 15 saniyede bir okur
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

  // 2. T ve H segmentlerini anında günceller
  if (millis() - lastSegCheckTime >= 200) {
    lastSegCheckTime = millis();
    if (!isnan(cachedTemp) && !isnan(cachedHum)) {
      for (uint8_t i = 0; i < strip.getSegmentsNum(); i++) {
        Segment& seg = strip.getSegment(i);
        if (seg.name == nullptr) continue;

        if (strcmp(seg.name, "DEVSAAT") == 0) continue;

        if (strcmp(seg.name, "T") == 0 || (strlen(seg.name) <= 4 && strchr(seg.name, 'C') != nullptr)) {
          char tempBuf[16];
          snprintf(tempBuf, sizeof(tempBuf), "%.0fC", cachedTemp);
          if (strcmp(seg.name, tempBuf) != 0) {
            delete[] seg.name;
            seg.name = new char[strlen(tempBuf) + 1];
            strcpy(seg.name, tempBuf);
          }
        }
        else if (strcmp(seg.name, "H") == 0 || (strlen(seg.name) <= 4 && strchr(seg.name, '%') != nullptr)) {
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

  // 3. DEVSAAT aktifse segmenti WLED efekt motorundan tamamen kilitler ve dev saati çizer
  for (uint8_t i = 0; i < strip.getSegmentsNum(); i++) {
    Segment& seg = strip.getSegment(i);
    if (!seg.isActive() || seg.name == nullptr) continue;

    if (strcmp(seg.name, "DEVSAAT") == 0) {
      seg.setOption(SEG_OPTION_FREEZE, true); // Yeni WLED sürümünde efekti kesin donduran komut

      if (millis() - lastClockDrawTime >= 250) {
        lastClockDrawTime = millis();

        // Sol taraftaki Fx (1. Renk) yuvarlağından seçtiğiniz rengi alır, arka planı daima SİYAH yapar
        uint32_t fgColor = seg.colors[0];
        if ((fgColor & 0x00FFFFFF) == 0) fgColor = 0xFF4500; // Siyah seçiliyse otomatik parlak turuncu yapar

        for (int y = 0; y < 42; y++) {
          for (int x = 0; x < 42; x++) {
            strip.setPixelColorXY(x, y, 0x000000); // Arka planı kesin siyah yapar
          }
        }

        int hr = hour(localTime);
        int mn = minute(localTime);

        drawBigDigit(4,  2, hr / 10, fgColor);
        drawBigDigit(23, 2, hr % 10, fgColor);

        drawBigDigit(4,  23, mn / 10, fgColor);
        drawBigDigit(23, 23, mn % 10, fgColor);

        if ((millis() / 500) % 2 == 0) {
          strip.setPixelColorXY(18, 20, fgColor);
          strip.setPixelColorXY(19, 20, fgColor);
          strip.setPixelColorXY(22, 20, fgColor);
          strip.setPixelColorXY(23, 20, fgColor);
        }

        strip.show();
      }
      break;
    }
  }
}
