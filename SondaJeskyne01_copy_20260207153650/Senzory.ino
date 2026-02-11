#include <OneWire.h>
#include <DallasTemperature.h>
#include "Konfigurace.h"
#include <DS1302.h>

#include <NewPing.h>
void rutinaTeplota();
void rutinaBaterie();
void rutinaVodivost();
void rutinaVzdalenost();
extern NewPing sonar; // Toto vyřeší chybu 'sonar'

// Inicializace čidel teploty na pinu definovaném v Konfigurace.h
OneWire oneWire(PIN_DS18B20);
DallasTemperature sensors(&oneWire);

String datum = ""; 

void provedKompletniMereni() {
  rutinaVzdalenost(); 
  rutinaTeplota();
  rutinaVodivost(); 
  rutinaBaterie(); 
  
  Time t = rtc.getTime(); // SESTAVENÍ ČASU
  //složíme jeden kompletní řádek do bufferu
  // Místo dataBuffer += String... použijeme toto:
  char radek[80]; // Pevný prostor pro jeden řádek
  // Pomocné výpočty pro teplotu (např. 24.5 -> 24 a 5)
  int tVodaCela = (int)teplotaVoda;
  int tVodaDesetina = (int)(abs(teplotaVoda - tVodaCela) * 10);
  int tVzduchCela = (int)teplotaVzduch;
  int tVzduchDesetina = (int)(abs(teplotaVzduch - tVzduchCela) * 10); 
  int batCela = (int)vysledekBaterie; // Pomocný výpočet pro baterii (např. 3.95 -> 3 a 95)
  int batSetiny = (int)(abs(vysledekBaterie - batCela) * 100);

  // Finální zápis do řádku pomocí celých čísel (%d)
  snprintf(radek, sizeof(radek), "%d-%d-%d %d:%d; %d; %d,%d; %d,%d; %d; %d,%02d\n", 
          t.year, t.mon, t.date, t.hour, t.min, 
          vysledekVzdalenost, 
          tVodaCela, tVodaDesetina, 
          tVzduchCela, tVzduchDesetina, 
          vysledekVodivost, 
          batCela, batSetiny);
    dataBuffer += radek; 
} 
