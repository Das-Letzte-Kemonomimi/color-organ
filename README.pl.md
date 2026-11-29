<div align="center">
  <p>
    <a href="README.md">🇬🇧 English</a> &nbsp;|&nbsp; <strong>🇵🇱 Polski</strong>
  </p>
  <img src="hardware/enclosure/images/enclosure-front.png" alt="Złożona obudowa kolorofonu" width="210" />
  <h1>Kolorofon (Matryca LED 8×8) 🎵🌈</h1>
  <p><strong>Kompaktowy wizualizator spektrum audio w czasie rzeczywistym na ESP32 z mikrofonem cyfrowym I²S MEMS DFRobot MSM261, analizą 128-punktową FFT, matrycą 8×8 RGB WS2812B, własną jednostronną płytką PCB i obudową z druku 3D (PLA).</strong></p>

  <p>
    <a href="#sprzęt-i-konfiguracja-pinów"><img src="https://img.shields.io/badge/MCU-ESP32--WROOM--32-f43f5e.svg?style=for-the-badge" alt="MCU ESP32" /></a>
    <a href="#zasada-działania"><img src="https://img.shields.io/badge/DSP-128--pkt_FFT_%7C_4_kHz-a855f7.svg?style=for-the-badge" alt="DSP 128-pkt FFT" /></a>
    <a href="#sprzęt-i-konfiguracja-pinów"><img src="https://img.shields.io/badge/wyświetlacz-8x8_WS2812B_NeoPixel-06b6d4.svg?style=for-the-badge" alt="8x8 NeoPixel" /></a>
    <a href="#sprzęt-i-konfiguracja-pinów"><img src="https://img.shields.io/badge/audio-DFRobot_MSM261_I2S-fb923c.svg?style=for-the-badge" alt="Mikrofon I2S MEMS" /></a>
    <a href="docs/Dokumentacja%20IEO-1.pdf"><img src="https://img.shields.io/badge/przedmiot-Inteligentna_Elektronika_IEO--1-3b82f6.svg?style=for-the-badge" alt="Inteligentna Elektronika IEO-1" /></a>
  </p>
</div>

---

## Spis treści

- [Funkcje i możliwości](#funkcje-i-możliwości)
- [Zasada działania](#zasada-działania)
- [Sprzęt i konfiguracja pinów](#sprzęt-i-konfiguracja-pinów)
- [Płytka PCB i schematy](#płytka-pcb-i-schematy)
- [Obudowa 3D](#obudowa-3d)
- [Oprogramowanie i uruchomienie](#oprogramowanie-i-uruchomienie)
- [Dokumentacja](#dokumentacja)
- [Autorzy i podziękowania](#autorzy-i-podziękowania)

---

## Funkcje i możliwości

- Zbieranie dźwięku z otoczenia w czasie rzeczywistym przez cyfrowy mikrofon I²S MEMS **DFRobot MSM261** (bez konieczności kalibracji przez użytkownika).
- Analiza sygnału za pomocą **128-punktowej szybkiej transformaty Fouriera (FFT)** z oknem Hamminga na mikrokontrolerze ESP32.
- Podział spektrum na **8 pasm częstotliwościowych** w zakresie **62.5 Hz – 2000 Hz**.
- Wizualizacja na **64-diodowej matrycy LED RGB WS2812B (8×8)** z adresowaniem serpentynowym.
- Dynamiczna animacja słupków: natychmiastowy wzrost przy skokach głośności oraz stopniowe opadanie o jedną pozycję na klatkę.
- Jednostronna płytka **PCB zaprojektowana w Eagle** z regulatorem napięcia **LM317** (5 V).
- Wieloczęściowa **obudowa z druku 3D (PLA)** z przegrodami wewnętrznymi, prowadnicami pod PCB, kratką dyfuzyjną na matrycę LED, otworem na mikrofon oraz wycięciem na przełącznik `ON/OFF`.

---

## Zasada działania

1. **Akwizycja sygnału:** ESP32 odczytuje 128 16-bitowych próbek audio z mikrofonu I²S.
2. **Przetwarzanie FFT:** Na próbkach nakładane jest okno Hamminga, a następnie obliczana jest transformata FFT i amplituda widma (`arduinoFFT`).
3. **Podział na pasma:** Prążki FFT sumowane są do 8 pasm zgodnie z tablicą `bandBorders = {2, 4, 6, 9, 13, 18, 25, 40, 64}` i mapowane na wysokość słupków `0–8`.
4. **Wizualizacja LED:** Matryca odświeżana jest z częstotliwością ok. 20 Hz (opóźnienie pętli `50 ms`) w układzie serpentynowym. Jasność została ograniczona programowo do `5 / 255` w celu zmniejszenia poboru prądu (ok. 200 mA podczas testów).

### Parametry przetwarzania

| Parametr | Wartość |
| --- | --- |
| Mikrokontroler | ESP32 (`ESP32-WROOM-32`) |
| Częstotliwość próbkowania (`SAMPLING_FREQUENCY`) | 4000 Hz |
| Liczba próbek FFT | 128 |
| Rozdzielczość próbek | 16-bit |
| Liczba pasm częstotliwościowych | 8 |
| Analizowany zakres częstotliwości | 62.5 – 2000 Hz |
| Częstotliwość odświeżania | ok. 20 Hz (opóźnienie 50 ms) |
| Opóźnienie reakcji | < 100 ms |
| Jasność LED | 5 / 255 |

### Pasma częstotliwościowe i kolory

| Pasmo | Kolumna | Indeksy FFT | Zakres częstotliwości | Kolor (RGB) |
| --- | --- | --- | --- | --- |
| 1 | 0 | 2 – 3 | 62.5 – 125.0 Hz | Niebieski `(0, 0, 255)` |
| 2 | 1 | 4 – 5 | 125.0 – 187.5 Hz | Zielony `(0, 255, 0)` |
| 3 | 2 | 6 – 8 | 187.5 – 281.25 Hz | Czerwony `(255, 0, 0)` |
| 4 | 3 | 9 – 12 | 281.25 – 406.25 Hz | Niebieski `(0, 0, 255)` |
| 5 | 4 | 13 – 17 | 406.25 – 562.5 Hz | Zielony `(0, 255, 0)` |
| 6 | 5 | 18 – 24 | 562.5 – 781.25 Hz | Czerwony `(255, 0, 0)` |
| 7 | 6 | 25 – 39 | 781.25 – 1250.0 Hz | Niebieski `(0, 0, 255)` |
| 8 | 7 | 40 – 63 | 1250.0 – 2000.0 Hz | Zielony `(0, 255, 0)` |

---

## Sprzęt i konfiguracja pinów

### Główne komponenty

- Mikrokontroler **ESP32-WROOM-32** DevKit v1
- Mikrofon cyfrowy I²S MEMS **DFRobot MSM261** (SNR 59 dB, maks. 140 dB SPL, pasmo 50 Hz – 15 kHz)
- **Matryca LED NeoPixel 8×8** (64 diody RGB WS2812B)
- Regulator napięcia **LM317** ustawiony na wyjście 5 V (`R1 = 240 Ω`, `R2 = 720 Ω`, `C1 = 100 nF`, `C2 = 1 µF`, rezystor ograniczający `R3 = 3 Ω`)
- **Zasilanie:** bateryjne obniżane do 5 V przez układ z LM317 (dokumentacja opisuje obniżanie z 7.4 V do 5 V; w kosztorysie widnieje ogniwo Li-Po) oraz włącznik `ON/OFF`
- **Jednostronna płytka PCB** (5.5 × 5.0 cm)
- **Obudowa z druku 3D (PLA)** skręcana 4 śrubami M3×12 mm

### Wyprowadzenia ESP32

| Sygnał | Pin ESP32 | Uwagi |
| --- | --- | --- |
| Dane matrycy NeoPixel (`PIN_LED`) | `GPIO 12` | Jednoprzewodowa linia danych WS2812B |
| Zegar I²S (`I2S_SCK_IO`) | `GPIO 2` | Pin `SCK` mikrofonu |
| Wybór słowa I²S (`I2S_WS_IO`) | `GPIO 15` | Pin `WS` mikrofonu |
| Dane I²S (`I2S_DI_IO`) | `GPIO 4` | Pin `DI` mikrofonu |
| Pin `MODE` mikrofonu | `GND` | Podłączony na stałe do masy (lewy kanał) |

---

## Płytka PCB i schematy

Elektronika została zmontowana na jednostronnej płytce PCB (ścieżki prowadzone na warstwie dolnej, min. szerokość i odstęp ścieżek 0.4 mm, ścieżki masy min. 0.8 mm) zaprojektowanej w programie **Eagle** przez [MichalPorazko](https://github.com/MichalPorazko). Montaż łączy elementy przewlekane (THT) oraz rezystory SMD 0805.

Wszystkie pliki źródłowe PCB, eksporty 3D i schematy znajdują się w folderze [`hardware/pcb/`](hardware/pcb/):

- [`hardware/pcb/zwyciestwo v2.f3z`](hardware/pcb/zwyciestwo%20v2.f3z) — archiwum złożenia Fusion 360 + Eagle PCB 3D
- [`hardware/pcb/zwyciestwo v3.obj`](hardware/pcb/zwyciestwo%20v3.obj) / [`.mtl`](hardware/pcb/zwyciestwo%20v3.mtl) / [`.stl`](hardware/pcb/zwyciestwo%20v3.stl) — eksporty siatki 3D płytki PCB

<p align="center">
  <img src="hardware/pcb/images/schematic-eagle.png" alt="Schemat ideowy w Eagle" width="48%">
  <img src="hardware/pcb/images/pcb-layout-eagle.png" alt="Projekt jednostronnej płytki PCB w Eagle" width="48%">
</p>
<p align="center">
  <img src="hardware/pcb/images/power-supply-ltspice.png" alt="Schemat układu zasilania LM317 w LTspice" width="48%">
  <img src="hardware/pcb/images/pcb-3d.png" alt="Render 3D płytki PCB" width="48%">
</p>

---

## Obudowa 3D

Obudowa została zaprojektowana do **druku 3D z materiału PLA** i składa się z trzech elementów umieszczonych w folderze [`hardware/enclosure/`](hardware/enclosure/):

| Plik | Opis | Wymiary (orientacyjne) |
| --- | --- | --- |
| [`enclosure.stl`](hardware/enclosure/enclosure.stl) | Główny korpus obudowy z przegrodami, wspornikami/prowadnicami PCB, kanałami na przewody i otworem na mikrofon | 165 × 100 × 120 mm |
| [`enclosure_lid.stl`](hardware/enclosure/enclosure_lid.stl) | Pokrywa obudowy z wycięciem 25 × 25 mm na włącznik `ON/OFF` oraz otworami pod śruby M3 | 165 × 100 × 8 mm |
| [`led_matrix_cover.stl`](hardware/enclosure/led_matrix_cover.stl) | Przednia maskownica/kratka na matrycę LED 8×8 (`LED FFT`) z 4 otworami montażowymi M3 | 89.8 × 128.4 × 5 mm |

### Kolejność montażu

1. Umieścić zlutowaną płytkę PCB w wewnętrznych prowadnicach korpusu (`enclosure.stl`).
2. Zamontować matrycę LED NeoPixel 8×8 w przednim gnieździe i poprowadzić przewody kanałami wewnętrznymi.
3. Umieścić mikrofon I²S MEMS przy przednim otworze `MIKROFON`.
4. Podłączyć baterię, przełącznik `ON/OFF`, matrycę LED i mikrofon zgodnie ze schematem.
5. Przykręcić przednią maskownicę LED (`led_matrix_cover.stl`) oraz pokrywę obudowy (`enclosure_lid.stl`) śrubami M3×12 mm.

<p align="center">
  <img src="hardware/enclosure/images/enclosure-exploded.png" alt="Obudowa kolorofonu — widok rozstrzelony" width="32%">
  <img src="hardware/enclosure/images/enclosure-onoff.png" alt="Pokrywa obudowy z wycięciem ON/OFF" width="32%">
  <img src="hardware/enclosure/images/enclosure-interior.png" alt="Wnętrze korpusu z przegrodami i prowadnicami PCB" width="32%">
</p>

---

## Oprogramowanie i uruchomienie

Kod programu dla mikrokontrolera ESP32 znajduje się w pliku [`firmware/color_organ/color_organ.ino`](firmware/color_organ/color_organ.ino) (oryginalnie przygotowany w repozytorium [`w0jAk/AudioLevelMeter`](https://github.com/w0jAk/AudioLevelMeter/tree/main)).

### Wymagane biblioteki Arduino

Zainstaluj następujące biblioteki przez Menedżera Bibliotek w Arduino IDE:

- `Adafruit_NeoPixel`
- `DFrobot_MSM261`
- `arduinoFFT`

### Wgrywanie programu

1. Otwórz [`firmware/color_organ/color_organ.ino`](firmware/color_organ/color_organ.ino) w **Arduino IDE** z zainstalowaną obsługą płytek ESP32.
2. Wybierz odpowiednią płytkę ESP32 (np. *ESP32 Dev Module*) i port szeregowy.
3. Zweryfikuj poprawność połączeń zgodnie z tabelą wyprowadzeń powyżej.
4. Skompiluj i wgraj kod na ESP32. Czułość reakcji można dopasować parametrami funkcji `map(volLevelRaw[i], 0, 4000, 0, 8)` w `getAudioData()`.

---

## Dokumentacja

- Pełna dokumentacja projektowa (język angielski): [`docs/Documentation_IEO-1.pdf`](docs/Documentation_IEO-1.pdf)
- Pełna dokumentacja projektowa (język polski): [`docs/Dokumentacja IEO-1.pdf`](docs/Dokumentacja%20IEO-1.pdf)
- Projekt zrealizowany w ramach przedmiotu *Inteligentna elektronika — laboratorium otwarte*.

---

## Autorzy i podziękowania

| Zakres prac | Autor | Link |
| --- | --- | --- |
| **Kod / Oprogramowanie i lutowanie** | w0jAk | [github.com/w0jAk/AudioLevelMeter](https://github.com/w0jAk/AudioLevelMeter/tree/main) |
| **Płytka PCB i schematy elektroniczne** | Michał (`MichalPorazko`) | [github.com/MichalPorazko](https://github.com/MichalPorazko) |
| **Dokumentacja i obudowa 3D** | Das-Letzte-Kemonomimi | [github.com/Das-Letzte-Kemonomimi](https://github.com/Das-Letzte-Kemonomimi) |

Zobacz także [CONTRIBUTORS.md](CONTRIBUTORS.md).
