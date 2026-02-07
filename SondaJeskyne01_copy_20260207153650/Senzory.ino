#include "Konfigurace.h"
#include <DS1302.h>

String datum = ""; 

void provedKompletniMereni() {
   
  // Vytvoříme řádek: Čas, Vzdálenost, Koncový znak nového řádku \n
  Time t = rtc.getTime();

  // Zapnutí napájení
  digitalWrite(PIN_MOSFET_SENSORS, HIGH);
  delay(150); // Ustálení napájení

  // Volání separátních souborů
  
  rutinaVzdalenost(); 
  rutinaTeplota();
  rutinaVodivost();
  rutinaBaterie();
  
  // shození napájení
  digitalWrite(PIN_MOSFET_SENSORS, LOW);

  //složíme jeden kompletní řádek do bufferu
  // Místo dataBuffer += String... použijeme toto:
  char radek[80]; // Pevný prostor pro jeden řádek
  // Pomocné výpočty pro teplotu (např. 24.5 -> 24 a 5)
int tVodaCela = (int)teplotaVoda;
int tVodaDesetina = (int)(abs(teplotaVoda - tVodaCela) * 10);

int tVzduchCela = (int)teplotaVzduch;
int tVzduchDesetina = (int)(abs(teplotaVzduch - tVzduchCela) * 10);

// Pomocný výpočet pro baterii (např. 3.95 -> 3 a 95)
int batCela = (int)vysledekBaterie;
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
  
  /*
  //Vizualizace změřených dat
  datum =  String("\n") + t.year + "-" + t.mon + "-" + t.date + " " + t.hour + ":" + t.min + "; ";
  Serial.print(F("Datum:\t\tVzd:\tT voda:\tT vzduch:\tvodivost:\tbaterie:\n"));
  Serial.print(datum); 
  Serial.print(vysledekVzdalenost); // Proměnná do F() nepatří
  Serial.print("\t");    // tabulátor
  Serial.print(teplotaVoda);
  Serial.print("\t");    // tabulátor
  Serial.print("\t");    // tabulátor
  Serial.print(teplotaVzduch);
  Serial.print("\t");    // tabulátor
  Serial.print("\t");    // tabulátor 
  Serial.print(vysledekVodivost);
  Serial.print("\t");    // tabulátor
  Serial.print("\t");    // tabulátor
  Serial.print(vysledekBaterie);
  */
}