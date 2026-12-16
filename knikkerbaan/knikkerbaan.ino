#include <SoftwareSerial.h>
#include "src/DigitalDisplay/TM1637.h"
#include "src/LCD/rgb_lcd.h"
#include "src/MP3Player/WT2003S_Player.h"
#include "src/NeoPixel/Adafruit_NeoPixel.h"
#include "src/Servo/PCA9685.h"

// globale variabelen
int geteldeKnikkers = 0;
unsigned long huidigeTijd = 0;
unsigned long laatsteSerialPrintTijd = 0;

// toestand(en)
const int TOESTAND_SERIAL_PRINT_NU = 1;
const int TOESTAND_SERIAL_PRINT_WACHT = 0;
int toestandSerial = TOESTAND_SERIAL_PRINT_WACHT;


// constanten voor pinnen
const int TELLERPIN = 3;

// overige constanten
const int SERIAL_PRINT_INTERVAL = 1000;

// servodriver stuurt de servo's aan (I2C-poort)
ServoDriver servodriver;

// LCD-scherm (I2C-poort)
rgb_lcd lcd;

/*
  Gebruik je een van de onderdelen hieronder?
  Haal dan de // weg bij het object en bij de regels in setup().
*/

// 7-segment display op poort D5
// TM1637 display(5, 6);

// NeoPixel op poort D7: aantal leds, pin
// Adafruit_NeoPixel strip(10, 7);

// MP3-speler op poort D8
// SoftwareSerial mp3Serial(8, 9);
// WT2003S<SoftwareSerial> mp3;

void setup() {
  // maak servodriver klaar voor gebruik
  Wire.begin();
  servodriver.init(0x7f);

  // LCD-scherm
  // lcd.begin(16, 2);

  // 7-segment display
  // display.init();
  // display.set(BRIGHT_TYPICAL);

  // NeoPixel
  // strip.begin();

  // MP3-speler
  // mp3Serial.begin(9600);
  // mp3.init(mp3Serial);

  // initieer seriële poort voor berichtjes
  Serial.begin(9600);

  // stel de digitale pin voor de teller in als input
  pinMode(TELLERPIN, INPUT);
}

void loop() {
  // lees sensoren uit
  huidigeTijd = millis();

  // verander toestanden op basis van sensoren
  if (huidigeTijd - laatsteSerialPrintTijd > SERIAL_PRINT_INTERVAL) {
    toestandSerial = TOESTAND_SERIAL_PRINT_NU;
    laatsteSerialPrintTijd = millis();
  }

  // pas actuatoren aan
  if (toestandSerial == TOESTAND_SERIAL_PRINT_NU) {
    Serial.print("getelde knikkers: ");
    Serial.println(geteldeKnikkers);
  }

  // verander toestand indien een actuator maar eenmalig iets moet doen
  if (toestandSerial == TOESTAND_SERIAL_PRINT_NU) {
    toestandSerial = TOESTAND_SERIAL_PRINT_WACHT;
  }
}