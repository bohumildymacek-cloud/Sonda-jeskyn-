#include "Konfigurace.h"

void rutinaVodivost() {
  // Provede se okamzite cteni analogove hodnoty (0-1023)
  vysledekVodivost = analogRead(PIN_VODIVOST);
}


// nutno dodělat kalibraci
