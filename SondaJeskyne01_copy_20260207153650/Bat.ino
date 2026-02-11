#include "Konfigurace.h"

void rutinaBaterie() {
  analogRead(PIN_BAT_METER); //"Slepé" čtení pro vybití ADC kondenzátoru
  delay(5);
  
  long soucet = 0;
  for(int i = 0; i < 5; i++) {
    soucet += analogRead(PIN_BAT_METER); // 5 vzorků pro stabilitu
    delay(2);
  }
  float raw = soucet / 5.0;
  vysledekBaterie = (raw * 3.3 / 1024.0) * 2.0;

  // KONTROLA BATERIE (Kritická ochrana)
  if (vysledekBaterie < 3.2) { // Pokud je baterie pod 3.2V, vše zastav a spi
    systemovyStop(); 
  }
}