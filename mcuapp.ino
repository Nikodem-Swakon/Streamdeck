#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>   // <- ważne, zmieniamy bibliotekę!
#include <RotaryEncoder.h>

// ==== KONFIGURACJA PINÓW TFT ====
// CS masz zwarty do GND, więc w konstruktorze przekażemy -1
#define TFT_CS   10
#define TFT_DC   8
#define TFT_RST  9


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

// ==== OBIEKT EKRANU (dla ST7789, CS = -1) ====
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// ==== ZMIENNE ====
long oldEnc1 = 0, oldEnc2 = 0;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("=== TEST START ===");


  // Inicjalizacja ST7789 (240x280)
  tft.init(240, 280);
  tft.setRotation(2); // sprawdź: 0, 1, 2, 3 – który pasuje do orientacji
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 10);
  tft.println("ST7789 OK!");

  delay(500);
  tft.fillScreen(ST77XX_BLUE);
  delay(500);
  tft.fillScreen(ST77XX_RED);
  delay(500);
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(10, 30);
  tft.println("Pozdrowionka dla pierozka!!!! :D");

  // Enkodery SW
  pinMode(ENC1_SW, INPUT_PULLUP);
  pinMode(ENC2_SW, INPUT_PULLUP);

  // Przyciski testowe
  pinMode(SW1, INPUT_PULLUP);
  pinMode(SW2, INPUT_PULLUP);
  pinMode(SW3, INPUT_PULLUP);
  pinMode(SW4, INPUT_PULLUP);
}

void loop() {
  // ==== ENKODERY ====
  enc1.tick();
  enc2.tick();

  long newEnc1 = enc1.getPosition();
  long newEnc2 = enc2.getPosition();

  if (newEnc1 != oldEnc1) {
    Serial.print("Encoder 1: ");
    Serial.println(newEnc1);
    oldEnc1 = newEnc1;

    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(10, 30);
    tft.print("Enc1 val: ");
    tft.println(newEnc1);
  }

  if (newEnc2 != oldEnc2) {
    Serial.print("Encoder 2: ");
    Serial.println(newEnc2);
    oldEnc2 = newEnc2;

    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(10, 50);
    tft.print("Enc2 val: ");
    tft.println(newEnc2);
  }

  if (!digitalRead(ENC1_SW)) {
    Serial.println("ENC1 button pressed");
    tft.fillScreen(ST77XX_GREEN);
    delay(200);
  }

  if (!digitalRead(ENC2_SW)) {
    Serial.println("ENC2 button pressed");
    tft.fillScreen(ST77XX_CYAN);
    delay(200);
  }

  // ==== TEST PRZYCISKÓW ====
  if (!digitalRead(SW1)) { Serial.println("SW1 pressed"); delay(200); }
  if (!digitalRead(SW2)) { Serial.println("SW2 pressed"); delay(200); }
  if (!digitalRead(SW3)) { Serial.println("SW3 pressed"); delay(200); }
  if (!digitalRead(SW4)) { Serial.println("SW4 pressed"); delay(200); }
}
