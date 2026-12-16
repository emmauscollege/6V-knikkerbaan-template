# Libraries

Deze map `src` hoort naast je .ino-bestand te staan:

```
knikkerbaan/
  knikkerbaan.ino
  src/
    DigitalDisplay/
    LCD/
    MP3Player/
    NeoPixel/
    Servo/
```

De Arduino IDE compileert alles in `src` automatisch mee. Je hoeft dus niets te installeren via de Library Manager.

| Map | Onderdeel | Aansluiten |
|---|---|---|
| DigitalDisplay | Grove 4-Digit Display (TM1637) | digitale poort, bijv. D4 |
| LCD | Grove LCD 16x2 (RGB) | I2C-poort |
| MP3Player | Grove MP3 v2.0 (WT2003S) of v3.0 (WT2605C) | digitale poort, bijv. D2 |
| NeoPixel | NeoPixel ledstrip of -ring | digitale poort, bijv. D6 |
| Servo | Grove 16-Channel Servo Driver (PCA9685) | I2C-poort |

## Includes

Zet bovenaan je sketch alleen de regels die je nodig hebt:

```cpp
#include <SoftwareSerial.h>
#include "src/DigitalDisplay/TM1637.h"
#include "src/LCD/rgb_lcd.h"
#include "src/MP3Player/WT2003S_Player.h"
#include "src/NeoPixel/Adafruit_NeoPixel.h"
#include "src/Servo/PCA9685.h"
```

## Objecten aanmaken

Onder de includes, buiten `setup()`:

```cpp
TM1637 display(4, 5);                    // CLK, DIO
rgb_lcd lcd;
SoftwareSerial mp3Serial(2, 3);          // RX, TX
WT2003S<SoftwareSerial> mp3;
Adafruit_NeoPixel strip(10, 6);          // aantal leds, pin
ServoDriver servo;
```

## setup()

```cpp
void setup() {
  Wire.begin();

  display.init();
  display.set(BRIGHT_TYPICAL);

  lcd.begin(16, 2);

  mp3Serial.begin(9600);
  mp3.init(mp3Serial);

  strip.begin();

  servo.init(0x7f);
}
```

## Veelgebruikte functies

7-segment display:

```cpp
display.displayNum(1234);
display.clearDisplay();
```

LCD:

```cpp
lcd.setCursor(0, 1);       // kolom, rij
lcd.print("Hallo");
lcd.setRGB(0, 0, 255);
lcd.clear();
```

MP3-speler (mp3-bestanden in de hoofdmap van de SD-kaart):

```cpp
mp3.volume(20);
mp3.playSDRootSong(1);
mp3.stop();
```

NeoPixel:

```cpp
strip.setPixelColor(0, strip.Color(255, 0, 0));
strip.setBrightness(50);
strip.show();               // pas na show() zie je de kleuren
```

Servo:

```cpp
servo.setAngle(1, 90);      // kanaal 1 t/m 16, hoek 0 t/m 180
```

## Let op

- MP3 v3.0: gebruik `#include "src/MP3Player/WT2605C_Player.h"` en `WT2605C<SoftwareSerial> mp3;`.
- Servo: de kanalen zijn genummerd van 1 tot en met 16, niet vanaf 0. Het I2C-adres van het Grove-bord is standaard `0x7f`.
- NeoPixel: dit is een oudere, kleine versie van de Adafruit-library. Functies als `clear()`, `fill()` en `ColorHSV()` bestaan hier niet.
