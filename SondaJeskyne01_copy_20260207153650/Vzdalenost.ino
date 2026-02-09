#include <NewPing.h>
#include "Konfigurace.h"

void rutinaVzdalenost() {
  // Klasický HC-SR04 / JSN-SR04T trigger puls
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duration = pulseIn(PIN_ECHO, HIGH, 30000); // timeout 30ms
  vysledekVzdalenost = duration * 0.034 / 2;
  
  if (vysledekVzdalenost > MAX_VZDALENOST || vysledekVzdalenost == 0) {
    vysledekVzdalenost = 0; // Chyba měření
  }
}



