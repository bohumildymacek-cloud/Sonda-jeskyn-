#include <SPI.h>
#include <SD.h>
#include "Konfigurace.h"

void rutinaZapisSD() {
  dataBuffer ="A";
  // 1. Kontrola, zda máme vůbec co zapisovat
  if (dataBuffer.length() == 0) return;

  // 2. Otevření souboru (v režimu FILE_WRITE se automaticky nastaví na konec)
  File myFile = SD.open("data.csv", FILE_WRITE);
  
  if (myFile) {
    myFile.println(dataBuffer);
    myFile.close(); // ZÁSADNÍ: Musí se zavřít, aby se uvolnil buffer v RAM
    Serial.println(F("SD: Zapis uspesny."));
    dataBuffer = ""; // Vymazání bufferu po zápisu
  } else {
    Serial.println(F("SD: CHYBA OTEVRENI!"));
    // Pokud selže otevření, zkuste v dalším cyklu inicializaci znovu
  }
}

/*void rutinaZapisSD() {
  // Pokud kartu nenapájíte přes MOSFET, nechte zakomentováno
  dataBuffer = "A";
  digitalWrite(PIN_MOSFET_SD, HIGH);
  delay(500); 
  if (!SD.begin(PIN_SD_CS, SPI_HALF_SPEED)) { // Snížení rychlosti
    Serial.println(F("SD: Chyba i na polovicni rychlost"));
}

  // PIN_SD_CS musí být 10!
  if (SD.begin(PIN_SD_CS)) {
    File file = SD.open("data.csv", FILE_WRITE);
    if (file) {
      file.print(dataBuffer);
      file.close();
      //Serial.println(F("dataBuffer"));
      Serial.print(dataBuffer);
      //Serial.println(F("SD: Zapis probehl v poradku."));
      dataBuffer = ""; 
    } else {
      Serial.println(F("SD: Chyba - soubor neslo otevrit."));
      // KLÍČOVÝ KROK: Vždy vyčistit buffer, aby nedošlo k přetečení RAM
      dataBuffer = ""; 
    }
  } else {
    //Serial.println(F("dataBuffer"));
    Serial.print(dataBuffer);
    
    Serial.println(F("SD: Karta na pinu 10 nereaguje!"));
    // KLÍČOVÝ KROK: Vždy vyčistit buffer, aby nedošlo k přetečení RAM
    dataBuffer = ""; 
  }
  digitalWrite(PIN_MOSFET_SD, LOW);
}
*/

/*

void rutinaZapisSD() {
  sdKartaZaneprazdnena = true;
  
  // 1. Pokud byla karta vypnutá, zapneme ji (vy už ji máte přemostěnou, tak jen delay)
  digitalWrite(PIN_MOSFET_SD, HIGH);
  delay(100); 

  // 2. KLÍČOVÝ KROK: Re-inicializace před otevřením
  // Pokud už jednou běžela, SD.begin ji resetuje do správného módu
  if (!SD.begin(PIN_SD_CS)) {
    Serial.println(F("SD: Inicializace selhala, zkusim znovu..."));
    delay(100);
    if (!SD.begin(PIN_SD_CS)) {
      Serial.println(F("SD: Karta proste nereaguje."));
      sdKartaZaneprazdnena = false;
      return;
    }
  }

  // 3. Zápis
  File dataFile = SD.open("data.csv", FILE_WRITE);
  if (dataFile) {
    dataFile.println(dataBuffer);
    dataFile.flush(); // Vynutí fyzický zápis na disk
    dataFile.close();
    Serial.println(F("SD: Data ulozena."));
    dataBuffer = ""; 
    measurementCount = 0;
  } else {
    Serial.println(F("SD: Chyba otevreni data.csv"));
  }

  // 4. UKLIDIT SPI (Aby piny ve spánku neplavaly)
  // Toto je důležité, pokud voláte nastavPinyProSpanek()
  sdKartaZaneprazdnena = false;
}
*/