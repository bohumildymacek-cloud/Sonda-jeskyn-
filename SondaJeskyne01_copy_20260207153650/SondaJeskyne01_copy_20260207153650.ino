#include "Konfigurace.h"
#include <LowPower.h>
#include <EEPROM.h>

#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <DS1302.h>
#include <SoftwareSerial.h>


// Globální proměnné
int measurementCount = 0;
String dataBuffer = "";
int vysledekVzdalenost = 0;
float teplotaVoda = 0.0;
float teplotaVzduch = 0.0;
int vysledekVodivost = 0;
float vysledekBaterie = 0.0;
volatile bool tlacitkoFlag = false; // volatile je nutné, aby proměnná fungovala uvnitř přerušení v reálném čase

DS1302 rtc(PIN_RTC_RST, PIN_RTC_DAT, PIN_RTC_CLK); // Tady se fyzicky vytvoří odkaz na hodiny
const int MAX_DIST = 450;

void ISR_tlacitko() { // Tato mini-funkce se spustí bleskově při stisku, i kdyby procesor spal
  tlacitkoFlag = true;
}

void setup() {
  Serial.begin(9600);
  delay(1000);

  inicializaceSystemu();
  // Nastavení přerušení: pin 2, funkce, detekce pádu na LOW (stisk)
  attachInterrupt(digitalPinToInterrupt(PIN_TLACITKO), ISR_tlacitko, FALLING);
  //nastavCasRTC(); //jen jednou při zapnutí hodin či výměně baterie v hodinách

  // Konfigurace pinu pro MOSFET
 // pinMode(PIN_MOSFET_SENSORS, OUTPUT);
  
  /*/ NEJDŘÍVE HODINY - ale jen základ
  rtc.halt(false);
  rtc.writeProtect(true);

  // SILOVÉ ZAPNUTÍ SD KARTY
  pinMode(PIN_MOSFET_SD, OUTPUT);
  digitalWrite(PIN_MOSFET_SD, HIGH);
  delay(500); 

  // INICIALIZACE SD
  pinMode(PIN_SD_CS, OUTPUT);
  if (SD.begin(PIN_SD_CS)) {
    Serial.println(F("SD karta: OK"));
  } else {
    Serial.println(F("SD karta: CHYBA"));
  }

  // TEPRVE TEĎ TLACITKO A ZBYTEK
  pinMode(PIN_TLACITKO, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_TLACITKO), ISR_tlacitko, FALLING);
  */
  Serial.println(F("Hardware inicializovan."));
  // Zde vypíšeme čas až jako úplně poslední věc
  Serial.println(rtc.getDateStr());
}

void loop() {
  // Pokud bylo stisknuto tlačítko, jdi do Bluetooth režimu
  if (tlacitkoFlag) {
    tlacitkoFlag = false;
    rutinaBlueT();
  }

  digitalWrite(PIN_MOSFET_SENSORS, HIGH); 
  delay(200); 
  provedKompletniMereni(); 
  digitalWrite(PIN_MOSFET_SENSORS, LOW);
  delay(200);

  measurementCount++;
  if (measurementCount >= 1) { //má být 10
    rutinaZapisSD();
    measurementCount = 0;
  }
 
  // Spánek (standardní interval bez odpojování pinů)
  usniNaInterval(1); //75 je 10 minut
}