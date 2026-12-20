# TremorGuard

An ESP32-based clinical telemetry prototype for objective hand tremor frequency evaluation, built during a 24-hour healthcare and assistive technology hackathon.

## Overview
TremorGuard demonstrates dual-screen state validation across an onboard **SSD1306 I2C OLED display** and a **local web telemetry dashboard** hosted directly by the ESP32 (`TremorGuard_AP` at `192.168.4.1`).

Because an MPU6050 accelerometer was unavailable during the hackathon build, the prototype uses **Hardware-in-the-Loop (HIL) signal synthesis** to simulate and cycle through three clinical tremor states with synchronized updates on both screens.

## Features
- **Local Wi-Fi Access Point:** Broadcasts `TremorGuard_AP` with no external router required.
- **Web Clinical Telemetry Dashboard:** Real-time browser view at `http://192.168.4.1` displaying tremor status, dominant frequency (Hz), confidence level, and medication efficacy.
- **Dual-Screen Synchronization:** Updates both the SSD1306 OLED and the web dashboard simultaneously via the ESP32 `BOOT` button (`GPIO 0`, 350 ms debounce) or the web interface.
- **Clinical States Simulated:**
  1. `Normal / Baseline` — 0.5 Hz | 98% confidence | Optimal
  2. `Physiological Tremor` — 4.2 Hz | 92% confidence | Moderate
  3. `Pathological Tremor` — 6.8 Hz | 96% confidence | Needs Review

## Hardware & Libraries
- **Microcontroller:** ESP32
- **Display:** 0.96" SSD1306 I2C OLED (`0x3C`)
- **Required Arduino Libraries:**
  - `Adafruit GFX Library`
  - `Adafruit SSD1306`

## Usage
1. Open `TremorGuard_ESP32.ino` in the Arduino IDE and select your ESP32 board.
2. Connect the SSD1306 OLED via I2C (`SDA`/`SCL`).
3. Upload the sketch to the ESP32.
4. Connect a phone or laptop to the **`TremorGuard_AP`** Wi-Fi network.
5. Open a browser and navigate to **`http://192.168.4.1`**.
6. Press the ESP32 **`BOOT` button (`GPIO 0`)** or click **Cycle Clinical State** in the dashboard to switch states.

## Planned Next Steps
- Integrate an **MPU6050 6-axis accelerometer/gyroscope** for live 3D motion capture.
- Implement onboard FFT/DSP filtering for real-time frequency extraction.
