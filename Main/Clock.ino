#include "Konfigurace.h"
#include <DS1302.h>

// Inicializace hodin podle pinů v Konfigurace.h
DS1302 rtc(PIN_RTC_RST, PIN_RTC_DAT, PIN_RTC_CLK);

/**
 * Rutina pro nastavení času. 
 * POZOR: Tuto funkci zavolejte v setup() jen JEDNOU pro nastavení, 
 * pak ji opět zakomentujte, jinak se čas nastaví při každém restartu.
 */
void nastavCasRTC() {
  rtc.halt(false);
  rtc.writeProtect(false);
  // Pozor: Tato knihovna nastavuje čas takto (sekundy, minuty, hodiny, den, měsíc, rok, den_v_týdnu)
  rtc.setTime(12, 03, 00); 
  rtc.setDate(13, 1, 2026); // 13. Leden 2026
  rtc.setDOW(1);            // Pondělí
  rtc.writeProtect(true);
}
/**
 * Rutina pro ověření funkčnosti hodin.
 
void overeniRTC() {
  Time t = rtc.getTime(); // Knihovna používá getTime místo time
  delay(1100);
  Time t2 = rtc.getTime();
  if (t.sec != t2.sec) { Serial.println(F("RTC OK")); }
  else { Serial.println(F("RTC ERROR")); }
}*/

