#pragma once

#include <Arduino.h>
#include <Adafruit_ST7789.h>

namespace DisplayCore {

void begin();
Adafruit_ST7789 &getTFT();

}


