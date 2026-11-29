/*
 * ESP32 8x8 LED Matrix Color Organ (Audio Spectrum Visualizer)
 *
 * Original firmware by w0jAk:
 * https://github.com/w0jAk/AudioLevelMeter
 *
 * Hardware:
 *  - Microcontroller: ESP32
 *  - Microphone: DFRobot MSM261 I2S MEMS (MODE tied to GND -> left channel)
 *  - Display: 8x8 WS2812B NeoPixel LED matrix (serpentine wiring)
 */

#include <Adafruit_NeoPixel.h>
#include <DFrobot_MSM261.h>
#include <arduinoFFT.h>

#define PIN_LED 12
#define NUMPIXELS 64
#define SAMPLE_RATE     44100                                                       //Hz
#define I2S_SCK_IO      2
#define I2S_WS_IO       15
#define I2S_DI_IO       4
#define DATA_BIT        16
#define MODE_PIN        -1                                                          //na stałe do GND, lewy kanał
#define SAMPLES        128                                                          //musi być potęga 2
#define SAMPLING_FREQUENCY 4000                                                     //Częstotliwość próbkowania

double vReal[SAMPLES];
double vImag[SAMPLES];
uint8_t i2sBuff[SAMPLES * 2];                                                       //2 bajty na próbkę

Adafruit_NeoPixel pixels(NUMPIXELS, PIN_LED, NEO_GRB + NEO_KHZ800);
DFRobot_Microphone microphone(I2S_SCK_IO, I2S_WS_IO, I2S_DI_IO);
ArduinoFFT<double> FFT(vReal, vImag, SAMPLES, SAMPLING_FREQUENCY);

int currentPixel = 0;
int volLevelRaw[8] = {0};                                                           //prequel
int volLevelDisplay[8] = {0};                                                       //sequel
const uint8_t bandBorders[9] = {2, 4, 6, 9, 13, 18, 25, 40, SAMPLES / 2};           //pasma częstotliwości

void fillMatrix() {
  pixels.clear();                                                                   //czyszczenie matrycy
  for(int y = 0; y < 8; y++) {
    for (int x = 0; x < volLevelDisplay[y]; x++){                                   //wyliczanie pixela
      if(y%2 == 0){
        currentPixel = y*8 + x;
      }
      else{
        currentPixel = (1+y)*8 - x - 1;
      }
      switch(y){                                                                    //podział koloru na kolumny
        case 0:
          pixels.setPixelColor(currentPixel, pixels.Color(0, 0, 255));
          break;
        case 1:
          pixels.setPixelColor(currentPixel, pixels.Color(0, 255, 0));
          break;
        case 2:
          pixels.setPixelColor(currentPixel, pixels.Color(255, 0, 0));
          break;
        case 3:
          pixels.setPixelColor(currentPixel, pixels.Color(0, 0, 255));
          break;
        case 4:
          pixels.setPixelColor(currentPixel, pixels.Color(0, 255, 0));
          break;
        case 5:
          pixels.setPixelColor(currentPixel, pixels.Color(255, 0, 0));
          break;
        case 6:
          pixels.setPixelColor(currentPixel, pixels.Color(0, 0, 255));
          break;
        case 7:
          pixels.setPixelColor(currentPixel, pixels.Color(0, 255, 0));
          break;
        default:
          pixels.setPixelColor(currentPixel, pixels.Color(0, 0, 0));
          break;
      }
    }
    pixels.show();                                                                   //pokazuje matrycę
  }
}

void getAudioData(){
  microphone.read((char*)i2sBuff, sizeof(i2sBuff));                                 //odczyt z mikrofonu

  FFT.windowing(FFT_WIN_TYP_HAMMING, FFT_FORWARD);                                  //obliczanie FFT
  FFT.compute(FFT_FORWARD);
  FFT.complexToMagnitude();

  for (int i = 0; i < SAMPLES; i++) {
    int16_t sample = i2sBuff[2 * i] | (i2sBuff[2 * i + 1] << 8);                    //odczyt vReal
    vReal[i] = (double)sample;
    vImag[i] = 0.0;
  }

  for (int i = 0; i < 8; i++) volLevelRaw[i] = 0;                                   //reset volLevelRaw

  for (int i = 2; i < SAMPLES / 2; i++) {                                           //podział wyniku FFT na 8 pasm częst.
    for (int band = 0; band < 8; band++) {
      if (i >= bandBorders[band] && i < bandBorders[band + 1]) {
        volLevelRaw[band] += (int)vReal[i];
        break;
      }
    }
  }

  for (int i = 0; i < 8; i++) {                                                     //ustawianie wysokości
    volLevelRaw[i] = map(volLevelRaw[i], 0, 4000, 0, 8);                            //czułość, zależy od głośności
    volLevelRaw[i] = constrain(volLevelRaw[i], 0, 8);                               //nie usuwać, bo zabaawnie się zrobi
  }
}

void setup() {
  pixels.begin();
  pixels.show();
  pixels.setBrightness(5);                                                          //LEDy

  Serial.begin(115200);
  pinMode(MODE_PIN,OUTPUT);
  digitalWrite(MODE_PIN,LOW);                                                       //mikrofon

  while (microphone.begin(SAMPLE_RATE, DATA_BIT) != 0) {
    Serial.println("I2S init failed");
    delay(100);
  }
  Serial.println("I2S init success");                                               //test mikrofonu
}

void loop() {
  getAudioData();
  for (int i = 0; i < 8; i++) {
    if (volLevelDisplay[i] < volLevelRaw[i]) {
      volLevelDisplay[i] = volLevelRaw[i];                                          //wzrastanie kolumn
    } else if (volLevelDisplay[i] > 0) {
      volLevelDisplay[i]--;                                                         //opadanie kolumn
    }
  }
  fillMatrix();
  delay(50);                                                                        //delay, najlepiej 50ms
}
