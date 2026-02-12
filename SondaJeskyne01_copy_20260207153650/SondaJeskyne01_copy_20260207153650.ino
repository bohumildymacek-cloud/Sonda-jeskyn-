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
  inicializaceSystemu(); // Tady se nastaví piny a SD.begin
  
  // LOGOVÁNÍ RESTARTU
  digitalWrite(PIN_MOSFET_SD, HIGH);
  delay(1000); 
  if (SD.begin(PIN_SD_CS)) {
    File logFile = SD.open("bootlog.txt", FILE_WRITE);
    if (logFile) {
      logFile.println(F("--- HARDWAROVY RESTART SYSTEMU ---"));
      logFile.print(F("Cas: "));
      logFile.print(rtc.getDateStr()); logFile.print(F(" "));
      logFile.println(rtc.getTimeStr());
      logFile.close();
    }
  }
  digitalWrite(PIN_MOSFET_SD, LOW);

// AKTIVACE TLAČÍTKA - Zásadní pro probuzení k Bluetooth
  pinMode(PIN_TLACITKO, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_TLACITKO), ISR_tlacitko, FALLING);
  nastavCas(2026,2,12,17,50,0);
  Serial.println(F("Sonda pripravena k provozu."));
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
  usniNaInterval(3); //75 je 10 minut
}