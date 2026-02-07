 // Teploměry DS18B20 fungují na sběrnici OneWire. Oba se připojí na jeden stejný pin (např. D8) a rozlišují se podle svých unikátních adres. Zapojení: VCC všech čidel \(\rightarrow \) 3.3V (napájeno z MOSFETu čidel).GND všech čidel \(\rightarrow \) GND.Data obou čidel \(\rightarrow \) Pin D8.Kritické: Mezi Data (D8) a VCC (3.3V) dejte rezistor 4k7 (nebo 10k). Kód do nové záložky Teplota.ino:Pro oživení budete potřebovat knihovny OneWire a DallasTemperature (nainstalujte v Library Manageru). cpp#include <OneWire.h>
#include <DallasTemperature.h>
#include "Konfigurace.h"

OneWire oneWire(PIN_DS18B20); // Pin 8
DallasTemperature sensors(&oneWire);

void rutinaTeplota() {
  sensors.begin();
  sensors.requestTemperatures(); // Příkaz k měření
  
  // Čtení podle indexu (0 je první čidlo, 1 je druhé čidlo na drátu)
  teplotaVoda = sensors.getTempCByIndex(0);
  teplotaVzduch = sensors.getTempCByIndex(1);

  // Ochrana proti nesmyslným hodnotám (-127 znamená chybu zapojení)
  if (teplotaVoda < -50) teplotaVoda = 0;
  if (teplotaVzduch < -50) teplotaVzduch = 0;
}

