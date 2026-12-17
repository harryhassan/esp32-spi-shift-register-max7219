#include <Arduino.h>
#include <SPI.h>

constexpr int PIN_SCK = 18;
constexpr int PIN_MISO = -1; // Unused for write-only 74HC595
constexpr int PIN_MOSI = 23;
constexpr int PIN_LATCH = 5; // Storage-register latch (STCP) for 74HC595

constexpr uint32_t SPI_CLOCK_HZ = 1000000; // 1 MHz as specified in lab guide
constexpr unsigned long SHIFT_INTERVAL_MS = 250;

enum class Mode {
  STATIC_OFF,
  STATIC_ON,
  STATIC_ALTERNATE,
  SHIFTING
};

Mode currentMode = Mode::STATIC_OFF;
uint8_t shiftBitIndex = 0;
unsigned long lastShiftMs = 0;

void writeShiftRegister(uint8_t value) {
  SPI.beginTransaction(SPISettings(SPI_CLOCK_HZ, MSBFIRST, SPI_MODE0));
  digitalWrite(PIN_LATCH, LOW);
  SPI.transfer(value);
  digitalWrite(PIN_LATCH, HIGH); // Rising edge updates parallel outputs
  SPI.endTransaction();
}

void printBinary(uint8_t value) {
  for (int bit = 7; bit >= 0; --bit) {
    Serial.print((value >> bit) & 0x01);
  }
}

void applyStaticPattern(uint8_t pattern, const char* label) {
  writeShiftRegister(pattern);
  Serial.print(label);
  Serial.print(" -> 0b");
  printBinary(pattern);
  Serial.println();
}

void handleCommand(String cmd) {
  cmd.trim();
  cmd.toUpperCase();

  if (cmd.length() == 0) {
    return;
  }

  if (cmd == "ON") {
    currentMode = Mode::STATIC_ON;
    applyStaticPattern(0xFF, "ON");
  } else if (cmd == "OFF") {
    currentMode = Mode::STATIC_OFF;
    applyStaticPattern(0x00, "OFF");
  } else if (cmd == "ALTERNATE") {
    currentMode = Mode::STATIC_ALTERNATE;
    applyStaticPattern(0xAA, "ALTERNATE"); // 10101010 alternating ON/OFF
  } else if (cmd == "SHIFT") {
    currentMode = Mode::SHIFTING;
    shiftBitIndex = 0;
    uint8_t pattern = static_cast<uint8_t>(1U << shiftBitIndex);
    writeShiftRegister(pattern);
    Serial.print("SHIFT -> 0b");
    printBinary(pattern);
    Serial.println();
    lastShiftMs = millis();
  } else {
    Serial.print("Unknown command: ");
    Serial.println(cmd);
    Serial.println("Valid commands: ON, OFF, ALTERNATE, SHIFT");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_LATCH, OUTPUT);
  digitalWrite(PIN_LATCH, HIGH);

  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_LATCH);

  writeShiftRegister(0x00);
  Serial.println("Ready. Send command: ON, OFF, ALTERNATE, or SHIFT");
}

void loop() {
  while (Serial.available() > 0) {
    String incoming = Serial.readStringUntil('\n');
    handleCommand(incoming);
  }

  if (currentMode == Mode::SHIFTING) {
    unsigned long now = millis();
    if (now - lastShiftMs >= SHIFT_INTERVAL_MS) {
      lastShiftMs += SHIFT_INTERVAL_MS;
      shiftBitIndex = static_cast<uint8_t>((shiftBitIndex + 1) % 8);
      uint8_t pattern = static_cast<uint8_t>(1U << shiftBitIndex);
      writeShiftRegister(pattern);
      Serial.print("SHIFT -> 0b");
      printBinary(pattern);
      Serial.println();
    }
  }
}