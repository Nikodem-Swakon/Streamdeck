#pragma once

#include <Arduino.h>

namespace TimerUI {

void begin();
void update();

void handleEncoderDelta(uint8_t encoderIndex, long delta);
void handleEncoderPress(uint8_t encoderIndex);
void handleSW1Press();

// If true, timer UI owns the screen and clock should not draw
bool overrideDisplay();

}


