#include "time_keeper.h"

namespace {
volatile uint32_t secondsSinceMidnight = 0; // 0..86399
uint32_t lastMillis = 0;
}

namespace TimeKeeper {

void begin() {
  secondsSinceMidnight = 0;
  lastMillis = millis();
}

void tick() {
  uint32_t now = millis();
  uint32_t delta = now - lastMillis;
  if (delta >= 1000) {
    uint32_t add = delta / 1000;
    lastMillis += add * 1000;
    secondsSinceMidnight = (secondsSinceMidnight + add) % 86400UL;
  }
}

void setSecondsSinceMidnight(uint32_t seconds) {
  secondsSinceMidnight = seconds % 86400UL;
  lastMillis = millis();
}

uint32_t getSecondsSinceMidnight() {
  return secondsSinceMidnight;
}

void getHourMinute(uint8_t &hour, uint8_t &minute) {
  uint32_t s = secondsSinceMidnight;
  hour = (uint8_t)((s / 3600U) % 24U);
  minute = (uint8_t)((s / 60U) % 60U);
}

}


