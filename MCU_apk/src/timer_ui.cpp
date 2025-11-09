#include "timer_ui.h"
#include "display_core.h"
#include <Adafruit_GFX.h>

namespace {
enum class Mode { Clock, Setting, Countdown, Alarm };

Mode mode = Mode::Clock;

int minutesSet = 0;
int secondsSet = 0;
bool minutesConfirmed = false;
bool secondsConfirmed = false;

uint32_t countdownRemaining = 0; // seconds
uint32_t lastUpdateMs = 0;
bool flashOn = false;
uint32_t lastFlashMs = 0;

// Layout constants for quicker partial redraws
const int16_t kTitleX = 10;
const int16_t kTitleY = 10;
const int16_t kMinLabelX = 10;
const int16_t kMinLabelY = 50;
const int16_t kMinValX   = 110;
const int16_t kMinValY   = 50;
const int16_t kSecLabelX = 10;
const int16_t kSecLabelY = 90;
const int16_t kSecValX   = 110;
const int16_t kSecValY   = 90;
const int16_t kHelpX     = 10;
const int16_t kHelpY1    = 140;
const int16_t kHelpY2    = 154;
const int16_t kValBoxW   = 120; // width of value area to clear
const int16_t kValBoxH   = 24;  // height for textSize=3

static void drawSettingStatic() {
  auto &tft = DisplayCore::getTFT();
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);

  tft.setCursor(kTitleX, kTitleY);
  tft.setTextSize(2);
  tft.println("Set Timer");

  tft.setTextSize(3);
  tft.setCursor(kMinLabelX, kMinLabelY);
  tft.print("Min: ");
  tft.setCursor(kSecLabelX, kSecLabelY);
  tft.print("Sec: ");

  tft.setTextSize(1);
  tft.setCursor(kHelpX, kHelpY1);
  tft.println("Enc1=Minutes (press to confirm)");
  tft.setCursor(kHelpX, kHelpY2);
  tft.println("Enc2=Seconds (press to confirm)");
}

static void updateSettingValues() {
  auto &tft = DisplayCore::getTFT();
  tft.setTextSize(3);

  // Minutes value area
  tft.fillRect(kMinValX, kMinValY, kValBoxW, kValBoxH, ST77XX_BLACK);
  if (!minutesConfirmed) tft.setTextColor(ST77XX_YELLOW, ST77XX_BLACK); else tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  tft.setCursor(kMinValX, kMinValY);
  tft.print(minutesSet);

  // Seconds value area
  tft.fillRect(kSecValX, kSecValY, kValBoxW, kValBoxH, ST77XX_BLACK);
  if (!secondsConfirmed) tft.setTextColor(ST77XX_YELLOW, ST77XX_BLACK); else tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  tft.setCursor(kSecValX, kSecValY);
  tft.print(secondsSet);
}

void drawCountdown() {
  auto &tft = DisplayCore::getTFT();
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);

  uint32_t s = countdownRemaining;
  uint8_t mm = (uint8_t)(s / 60U);
  uint8_t ss = (uint8_t)(s % 60U);

  char buf[6];
  snprintf(buf, sizeof(buf), "%02u:%02u", mm, ss);

  tft.setTextSize(8);
  int16_t x1, y1; uint16_t w, h;
  tft.getTextBounds(buf, 0, 0, &x1, &y1, &w, &h);
  int16_t cx = (int16_t)((tft.width() - w) / 2);
  int16_t cy = (int16_t)((tft.height() - h) / 2);
  tft.setCursor(cx, cy);
  tft.print(buf);
}

void drawAlarm() {
  auto &tft = DisplayCore::getTFT();
  // Use hardware invert for smooth flashing without line sweeps
  tft.invertDisplay(flashOn);
}
}

namespace TimerUI {

void begin() {
  mode = Mode::Clock;
  minutesSet = 0; secondsSet = 0;
  minutesConfirmed = false; secondsConfirmed = false;
  countdownRemaining = 0;
  lastUpdateMs = millis();
  lastFlashMs = millis();
}

bool overrideDisplay() {
  return mode != Mode::Clock;
}

void handleSW1Press() {
  if (mode == Mode::Clock) {
    // enter setting mode
    mode = Mode::Setting;
    minutesSet = 0; secondsSet = 0;
    minutesConfirmed = false; secondsConfirmed = false;
    drawSettingStatic();
    updateSettingValues();
  } else if (mode == Mode::Alarm) {
    // acknowledge alarm -> back to clock
    auto &tft = DisplayCore::getTFT();
    tft.invertDisplay(false);
    mode = Mode::Clock;
  }
}

void handleEncoderDelta(uint8_t encoderIndex, long delta) {
  if (mode != Mode::Setting) return;
  // invert direction to make CW increment
  delta = -delta;
  if (encoderIndex == 1 && !minutesConfirmed) {
    minutesSet += (int)delta;
    if (minutesSet < 0) minutesSet = 0;
    if (minutesSet > 180) minutesSet = 180;
    updateSettingValues();
  } else if (encoderIndex == 2 && !secondsConfirmed) {
    secondsSet += (int)delta;
    if (secondsSet < 0) secondsSet = 0;
    if (secondsSet > 59) secondsSet = 59;
    updateSettingValues();
  }
}

void handleEncoderPress(uint8_t encoderIndex) {
  if (mode != Mode::Setting) return;
  if (encoderIndex == 1 && !minutesConfirmed) {
    minutesConfirmed = true;
    updateSettingValues();
  } else if (encoderIndex == 2 && !secondsConfirmed) {
    secondsConfirmed = true;
    updateSettingValues();
  }

  if (minutesConfirmed && secondsConfirmed) {
    countdownRemaining = (uint32_t)minutesSet * 60UL + (uint32_t)secondsSet;
    if (countdownRemaining == 0) {
      // nothing to count, go back
      mode = Mode::Clock;
    } else {
      mode = Mode::Countdown;
      lastUpdateMs = millis();
      drawCountdown();
    }
  }
}

void update() {
  uint32_t now = millis();
  if (mode == Mode::Countdown) {
    if (now - lastUpdateMs >= 250) {
      // update display 4x per second, decrement every 1s
      lastUpdateMs = now;
      static uint32_t accum = 0;
      accum += 250;
      if (accum >= 1000) {
        accum -= 1000;
        if (countdownRemaining > 0) {
          countdownRemaining--;
        }
      }
      drawCountdown();
      if (countdownRemaining == 0) {
        mode = Mode::Alarm;
        lastFlashMs = now;
        flashOn = false;
      }
    }
  } else if (mode == Mode::Alarm) {
    if (now - lastFlashMs >= 300) {
      lastFlashMs = now;
      flashOn = !flashOn;
      drawAlarm();
    }
  }
}

}


