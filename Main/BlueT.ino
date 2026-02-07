#include <SoftwareSerial.h>
#include <SPI.h>
#include <SD.h>
#include "Konfigurace.h"

SoftwareSerial btSerial(PIN_BlueT_RX, PIN_BlueT_TX);

void rutinaBlueT() {
  Serial.println(F("BlueT: Aktivace prenosu souboru..."));
  digitalWrite(PIN_MOSFET_BlueT, HIGH);
  
  // Pokud SD kartu take vypinate MOSFETem, musite ji zde zapnout
  digitalWrite(PIN_MOSFET_SD, HIGH);
  delay(1200); 

  btSerial.begin(9600); 
  
  // 1. Inicializace SD karty (nutne pro pristup k souborum)
  if (!SD.begin(PIN_SD_CS)) {
    btSerial.println(F("Chyba: SD karta nenalezena!"));
  } else {
    btSerial.println(F("--- START PRENOSU SOUBORU data.csv ---"));
    
    // 2. Otevreni souboru pro cteni
    File dataFile = SD.open("data.csv");
    
    if (dataFile) {
      // 3. Cteni souboru bajt po bajtu a posilani do BT
      while (dataFile.available()) {
        btSerial.write(dataFile.read());
        
        // Malá pauza, aby SoftwareSerial a mobil stihali (cca 1-2 ms)
        delay(1); 
      }
      dataFile.close();
      btSerial.println(F("\n--- KONEC PRENOSU ---"));
    } else {
      btSerial.println(F("Chyba: Soubor data.csv neexistuje."));
    }
  }

  // Cas pro mobil na dobehnuti prijimani dat
  delay(5000); 

  digitalWrite(PIN_MOSFET_BlueT, LOW);
  // Pokud chcete setrit baterii, vypnete i SD
  digitalWrite(PIN_MOSFET_SD, LOW); 
  
  Serial.println(F("BlueT: Prenos dokoncen, vypnuto."));
}