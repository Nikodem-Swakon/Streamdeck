#include "clock_display.h"
#include <Adafruit_GFX.h>
#include "display_core.h"

namespace { String lastShown; }

namespace ClockDisplay {

void begin() {
  auto &tft = DisplayCore::getTFT();
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
}

void showTime(uint8_t hour, uint8_t minute) {
  char buf[6];
  snprintf(buf, sizeof(buf), "%02u:%02u", hour, minute);
  String text(buf);
  if (text == lastShown) return;
  lastShown = text;

  auto &tft = DisplayCore::getTFT();
  tft.fillScreen(ST77XX_BLACK);

  // Używamy podstawowej czcionki powiększonej do rozmiaru 8 (~64 px wysokości)
  // aby napis mieścił się w szerokości 240 px (5 znaków * 6 * 8 = 240)
  tft.setTextSize(8);

  int16_t x1, y1;
  uint16_t w, h;
  tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

  int16_t cx = (int16_t)((tft.width() - w) / 2);
  int16_t cy = (int16_t)((tft.height() - h) / 2);

  tft.setCursor(cx, cy);
  tft.print(text);
}

}


