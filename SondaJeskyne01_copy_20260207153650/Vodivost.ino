#include "Konfigurace.h"

const float SLOPE = 1.0452;     // Hodnota "a" z regrese - sklon křivky
const float INTERCEPT = -5.21;  // Hodnota "b" z regrese (očištění od odporu drátů) - sklon křivky

void rutinaVodivost() {
  int cteni = analogRead(PIN_VODIVOST);
  if (cteni <= 0 || cteni >= 1023) { vysledekVodivost = 0; return; }

  // 1. Základní výpočet odporu a surové vodivosti
  float odporVody = 10000.0 * (float(cteni) / (1023.0 - float(cteni)));
  float vodivostRaw = 1000000.0 / odporVody;

  // 2. Teplotní kompenzace na 25 °C (alfa 2% na stupeň)
  float vodivostKorigovana = vodivostRaw / (1.0 + 0.02 * (teplotaVoda - 25.0));

  // 3. DVOUBODOVÁ KALIBRACE (Lineární regrese)
  // Tyto hodnoty nahradíte těmi, které vypočítáte ze svých vzorků:
  float slope = 1.08;      // "a" - sklon křivky
  float intercept = -12.5; // "b" 

  vysledekVodivost = (int)((vodivostKorigovana * SLOPE) + INTERCEPT);
  
  if (vysledekVodivost < 0) vysledekVodivost = 0;
}