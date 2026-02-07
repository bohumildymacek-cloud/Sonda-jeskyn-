#include "Konfigurace.h"

// Tato funkce změří vnitřní referenci Arduina a vrátí skutečné napětí VCC
float zmerSkutecneVCC() {
  // Pro procesory ATmega328P (Arduino Nano)
  #if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__)
    long result;
    // Měření vnitřního 1.1V proti VCC
    ADMUX = _BV(REFS0) | _BV(MUX3) | _BV(MUX2) | _BV(MUX1);
    delay(2); // Ustálení napětí
    ADCSRA |= _BV(ADSC); // Start převodu
    while (bit_is_set(ADCSRA, ADSC)); // Čekání na konec
    result = ADCL;
    result |= ADCH << 8;
    result = 1125300L / result; // Výpočet VCC v mV
    return result / 1000.0;     // Vrátí napětí ve Voltech (např. 3.29)
  #endif
  return 3.3; // Pokud selže, vrátí default
}

/*Jak kalibraci použít?
V rutině rutinaBaterie() pak v budoucnu nahradíte pevné číslo 3.3 touto funkcí:
vysledekBaterie = (raw * zmerSkutecneVCC() / 1024.0) * 2.0;
Tím dosáhnete toho, že i když se baterie bude vybíjet a napětí step-downu mírně poklesne, měření zůstane přesné.
Doporučení: Pro začátek ladění stačí ty rutiny, co jsem poslal minule. Kalibraci řešte, až uvidíte v Serial Monitoru první reálná čísla. Dokumentace k vnitřní referenci napětí vysvětluje, jak tato technika funguje.
*/