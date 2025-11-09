#include "display_core.h"
#include <SPI.h>
#include <Adafruit_GFX.h>

// ==== KONFIGURACJA PINÓW TFT ====
#define TFT_CS   10
#define TFT_DC   8
#define TFT_RST  9

namespace {
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
}

namespace DisplayCore {

void begin() {
  tft.init(240, 280);
  tft.setRotation(2);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
}

Adafruit_ST7789 &getTFT() {
  return tft;
}

}


