#include <SoftwareSerial.h>
#include <EEPROM.h>
#include <SPI.h>  // <--- Přidejte ji zpět sem
#include <SD.h>
#include "Konfigurace.h"

SoftwareSerial btSerial(PIN_BlueT_RX, PIN_BlueT_TX);

void rutinaBlueT() {
  digitalWrite(PIN_MOSFET_BlueT, HIGH);
  digitalWrite(PIN_MOSFET_SD, HIGH); 
  delay(2000); 

  btSerial.begin(9600);
  while(btSerial.available() > 0) { btSerial.read(); }

  char volba = ' ';
  unsigned long startCekani = millis();
  
  btSerial.println(F("--- BlueT ONLINE ---"));
  btSerial.println(F("Posli: 'S' (Start), 'A' (Vse), 'X' (Smazat)"));

  // Smyčka čekání: Ukončí se při jakémkoliv znaku nebo po 15 sekundách
  while (millis() - startCekani < 15000) { 
    if (btSerial.available()) {
      volba = btSerial.read();
      break; // OKAMŽITÝ START po přijetí jakéhokoliv znaku
    }
    
    // Každou vteřinu jen "ťukneme" do terminálu, aby uživatel věděl, že sonda žije
    if (millis() % 1000 < 50) {
      btSerial.print(F(".")); 
      delay(50);
    }
  }

  // Inicializace SD karty
  if (!SD.begin(PIN_SD_CS)) {
    btSerial.println(F("\nCHYBA: SD karta KO!"));
    digitalWrite(PIN_MOSFET_BlueT, LOW);
    digitalWrite(PIN_MOSFET_SD, LOW);
    return;
  }

  // --- LOGIKA POVOLŮ ---
  if (volba == 'X' || volba == 'x') {
    btSerial.println(F("\nPOTVRZENI: Posli 'X' znovu pro smazani!"));
    unsigned long startPotvrzeni = millis();
    bool potvrzeno = false;
    while(millis() - startPotvrzeni < 5000) {
      if (btSerial.available()) {
        char c = btSerial.read();
        if (c == 'X' || c == 'x') { potvrzeno = true; break; }
      }
    }
    if (potvrzeno) {
      SD.remove("data.csv");
      EEPROM.put(EEPROM_ADRESA, (unsigned long)0);
      btSerial.println(F("SMAZANO!"));
    } else {
      btSerial.println(F("Zamitnuto."));
    }
  } 
  else {
    // Start přenosu (buď všeho 'A', nebo novinek 'S' / timeout)
    File dataFile = SD.open("data.csv", FILE_READ);
    if (dataFile) {
      unsigned long pozice;
      EEPROM.get(EEPROM_ADRESA, pozice);

      // Pokud byla volba 'A', pošli vše. Pokud 'S' nebo nic, pošli od pozice.
      if (volba == 'A' || volba == 'a' || pozice > dataFile.size()) {
        pozice = 0;
      }

      dataFile.seek(pozice);
      btSerial.print(F("\nPosilam od: ")); btSerial.println(pozice);

      while (dataFile.available()) {
        btSerial.write(dataFile.read());
        delay(2); 
      }
      
      unsigned long novaPozice = dataFile.size();
      dataFile.close();

      if (volba != 'A' && volba != 'a') {
        EEPROM.put(EEPROM_ADRESA, novaPozice);
        btSerial.println(F("\nPozice ulozena."));
      }
    } else {
      btSerial.println(F("\nSoubor neexistuje."));
    }
  }

  btSerial.println(F("HOTOVO. Vypinam..."));
  delay(2000); 
  digitalWrite(PIN_MOSFET_BlueT, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);
}

/*#include <SoftwareSerial.h>
#include <EEPROM.h>

//SoftwareSerial btSerial(PIN_BlueT_RX, PIN_BlueT_TX); odremuj

void rutinaBlueT() {
  
  digitalWrite(PIN_MOSFET_BlueT, HIGH);
  digitalWrite(PIN_MOSFET_SD, HIGH); 
  delay(1500); 

  btSerial.begin(9600);
  while(btSerial.available() > 0) { btSerial.read(); }

  btSerial.println(F("--- BlueT ONLINE ---"));
  btSerial.println(F("Posli: 'S' (Start), 'A' (Vse), 'X' (Smazat)"));

  char volba = ' ';
  unsigned long startCekani = millis();
  
  // Čekání na povel (max 15s) s tečkováním
  while (millis() - startCekani < 15000) { 
    if (btSerial.available()) {
      volba = btSerial.read();
      break; 
    }
    if (millis() % 1000 < 50) {
      btSerial.print(F(".")); 
      delay(50);
    }
  }

  if (!SD.begin(PIN_SD_CS)) {
    btSerial.println(F("\nCHYBA: SD karta KO!"));
  } 
  else if (volba == 'X' || volba == 'x') {
    // --- DVOUSTUPŇOVÉ MAZÁNÍ ---
    btSerial.println(F("\nPOTVRZENI: Posli 'X' znovu pro smazani!"));
    unsigned long startPotvrzeni = millis();
    bool potvrzeno = false;
    while(millis() - startPotvrzeni < 5000) {
      if (btSerial.available()) {
        char c = btSerial.read();
        if (c == 'X' || c == 'x') { potvrzeno = true; break; }
      }
    }
    if (potvrzeno) {
      SD.remove("data.csv");
      unsigned long nulovaPozice = 0;
      EEPROM.put(EEPROM_ADRESA, nulovaPozice);
      btSerial.println(F("SMAZANO!"));
    } else {
      btSerial.println(F("Zamitnuto."));
    }
  } 
  else {
    // --- PŘENOS DAT (Standard 'S' nebo vše 'A') ---
    File dataFile = SD.open("data.csv", FILE_READ);
    if (dataFile) {
      unsigned long pozice;
      EEPROM.get(EEPROM_ADRESA, pozice);

      if (volba == 'A' || volba == 'a' || pozice > dataFile.size()) {
        pozice = 0;
      }

      dataFile.seek(pozice);
      btSerial.print(F("\nPosilam od: ")); btSerial.println(pozice);

      while (dataFile.available()) {
        btSerial.write(dataFile.read());
        delay(2); 
      }
      
      unsigned long novaPozice = dataFile.size();
      dataFile.close();

      if (volba != 'A' && volba != 'a') {
        EEPROM.put(EEPROM_ADRESA, novaPozice);
        btSerial.println(F("\nPozice ulozena."));
      }
    } else {
      btSerial.println(F("\nSoubor neexistuje."));
    }
  }

  btSerial.println(F("HOTOVO. Vypinam..."));
  delay(2000); 
  digitalWrite(PIN_MOSFET_BlueT, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);
}
*/