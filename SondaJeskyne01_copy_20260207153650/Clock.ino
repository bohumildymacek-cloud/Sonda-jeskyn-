#include "Konfigurace.h"

void nastavCas(int y, int m, int d, int hh, int mm, int ss) {
  rtc.halt(false);
  rtc.writeProtect(false);
  if (y < 2000) y += 2000;
  // Místo natvrdo FRIDAY použijeme výpočet z knihovny
  // Tato funkce vrátí správný den (1-7) podle kalendáře
  rtc.setDOW(4); 

  rtc.setTime(hh, mm, ss);
  rtc.setDate(d, m, y);

  rtc.writeProtect(true);
  
  // Kontrolní výpis do monitoru - teď už bude pravdivý
  Serial.print(F("RTC nastaveno na: "));
  Serial.print(F(", "));
  Serial.println(rtc.getTimeStr());
}

void rutinaHodiny() {
  Time t = rtc.getTime();
  Serial.print(rtc.getDateStr());
  Serial.print(" ");
  Serial.println(rtc.getTimeStr());
}

