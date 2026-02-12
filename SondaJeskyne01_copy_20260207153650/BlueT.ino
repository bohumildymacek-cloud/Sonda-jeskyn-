#include <SoftwareSerial.h>
#include <EEPROM.h>
#include <SPI.h>  // <--- Přidejte ji zpět sem
#include <SD.h>
#include "Konfigurace.h"

SoftwareSerial btSerial(PIN_BlueT_RX, PIN_BlueT_TX);

void rutinaBlueT() {
  // Logování startu BT (Důkaz, že se spustil)
  digitalWrite(PIN_MOSFET_SD, HIGH);
  delay(500);
  if (SD.begin(PIN_SD_CS)) {
    File logFile = SD.open("bootlog.txt", FILE_WRITE);
    if (logFile) {
      logFile.print(F("BT START: ")); logFile.println(rtc.getTimeStr());
      logFile.close();
    }
  }

  digitalWrite(PIN_MOSFET_BlueT, HIGH);
  delay(1500); 
  btSerial.begin(9600);
  
  // Vyčištění linky po zapnutí
  delay(500);
  while(btSerial.available() > 0) { btSerial.read(); }

  char volba = ' ';
  unsigned long startCekani = millis();
  
  btSerial.println(F("\n--- BlueT ONLINE ---"));
  btSerial.println(F("Povol: 'S' (Start), 'A' (Vse), 'X' (Smazat), 'L' (Log), 'T' (Time)"));
  while(btSerial.available()) { btSerial.read(); }

  // SMYČKA: Reaguje POUZE na definované znaky (max. 15 s)
  while (millis() - startCekani < 15000) { 
    if (btSerial.available()) {
      char c = btSerial.read();
      // PŘÍSNÝ FILTR
      if (c == 'S' || c == 's' || c == 'A' || c == 'a' || c == 'X' || c == 'D'|| c == 'T' || c == 'L') {
        volba = c;
        break; 
      }
    }
    if (millis() % 2000 < 50) { btSerial.print(F(".")); delay(50); }
  }

  // Pokud nic nepřišlo, vypni se (bez odesílání dat), abychom šetřili baterii
  if (volba == ' ') {
    btSerial.println(F("\nTimeout - zadny povel. Vypinam."));
  } 
  else if (volba == 'X' || volba == 'x') { //kód pro smazání SD karty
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

  else if (volba == 'T') { 
    btSerial.println(F("\nZadej: YYMMDD HHmm (napr. 260212 1730)"));
    
    unsigned long startPotvrzeni = millis();
    String nactenyText = "";
    bool prislaData = false;

    // Čekáme 60 sekund, než uživatel začne psát
    while(millis() - startPotvrzeni < 60000) {
      if (btSerial.available()) {
        delay(200); // Necháme doletět celý zbytek řádku
        nactenyText = btSerial.readStringUntil('\n'); 
        nactenyText.trim();
        Serial.println(nactenyText.c_str());

        // VOLÁNÍ TVÉ TESTOVACÍ FUNKCE (s opravou typu na .c_str())
        if (jeValidniDatumCas(nactenyText.c_str())) {
          prislaData = true;
          break; 
        } else {
          btSerial.println(F("Chybny format! Zkus znovu (YYMMDD HHmm):"));
          // Vyčistíme případné zbytky v bufferu pro nový pokus
          while(btSerial.available()) btSerial.read();
        }
      }
      if (millis() % 5000 < 50) { btSerial.print(F("?")); delay(50); }
    }

    if (prislaData) {
      int r, m, d, hod, min;
      if (sscanf(nactenyText.c_str(), "%2d%2d%2d %2d%2d", &r, &m, &d, &hod, &min) == 5) {
        int plnyRok = 2000 + r; 
        nastavCas(plnyRok, m, d, hod, min, 0);
        btSerial.print(F("RTC Aktualizovano: "));
        btSerial.println(rtc.getTimeStr());
      }
    } else {
      btSerial.println(F("\nCas vyprsel nebo zruseno."));
    }
  }
 
  else if (volba == 'L') { // výpis logu
    File dataFile = SD.open("bootlog.txt", FILE_READ);
    if (dataFile) {
      btSerial.println(F("--- START LOGU ---"));
       
      uint8_t buffer[32]; // Vytvoříme malý buffer (zásobník) pro rychlejší přenos
      while (dataFile.available()) {
        int n = dataFile.read(buffer, sizeof(buffer)); // Přečte až 32 bajtů najednou
        btSerial.write(buffer, n);                     // Pošle je naráz do BT
        // Krátká pauza, aby BT modul stíhal vyprazdňovat svůj vnitřní buffer
        delay(5); 
      }
      dataFile.close(); // DŮLEŽITÉ: Vždy soubor zavřít!
      btSerial.println(F("\n--- KONEC LOGU ---"));
    } else {
      btSerial.println(F("Chyba: bootlog.txt nenalezen."));
    }
  }

    else if (volba == 'D') { 
    // 1. VYČIŠTĚNÍ BUFFERU - smaže zapomenuté znaky (např. konce řádků)
    while(btSerial.available()) { btSerial.read(); }

    btSerial.println(F("\nPOTVRZENI: Posli velke 'D' pro smazani logu (limit 5s)."));
    
    unsigned long startPotvrzeni = millis();
    bool potvrzeno = false;
    
    while(millis() - startPotvrzeni < 5000) {
      if (btSerial.available()) {
        char c = btSerial.read();
        if (c == 'D') { 
          potvrzeno = true; 
          break; 
        }
      }
    }

    if (potvrzeno) {
      if (SD.exists("bootlog.txt")) {
        SD.remove("bootlog.txt");
        btSerial.println(F("SOUBOR SMAZAN.")); // Zpětná vazba pro telefon
      } else {
        btSerial.println(F("SOUBOR NENALEZEN."));
      }
    } else {
      btSerial.println(F("Cas vyprsel - smazani ZAMITNUTO."));
    }
  }

  else { //kód pro přenos dat - S nebo A)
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
        uint8_t buffer[32]; // Vytvoříme malý buffer (zásobník) pro rychlejší přenos
        int n = dataFile.read(buffer, sizeof(buffer)); // Přečte až 32 bajtů najednou
        btSerial.write(buffer, n);                     // Pošle je naráz do BT
        // Krátká pauza, aby BT modul stíhal vyprazdňovat svůj vnitřní buffer
        delay(5); 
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

  // Logování konce BT
  File logFile = SD.open("bootlog.txt", FILE_WRITE);
  if (logFile) {
    logFile.print(F("BT STOP : ")); logFile.println(rtc.getTimeStr());
    logFile.close();
  }

  digitalWrite(PIN_MOSFET_BlueT, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);
}
