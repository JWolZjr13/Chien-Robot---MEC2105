#include <Adafruit_NeoPixel.h>
#include "config.h"

// Test anneau NeoPixel 15 LEDs
// Sequence: rouge, vert, bleu, arc-en-ciel, blink blanc, blink arc-en-ciel

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600);
  strip.begin();
  strip.setBrightness(30);
  strip.clear();
  strip.show();
  Serial.println("TEST LEDS");
  delay(1000);

  // Rouge
  Serial.println("ROUGE");
  for(int j = 0; j < LED_COUNT; j++)
    strip.setPixelColor(j, strip.Color(255, 0, 0));
  strip.show(); delay(1000);

  // Vert
  Serial.println("VERT");
  for(int j = 0; j < LED_COUNT; j++)
    strip.setPixelColor(j, strip.Color(0, 255, 0));
  strip.show(); delay(1000);

  // Bleu
  Serial.println("BLEU");
  for(int j = 0; j < LED_COUNT; j++)
    strip.setPixelColor(j, strip.Color(0, 0, 255));
  strip.show(); delay(1000);

  // Arc-en-ciel statique
  Serial.println("ARC-EN-CIEL");
  for(int j = 0; j < LED_COUNT; j++)
    strip.setPixelColor(j, strip.gamma32(strip.ColorHSV(j * 65536L / LED_COUNT)));
  strip.show(); delay(2000);

  // Blink blanc 3x
  Serial.println("BLINK BLANC 3x");
  for(int i = 0; i < 3; i++) {
    for(int j = 0; j < LED_COUNT; j++)
      strip.setPixelColor(j, strip.Color(255, 255, 255));
    strip.show(); delay(1000);
    strip.clear(); strip.show(); delay(1000);
  }

  // Blink arc-en-ciel 3x
  Serial.println("BLINK ARC-EN-CIEL 3x");
  for(int i = 0; i < 3; i++) {
    for(int j = 0; j < LED_COUNT; j++)
      strip.setPixelColor(j, strip.gamma32(strip.ColorHSV(j * 65536L / LED_COUNT)));
    strip.show(); delay(1000);
    strip.clear(); strip.show(); delay(1000);
  }

  strip.clear(); strip.show();
  Serial.println("DONE");
  while(1);
}

void loop() {}