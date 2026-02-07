#include <SPI.h>
#include <SD.h>
#include "Konfigurace.h"

void rutinaZapisSD() {
  // Pokud kartu nenapájíte přes MOSFET, nechte zakomentováno
  digitalWrite(PIN_MOSFET_SD, HIGH);
  delay(500); 

  // PIN_SD_CS musí být 10!
  if (SD.begin(PIN_SD_CS)) {
    File file = SD.open("data.csv", FILE_WRITE);
    if (file) {
      file.print(dataBuffer);
      file.close();
      Serial.println(F("dataBuffer"));
      Serial.println(dataBuffer);
      Serial.println(F("SD: Zapis probehl v poradku."));
      dataBuffer = ""; 
    } else {
      Serial.println(F("SD: Chyba - soubor neslo otevrit."));
      // KLÍČOVÝ KROK: Vždy vyčistit buffer, aby nedošlo k přetečení RAM
      dataBuffer = ""; 
    }
  } else {
    //Serial.println(F("dataBuffer"));
    //Serial.println(dataBuffer);
    Serial.println(F("SD: Karta na pinu 10 nereaguje!"));
    // KLÍČOVÝ KROK: Vždy vyčistit buffer, aby nedošlo k přetečení RAM
    dataBuffer = ""; 
  }
  digitalWrite(PIN_MOSFET_SD, LOW);
}




