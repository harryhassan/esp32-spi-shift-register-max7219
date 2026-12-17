# ESP32 SPI Peripheral Control: 74HC595 & MAX7219

Synchronous **SPI** (`SPI.h`) peripheral control on the **ESP32** using **PlatformIO** and **Wokwi**.

> **Branch Overview:**
> - `main` — **MAX7219 8x8 LED Matrix SPI Controller**
> - [`variant/74hc595-command-leds`](../../tree/variant/74hc595-command-leds) — **74HC595 Shift Register Serial Command LED Controller** (`ON`, `OFF`, `ALTERNATE`, `SHIFT`)
> - [`variant/74hc595-binary-counter`](../../tree/variant/74hc595-binary-counter) — **74HC595 8-Bit Binary Counter (0–255)**

---

## Problem Statement
Configure the ESP32 hardware SPI bus (`SCK = GPIO 18`, `MOSI = GPIO 23`, `CS = GPIO 5`) with transaction-based SPI settings to drive a **MAX7219 8x8 LED matrix** module (decoding, scan limit, intensity, and custom dot-matrix patterns).

---

## Simulation Screenshots
![MAX7219 Circuit](docs/images/max7219-wokwi-circuit.png)
![Pattern 1](docs/images/max7219-pattern-1.png)
![Pattern 2](docs/images/max7219-pattern-2.png)

---

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)
