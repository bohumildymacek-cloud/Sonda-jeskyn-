#include "Konfigurace.h"

// Funkce pro nastavení času - jen při oživení - prvním nastavení času
void nastavCas(int y, int m, int d, int hh, int mm, int ss) {
  rtc.setDOW(FRIDAY);        // Nastavit den v týdnu
  rtc.setTime(hh, mm, ss);     // Nastavit čas
  rtc.setDate(d, m, y);      // Nastavit datum
}

void rutinaHodiny() {
  Time t = rtc.getTime();
  Serial.print(rtc.getDateStr());
  Serial.print(" ");
  Serial.println(rtc.getTimeStr());
}

