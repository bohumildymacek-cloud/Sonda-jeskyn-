#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <LowPower.h>
#include <DS1302.h>
#include <SoftwareSerial.h>
#include "Konfigurace.h"

// Globální proměnné
int measurementCount = 0;
String dataBuffer = "";
int vysledekVzdalenost = 0;
float teplotaVoda = 0.0;
float teplotaVzduch = 0.0;
int vysledekVodivost = 0;
float vysledekBaterie = 0.0;
volatile bool tlacitkoFlag = false;

DS1302 rtc(PIN_RTC_RST, PIN_RTC_DAT, PIN_RTC_CLK);

void ISR_tlacitko() {
  tlacitkoFlag = true;
}

void setup() {
  Serial.begin(9600);
  delay(1000); // Čas na stabilizaci měniče po zapnutí

  // 1. NEJDŘÍVE HODINY - ale jen základ
  rtc.halt(false);
  rtc.writeProtect(true);

  // 2. SILOVÉ ZAPNUTÍ SD KARTY
  pinMode(PIN_MOSFET_SD, OUTPUT);
  digitalWrite(PIN_MOSFET_SD, HIGH);
  delay(500); 

  // 3. INICIALIZACE SD
  pinMode(PIN_SD_CS, OUTPUT);
  if (SD.begin(PIN_SD_CS)) {
    Serial.println(F("SD karta: OK"));
  } else {
    Serial.println(F("SD karta: CHYBA"));
  }

  // 4. TEPRVE TEĎ TLACITKO A ZBYTEK
  pinMode(PIN_TLACITKO, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_TLACITKO), ISR_tlacitko, FALLING);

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

  // Měření
  provedKompletniMereni();
  
  measurementCount++;
  if (measurementCount >= 1) { //má být 19
    rutinaZapisSD();
    measurementCount = 0;
  }

  // Spánek (standardní interval bez odpojování pinů)
  usniNaInterval(1); //75 je 10 minut
}