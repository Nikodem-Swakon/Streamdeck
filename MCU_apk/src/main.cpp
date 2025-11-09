#include <Arduino.h>
#include <RotaryEncoder.h>
#include "display_core.h"
#include "clock_display.h"
#include "time_keeper.h"
#include "serial_time_sync.h"
#include "timer_ui.h"

// ==== KONFIGURACJA ENKODERÓW ====
RotaryEncoder enc1(2, 3);
RotaryEncoder enc2(5, 6);

#define ENC1_SW 4
#define ENC2_SW 7

// ==== PRZYCISKI TESTOWE ====
#define SW1 A0
#define SW2 A1
#define SW3 A2
#define SW4 A3

// ==== ZMIENNE ====
long oldEnc1 = 0, oldEnc2 = 0;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("=== START ===");

  // Init TFT
  DisplayCore::begin();
  auto &tft = DisplayCore::getTFT();

  // Ekran powitalny jak wcześniej
  tft.setCursor(10, 10);
  tft.setTextSize(1);
  tft.println("ST7789 OK!");
  delay(500);
  tft.fillScreen(ST77XX_BLUE);
  delay(500);
  tft.fillScreen(ST77XX_RED);
  delay(500);
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(10, 30);
  tft.println("Cursor działa !!!! :D");

  // Enkodery SW
  pinMode(ENC1_SW, INPUT_PULLUP);
  pinMode(ENC2_SW, INPUT_PULLUP);

  // Przyciski testowe
  pinMode(SW1, INPUT_PULLUP);
  pinMode(SW2, INPUT_PULLUP);
  pinMode(SW3, INPUT_PULLUP);
  pinMode(SW4, INPUT_PULLUP);

  // Init clock overlay
  ClockDisplay::begin();
  TimeKeeper::begin();
  TimerUI::begin();
}

void loop() {
  auto &tft = DisplayCore::getTFT();
  SerialTimeSync::process();

  // ==== ENKODERY ====
  enc1.tick();
  enc2.tick();

  long newEnc1 = enc1.getPosition();
  long newEnc2 = enc2.getPosition();

  long delta1 = newEnc1 - oldEnc1;
  long delta2 = newEnc2 - oldEnc2;

  if (delta1 != 0) {
    Serial.print("Encoder 1: ");
    Serial.println(newEnc1);
    oldEnc1 = newEnc1;
    TimerUI::handleEncoderDelta(1, delta1);
    if (!TimerUI::overrideDisplay()) {
      tft.fillScreen(ST77XX_BLACK);
      tft.setCursor(10, 30);
      tft.setTextSize(1);
      tft.print("Enc1 val: ");
      tft.println(newEnc1);
    }
  }

  if (delta2 != 0) {
    Serial.print("Encoder 2: ");
    Serial.println(newEnc2);
    oldEnc2 = newEnc2;
    TimerUI::handleEncoderDelta(2, delta2);
    if (!TimerUI::overrideDisplay()) {
      tft.fillScreen(ST77XX_BLACK);
      tft.setCursor(10, 50);
      tft.setTextSize(1);
      tft.print("Enc2 val: ");
      tft.println(newEnc2);
    }
  }

  static bool enc1WasPressed = false;
  bool enc1Pressed = !digitalRead(ENC1_SW);
  if (enc1Pressed && !enc1WasPressed) {
    Serial.println("ENC1 button pressed");
    TimerUI::handleEncoderPress(1);
    if (!TimerUI::overrideDisplay()) {
      tft.fillScreen(ST77XX_GREEN);
    }
  }
  enc1WasPressed = enc1Pressed;

  static bool enc2WasPressed = false;
  bool enc2Pressed = !digitalRead(ENC2_SW);
  if (enc2Pressed && !enc2WasPressed) {
    Serial.println("ENC2 button pressed");
    TimerUI::handleEncoderPress(2);
    if (!TimerUI::overrideDisplay()) {
      tft.fillScreen(ST77XX_CYAN);
    }
  }
  enc2WasPressed = enc2Pressed;

  // ==== TEST PRZYCISKÓW ====
  static bool sw1WasPressed = false;
  bool sw1Pressed = !digitalRead(SW1);
  if (sw1Pressed && !sw1WasPressed) {
    Serial.println("SW1 pressed");
    TimerUI::handleSW1Press();
  }
  sw1WasPressed = sw1Pressed;
  if (!digitalRead(SW2)) { Serial.println("SW2 pressed"); delay(200); }
  if (!digitalRead(SW3)) { Serial.println("SW3 pressed"); delay(200); }
  if (!digitalRead(SW4)) { Serial.println("SW4 pressed"); delay(200); }

  // ==== CLOCK OVERLAY (refresh co ~500 ms) ====
  TimeKeeper::tick();
  TimerUI::update();
  static uint32_t lastUpdateMs = 0;
  uint32_t now = millis();
  if (!TimerUI::overrideDisplay() && (now - lastUpdateMs >= 500)) {
    lastUpdateMs = now;
    uint8_t hour, minute;
    TimeKeeper::getHourMinute(hour, minute);
    ClockDisplay::showTime(hour, minute);
  }
}