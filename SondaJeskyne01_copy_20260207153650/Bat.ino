#include "Konfigurace.h"

void rutinaBaterie() {
  int cteni = analogRead(PIN_BAT_METER);
  // Přepočet: ADC * (3.3V / 1024) * koeficient děliče (2.0 pro 10k/10k)
  vysledekBaterie = (cteni * 3.3 / 1024.0) * 2.0;
}