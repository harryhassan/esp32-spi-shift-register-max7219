#include <Arduino.h>
#include <SPI.h>

#define CS1 5
#define CS2 17

// 8x8 glyphs (one byte per row)
const uint8_t GLYPH_1[8] = {0x18,0x38,0x18,0x18,0x18,0x18,0x18,0x7E};
const uint8_t GLYPH_2[8] = {0x3C,0x66,0x06,0x0C,0x18,0x30,0x60,0x7E};
const uint8_t GLYPH_A[8] = {0x18,0x3C,0x66,0x66,0x7E,0x66,0x66,0x66};
const uint8_t GLYPH_B[8] = {0x7C,0x66,0x66,0x7C,0x66,0x66,0x66,0x7C};
const uint8_t GLYPH_BLANK[8] = {0,0,0,0,0,0,0,0};

// Send one register/data pair to the group selected by csPin
void maxWrite(uint8_t csPin, uint8_t reg, uint8_t data) {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(csPin, LOW);
  SPI.transfer(reg);
  SPI.transfer(data);
  digitalWrite(csPin, HIGH);   // data latches on CS rising edge
  SPI.endTransaction();
}

void maxInit(uint8_t csPin) {
  maxWrite(csPin, 0x0F, 0x00); // display test off
  maxWrite(csPin, 0x0C, 0x01); // normal operation
  maxWrite(csPin, 0x09, 0x00); // no decode (raw LED rows)
  maxWrite(csPin, 0x0A, 0x08); // medium brightness
  maxWrite(csPin, 0x0B, 0x07); // scan all 8 rows
}

void showGlyph(uint8_t csPin, const uint8_t *g) {
  for (uint8_t row = 0; row < 8; row++) {
    maxWrite(csPin, row + 1, g[row]);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(CS1, OUTPUT);
  pinMode(CS2, OUTPUT);
  digitalWrite(CS1, HIGH);
  digitalWrite(CS2, HIGH);

  SPI.begin(18, -1, 23, -1);   // SCK, MISO (unused), MOSI, SS (manual CS)

  maxInit(CS1);
  maxInit(CS2);
  showGlyph(CS1, GLYPH_BLANK);
  showGlyph(CS2, GLYPH_BLANK);

  Serial.println("Commands: DISPLAY1, DISPLAY2, BOTH, CLEAR1, CLEAR2");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    cmd.toUpperCase();

    if (cmd == "DISPLAY1") {
      showGlyph(CS1, GLYPH_1);
    } else if (cmd == "DISPLAY2") {
      showGlyph(CS2, GLYPH_2);
    } else if (cmd == "BOTH") {
      showGlyph(CS1, GLYPH_A);
      showGlyph(CS2, GLYPH_B);
    } else if (cmd == "CLEAR1") {
      showGlyph(CS1, GLYPH_BLANK);
    } else if (cmd == "CLEAR2") {
      showGlyph(CS2, GLYPH_BLANK);
    } else if (cmd.length() > 0) {
      Serial.println("Unknown command");
      return;
    } else {
      return;
    }
    Serial.println("OK: " + cmd);
  }
}