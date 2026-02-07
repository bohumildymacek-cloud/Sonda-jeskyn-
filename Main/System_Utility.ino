#include "Konfigurace.h"
#include <LowPower.h>

/**
 * Funkce pro hluboký spánek na delší časový interval.
 * Jeden cyklus trvá cca 8 sekund.
 * Příklad: usniNaInterval(75) = cca 600 sekund = 10 minut.
 */
void usniNaInterval(int cykly) {
  
  // Před spánkem vypneme vše, co by mohlo odebírat proud
  digitalWrite(PIN_MOSFET_SENSORS, LOW);
  digitalWrite(PIN_MOSFET_BlueT, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);

  // Pro jistotu vyprázdníme Serial buffer, aby nedošlo k chybám v komunikaci po probuzení
  Serial.flush();

  for (int i = 0; i < cykly; i++) {
    // Režim PowerDown vypne vše kromě Watchdog časovače
    // ADC_OFF vypne analogový převodník, BOD_OFF vypne detekci hnědnutí (šetří uA)
    LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);
  }
} 

// Přesunutá funkce
void systemovyStop() {
  Serial.println(F("KRITICKY NIZKA BATERIE! VYPINAM."));
  digitalWrite(PIN_MOSFET_SENSORS, LOW);
  digitalWrite(PIN_MOSFET_BlueT, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);
  
  // Zde přidáte případně odpojení všech ostatních pinů na INPUT
  // ...
  
  while(true) { // Nekonečná smyčka spánku do výměny baterie
    LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);
  }
}