#include <Arduino.h>
#include <SPI.h>

constexpr int PIN_SCK = 18;
constexpr int PIN_MISO = -1; // Unused for write-only 74HC595
constexpr int PIN_MOSI = 23;
constexpr int PIN_LATCH = 5; // Storage-register latch (STCP) for 74HC595

constexpr uint32_t SPI_CLOCK_HZ = 1000000; // 1 MHz as specified 
constexpr unsigned long UPDATE_INTERVAL_MS = 1000;

uint8_t counterValue = 0;
unsigned long lastUpdateMs = 0;

void writeShiftRegister(uint8_t value) {
  SPI.beginTransaction(SPISettings(SPI_CLOCK_HZ, MSBFIRST, SPI_MODE0));
  digitalWrite(PIN_LATCH, LOW);
  SPI.transfer(value);
  digitalWrite(PIN_LATCH, HIGH); // Rising edge updates parallel outputs
  SPI.endTransaction();
}

void printCounterStatus(uint8_t value) {
  Serial.print("Decimal: ");
  Serial.print(value);
  Serial.print(" | Binary: ");
  for (int bit = 7; bit >= 0; --bit) {
    Serial.print((value >> bit) & 0x01);
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_LATCH, OUTPUT);
  digitalWrite(PIN_LATCH, HIGH);

  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_LATCH);

  writeShiftRegister(counterValue);
  printCounterStatus(counterValue);
  lastUpdateMs = millis();
}

void loop() {
  unsigned long now = millis();
  if (now - lastUpdateMs >= UPDATE_INTERVAL_MS) {
    lastUpdateMs += UPDATE_INTERVAL_MS;

    // 8-bit counter wraps automatically from 255 back to 0
    counterValue = static_cast<uint8_t>(counterValue + 1);

    writeShiftRegister(counterValue);
    printCounterStatus(counterValue);
  }
}