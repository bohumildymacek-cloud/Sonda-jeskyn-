#include "Konfigurace.h"

void rutinaVodivost() {
  int cteni = analogRead(PIN_VODIVOST);
  if (cteni <= 10 || cteni >= 1010) {
    vysledekVodivost = 0;
  } else {
    // Jednoduchý výpočet odporu a převod na uS/cm
    float odporVody = 10000.0 * (1023.0 / float(cteni) - 1.0);
    vysledekVodivost = (int)(1000000.0 / odporVody);
  }
}