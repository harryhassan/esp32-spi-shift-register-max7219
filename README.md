# ESP32 SPI 74HC595 8-Bit Binary Counter

> Part of the **ESP32 SPI Peripheral Control** repository (see `main` for MAX7219).

## Problem Statement
Implement an 8-bit binary counter (`0-255`) on the ESP32 using SPI and a **74HC595** shift register, updating the 8 LEDs every second and printing decimal/binary telemetry to the Serial Monitor.

## Outputs
![Binary Counter LEDs](docs/images/binary-counter-leds.png)
![Serial Output](docs/images/binary-counter-serial.png)

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)
