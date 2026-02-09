#include <OneWire.h>
#include <DallasTemperature.h>
#include "Konfigurace.h"

// Inicializace čidel teploty na pinu definovaném v Konfigurace.h
OneWire oneWire(PIN_DS18B20);
DallasTemperature sensors(&oneWire);

void provedKompletniMereni() {
  // 1. Zapnutí napájení pro všechna čidla
  digitalWrite(PIN_MOSFET_SENSORS, HIGH);
  delay(200); // Čas na stabilizaci napětí pro ultrazvuk a čidla

  // 2. Samotná měření
  rutinaBaterie();
  rutinaTeplota();
  rutinaVzdalenost();
  rutinaVodivost();

  // 3. Sestavení řádku dat pro dataBuffer
  // Používáme String a oddělovače pro Excel (středník a čárka u desetinných čísel)
  Time t = rtc.getTime();
  
  // Pomocné proměnné pro rozklad float na celá čísla (obejití chyby %f)
  int tVodaCela = (int)teplotaVoda;
  int tVodaDesetina = (int)(abs(teplotaVoda - tVodaCela) * 10);
  int tVzduchCela = (int)teplotaVzduch;
  int tVzduchDesetina = (int)(abs(teplotaVzduch - tVzduchCela) * 10);
  int batCela = (int)vysledekBaterie;
  int batSetiny = (int)(abs(vysledekBaterie - batCela) * 100);

  // Sestavení finálního řádku
  dataBuffer += String(t.year) + "-" + String(t.mon) + "-" + String(t.date) + " " + String(t.hour) + ":" + String(t.min) + "; ";
  dataBuffer += String(vysledekVzdalenost) + "; ";
  dataBuffer += String(tVodaCela) + "," + String(tVodaDesetina) + "; ";
  dataBuffer += String(tVzduchCela) + "," + String(tVzduchDesetina) + "; ";
  dataBuffer += String(vysledekVodivost) + "; ";
  dataBuffer += String(batCela) + "," + (batSetiny < 10 ? "0" : "") + String(batSetiny) + "\n";

  // 4. Vypnutí napájení čidel (úspora)
  digitalWrite(PIN_MOSFET_SENSORS, LOW);
  
  // Výpis do PC pro kontrolu
  Serial.print(F("Mereny radek: "));
  Serial.println(dataBuffer);
}