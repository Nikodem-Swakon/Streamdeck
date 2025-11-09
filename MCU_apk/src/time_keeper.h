#pragma once

#include <Arduino.h>

namespace TimeKeeper {

void begin();
void tick();

void setSecondsSinceMidnight(uint32_t seconds);
uint32_t getSecondsSinceMidnight();

void getHourMinute(uint8_t &hour, uint8_t &minute);

}


