# ESP32 SPI 74HC595 Serial Command LED Controller

> Part of the **ESP32 SPI Peripheral Control** repository (see `main` for MAX7219).

## Problem Statement
Control an array of 8 LEDs via a **74HC595** shift register over ESP32 SPI by parsing Serial Monitor commands (`ON`, `OFF`, `ALTERNATE`, `SHIFT`).

## Outputs
![Circuit](docs/images/74hc595-circuit.png)
![Alternate](docs/images/74hc595-alternate.png)
![Shift](docs/images/74hc595-shift.png)

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)
