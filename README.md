<div align="center">
  <p>
    <strong>🇬🇧 English</strong> &nbsp;|&nbsp; <a href="README.pl.md">🇵🇱 Polski</a>
  </p>
  <img src="hardware/enclosure/images/enclosure-front.png" alt="Color Organ Assembled Enclosure" width="210" />
  <h1>Color Organ (8×8 LED Matrix) 🎵🌈</h1>
  <p><strong>A compact, real-time ESP32 audio spectrum visualizer featuring a DFRobot MSM261 I²S MEMS microphone, 128-point FFT processing, an 8×8 WS2812B NeoPixel RGB matrix, a custom single-sided PCB, and a 3D-printed PLA enclosure.</strong></p>

  <p>
    <a href="#hardware--pin-configuration"><img src="https://img.shields.io/badge/MCU-ESP32--WROOM--32-f43f5e.svg?style=for-the-badge" alt="MCU ESP32" /></a>
    <a href="#how-it-works"><img src="https://img.shields.io/badge/DSP-128--pt_FFT_%7C_4_kHz-a855f7.svg?style=for-the-badge" alt="DSP 128-pt FFT" /></a>
    <a href="#hardware--pin-configuration"><img src="https://img.shields.io/badge/display-8x8_WS2812B_NeoPixel-06b6d4.svg?style=for-the-badge" alt="8x8 NeoPixel" /></a>
    <a href="#hardware--pin-configuration"><img src="https://img.shields.io/badge/audio-DFRobot_MSM261_I2S-fb923c.svg?style=for-the-badge" alt="I2S MEMS Mic" /></a>
    <a href="docs/Documentation_IEO-1.pdf"><img src="https://img.shields.io/badge/course-Smart_Electronics_IEO--1-3b82f6.svg?style=for-the-badge" alt="Smart Electronics IEO-1" /></a>
  </p>
</div>

---

## Table of Contents

- [Features](#features)
- [How It Works](#how-it-works)
- [Hardware & Pin Configuration](#hardware--pin-configuration)
- [PCB & Schematics](#pcb--schematics)
- [3D-Printed Enclosure](#3d-printed-enclosure)
- [Firmware & Getting Started](#firmware--getting-started)
- [Documentation](#documentation)
- [Authors & Credits](#authors--credits)

---

## Features

- Real-time ambient audio capture using a **DFRobot MSM261** I²S MEMS microphone (no manual calibration required).
- **128-point Fast Fourier Transform (FFT)** with Hamming windowing on the ESP32.
- Spectrum split into **8 frequency bands** covering **62.5 Hz – 2,000 Hz**.
- Visualized on a **64-LED (8×8) WS2812B NeoPixel matrix** using serpentine addressing.
- Smooth bar dynamics: instantaneous rise on volume peaks and gradual step-by-step fall-off.
- Custom single-sided **Eagle PCB** with **LM317** 5 V linear voltage regulation.
- Custom multi-part **3D-printed PLA enclosure** with dedicated compartments, PCB mounting rails, LED diffuser grid, microphone cutout, and ON/OFF switch slot.

---

## How It Works

1. **Audio Acquisition:** The ESP32 reads 128 16-bit audio samples from the I²S MEMS microphone.
2. **FFT Processing:** A Hamming window is applied, followed by forward FFT and complex-to-magnitude conversion (`arduinoFFT`).
3. **Band Grouping:** FFT bins are summed into 8 bands defined by `bandBorders = {2, 4, 6, 9, 13, 18, 25, 40, 64}` and mapped to bar heights `0–8`.
4. **LED Visualization:** Bars update at ~20 Hz (`50 ms` loop delay) on the serpentine-wired 8×8 matrix. Brightness is capped at `5 / 255` in software to limit current draw (~200 mA measured).

### Processing Parameters

| Parameter | Value |
| --- | --- |
| Microcontroller | ESP32 (`ESP32-WROOM-32`) |
| Sampling frequency (`SAMPLING_FREQUENCY`) | 4,000 Hz |
| FFT size | 128 samples |
| Sample resolution | 16-bit |
| Frequency bands | 8 |
| Analysed frequency range | 62.5 – 2,000 Hz |
| Refresh rate | ~20 Hz (50 ms delay) |
| Latency | < 100 ms |
| LED brightness limit | 5 / 255 |

### Frequency Bands & Colors

| Band | Column | FFT Bins | Frequency Range | Color (RGB) |
| --- | --- | --- | --- | --- |
| 1 | 0 | 2 – 3 | 62.5 – 125.0 Hz | Blue `(0, 0, 255)` |
| 2 | 1 | 4 – 5 | 125.0 – 187.5 Hz | Green `(0, 255, 0)` |
| 3 | 2 | 6 – 8 | 187.5 – 281.25 Hz | Red `(255, 0, 0)` |
| 4 | 3 | 9 – 12 | 281.25 – 406.25 Hz | Blue `(0, 0, 255)` |
| 5 | 4 | 13 – 17 | 406.25 – 562.5 Hz | Green `(0, 255, 0)` |
| 6 | 5 | 18 – 24 | 562.5 – 781.25 Hz | Red `(255, 0, 0)` |
| 7 | 6 | 25 – 39 | 781.25 – 1,250.0 Hz | Blue `(0, 0, 255)` |
| 8 | 7 | 40 – 63 | 1,250.0 – 2,000.0 Hz | Green `(0, 255, 0)` |

---

## Hardware & Pin Configuration

### Main Components

- **ESP32-WROOM-32** DevKit v1 microcontroller
- **DFRobot MSM261** I²S MEMS microphone (59 dB SNR, 140 dB SPL max, 50 Hz – 15 kHz)
- **8×8 NeoPixel LED Matrix** (64 × WS2812B RGB LEDs)
- **LM317** adjustable linear voltage regulator configured for 5 V output (`R1 = 240 Ω`, `R2 = 720 Ω`, `C1 = 100 nF`, `C2 = 1 µF`, `R3 = 3 Ω` current-limiting resistor)
- **Power:** Battery supply stepped down to 5 V via the LM317 circuit (documentation notes 7.4 V down to 5 V; BOM lists a Li-Po battery) and an ON/OFF power switch
- **Single-sided PCB** (5.5 × 5.0 cm)
- **3D-printed PLA enclosure** with 4 × M3×12 mm screws

### ESP32 Pinout

| Signal | ESP32 Pin | Notes |
| --- | --- | --- |
| NeoPixel Matrix Data (`PIN_LED`) | `GPIO 12` | Single-wire WS2812B data line |
| I²S Serial Clock (`I2S_SCK_IO`) | `GPIO 2` | Microphone `SCK` |
| I²S Word Select (`I2S_WS_IO`) | `GPIO 15` | Microphone `WS` |
| I²S Data In (`I2S_DI_IO`) | `GPIO 4` | Microphone `DI` |
| Microphone `MODE` | `GND` | Tied permanently to GND (left channel) |

---

## PCB & Schematics

The electronics are built on a single-sided PCB (all traces routed on the bottom layer, minimum 0.4 mm trace/clearance, minimum 0.8 mm ground traces) designed in **Eagle** by [MichalPorazko](https://github.com/MichalPorazko). It uses through-hole (THT) components alongside 0805 SMD resistors.

All PCB source files, 3D exports, and schematic images are in [`hardware/pcb/`](hardware/pcb/):

- [`hardware/pcb/zwyciestwo v2.f3z`](hardware/pcb/zwyciestwo%20v2.f3z) — Fusion 360 + Eagle 3D PCB assembly archive
- [`hardware/pcb/zwyciestwo v3.obj`](hardware/pcb/zwyciestwo%20v3.obj) / [`.mtl`](hardware/pcb/zwyciestwo%20v3.mtl) / [`.stl`](hardware/pcb/zwyciestwo%20v3.stl) — 3D PCB mesh exports

<p align="center">
  <img src="hardware/pcb/images/schematic-eagle.png" alt="Eagle Electrical Schematic" width="48%">
  <img src="hardware/pcb/images/pcb-layout-eagle.png" alt="Eagle Single-Sided PCB Layout" width="48%">
</p>
<p align="center">
  <img src="hardware/pcb/images/power-supply-ltspice.png" alt="LTspice LM317 5V Power Supply Schematic" width="48%">
  <img src="hardware/pcb/images/pcb-3d.png" alt="3D Render of the PCB" width="48%">
</p>

---

## 3D-Printed Enclosure

The enclosure is designed for **3D printing in PLA** and consists of three parts located in [`hardware/enclosure/`](hardware/enclosure/):

| File | Description | Dimensions (approx.) |
| --- | --- | --- |
| [`enclosure.stl`](hardware/enclosure/enclosure.stl) | Main enclosure housing with internal compartments, PCB mounting slots, cable channels, and microphone cutout | 165 × 100 × 120 mm |
| [`enclosure_lid.stl`](hardware/enclosure/enclosure_lid.stl) | Enclosure cover plate with a 25 × 25 mm `ON/OFF` switch cutout and M3 screw holes | 165 × 100 × 8 mm |
| [`led_matrix_cover.stl`](hardware/enclosure/led_matrix_cover.stl) | Front 8×8 LED matrix diffuser grid faceplate (`LED FFT`) with 4 M3 mounting holes | 89.8 × 128.4 × 5 mm |

### Assembly Sequence

1. Mount the soldered PCB into the internal support rails inside the main enclosure (`enclosure.stl`).
2. Seat the 8×8 NeoPixel LED matrix behind the front recessed opening and route the wiring through the internal channels.
3. Mount the I²S MEMS microphone behind the front `MIKROFON` opening.
4. Connect the battery, ON/OFF switch, LED matrix, and microphone according to the schematic.
5. Fasten the LED grid faceplate (`led_matrix_cover.stl`) and enclosure lid (`enclosure_lid.stl`) with M3×12 mm screws.

<p align="center">
  <img src="hardware/enclosure/images/enclosure-exploded.png" alt="Color Organ Enclosure Exploded View" width="32%">
  <img src="hardware/enclosure/images/enclosure-onoff.png" alt="Enclosure Bottom Lid with ON/OFF Switch Cutout" width="32%">
  <img src="hardware/enclosure/images/enclosure-interior.png" alt="Enclosure Interior Compartments and PCB Rails" width="32%">
</p>

---

## Firmware & Getting Started

The ESP32 Arduino sketch is located at [`firmware/color_organ/color_organ.ino`](firmware/color_organ/color_organ.ino) (originally created in [`w0jAk/AudioLevelMeter`](https://github.com/w0jAk/AudioLevelMeter/tree/main)).

### Required Arduino Libraries

Install the following libraries via the Arduino IDE Library Manager:

- `Adafruit_NeoPixel`
- `DFrobot_MSM261`
- `arduinoFFT`

### Flashing

1. Open [`firmware/color_organ/color_organ.ino`](firmware/color_organ/color_organ.ino) in the **Arduino IDE** with ESP32 board support installed.
2. Select your ESP32 board (e.g., *ESP32 Dev Module*) and serial port.
3. Verify the wiring matches the pin configuration above.
4. Compile and upload the sketch. Sensitivity can be tuned via the `map(volLevelRaw[i], 0, 4000, 0, 8)` range in `getAudioData()`.

---

## Documentation

- Full project report (English): [`docs/Documentation_IEO-1.pdf`](docs/Documentation_IEO-1.pdf)
- Full project report (Polish): [`docs/Dokumentacja IEO-1.pdf`](docs/Dokumentacja%20IEO-1.pdf)
- Developed for the *Smart Electronics — Open Laboratory* (*Inteligentna elektronika — laboratorium otwarte*) course.

---

## Authors & Credits

| Role | Author | Link |
| --- | --- | --- |
| **Firmware / Software & Soldering** | w0jAk | [github.com/w0jAk/AudioLevelMeter](https://github.com/w0jAk/AudioLevelMeter/tree/main) |
| **PCB & Electronics Schematics** | Michał (`MichalPorazko`) | [github.com/MichalPorazko](https://github.com/MichalPorazko) |
| **Documentation & 3D Enclosure** | Das-Letzte-Kemonomimi | [github.com/Das-Letzte-Kemonomimi](https://github.com/Das-Letzte-Kemonomimi) |

See also [CONTRIBUTORS.md](CONTRIBUTORS.md).
