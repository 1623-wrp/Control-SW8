// Função para atualizar a cor dos LEDs Neopixel
void updateNeoPixelColor(int index, uint8_t r, uint8_t g, uint8_t b) {
  if (index >= 0 && index < NUMPIXELS) {
    pixels.setPixelColor(index, pixels.Color(r, g, b));  // Define a cor do LED-
    pixels.show();                                       // Atualiza os LEDs com a nova cor
  }
}

void setPixelColor(int pixel, uint32_t color) {
  pixels.setPixelColor(pixel, color);
  pixels.show();
}

void ledRedOn(byte pos, byte val) {
  pixels.setPixelColor(pos, pixels.Color(val, 0, 0));
  pixels.show();
}
void ledGreenOn(byte pos, byte val) {
  pixels.setPixelColor(pos, pixels.Color(0, val, 0));
  pixels.show();
}
void ledBlueOn(byte pos, byte val) {
  pixels.setPixelColor(pos, pixels.Color(0, 0, val));
  pixels.show();
}
void ledWitheOn(byte pos, byte val) {
  pixels.setPixelColor(pos, pixels.Color(255, val, 255));
  pixels.show();
}


void ledOn(byte pos, byte ldG, byte ldR, byte ldB) {

  pixels.setPixelColor(pos, pixels.Color(ldG, ldR, ldB));
  pixels.show();
}
void apagaLed() {
  for (int i = 0; i <= 8; i++) {
    pixels.setPixelColor(i, pixels.Color(0, 0, 0));
    pixels.show();
  }
}
void blinkRed() {
  for (int i = 0; i <= 6; i++) {
    pixels.setPixelColor(i, pixels.Color(255, 0, 0));
    delay(DELAYVAL);
    pixels.show();
  }
  apagaLed();
}
void blinkGrenn() {
  for (int i = 0; i <= 6; i++) {
    pixels.setPixelColor(i, pixels.Color(0, 255, 0));
    delay(DELAYVAL);
    pixels.show();
  }
  apagaLed();
}
void blinkBlue() {
  for (int i = 0; i <= 6; i++) {
    pixels.setPixelColor(i, pixels.Color(0, 0, 255));
    delay(DELAYVAL);
    pixels.show();
  }
  apagaLed();
}
void blinkYellow() {
  for (int i = 0; i <= 6; i++) {
    pixels.setPixelColor(i, pixels.Color(255, 255, 0));
    delay(100);
    pixels.show();
  }
  apagaLed();
}
void blinkWhite() {
  for (int i = 0; i <= 6; i++) {
    pixels.setPixelColor(i, pixels.Color(255, 255, 255));
    delay(100);
    pixels.show();
  }
  apagaLed();
}

void blinkGrenn_test() {
  for (int i = 0; i <= 6; i++) {
    pixels.setPixelColor(i, pixels.Color(0, 255, 0));
    pixels.show();
  }
}


void theaterChaseRainbow(int wait) {
  int firstPixelHue = 0;           // First pixel starts at red (hue 0)
  for (int a = 0; a < 30; a++) {   // Repeat 30 times...
    for (int b = 0; b < 3; b++) {  //  'b' counts from 0 to 2...
      pixels.clear();              //   Set all pixels in RAM to 0 (off)
      // 'c' counts up from 'b' to end of strip in increments of 3...
      for (int c = b; c < pixels.numPixels(); c += 3) {
        int hue = firstPixelHue + c * 65536L / pixels.numPixels();
        uint32_t color = pixels.gamma32(pixels.ColorHSV(hue));  // hue -> RGB
        pixels.setPixelColor(c, color);                         // Set pixel 'c' to value 'color'
      }
      pixels.show();                // Update strip with new contents
      delay(wait);                  // Pause for a moment
      firstPixelHue += 65536 / 90;  // One cycle of color wheel over 90 frames
    }
  }
}
// Rainbow cycle along whole strip. Pass delay time (in ms) between frames.
void rainbow(int wait) {
  for (long firstPixelHue = 0; firstPixelHue < 5 * 65536; firstPixelHue += 256) {
    pixels.rainbow(firstPixelHue);
    pixels.show();  // Update strip with new contents
    delay(wait);    // Pause for a moment
  }
}
