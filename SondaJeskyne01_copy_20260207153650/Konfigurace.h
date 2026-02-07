// Konfigurace.h - Všechny piny a konstanty na jednom místě
#ifndef KONFIGURACE_H
#define KONFIGURACE_H

// --- DIGITÁLNÍ PINY ---
#define PIN_TLACITKO           2
#define PIN_BlueT_RX           3
#define PIN_BlueT_TX           4
#define PIN_MOSFET_SENSORS     5     // Spínání napájení pro Ultrazvuk a Teploměry
#define PIN_TRIG               6     // Ultrazvuk Trig
#define PIN_ECHO               7     // Ultrazvuk Echo
#define PIN_DS18B20            8     // 1-Wire sběrnice
#define PIN_MOSFET_SD          9     // Gate pro SD kartu
#define PIN_SD_CS             10     // Chip Select pro SD kartu
// D11, D12, D13 jsou automaticky obsazeny SD kartou (SPI)

// --- ANALOGOVÉ PINY ---
#define PIN_RTC_RST           14     // RTC hodiny RST
#define PIN_RTC_DAT           15     // RTC hodiny DAT
#define PIN_RTC_CLK           16     // RTC hodiny CLK
#define PIN_MOSFET_BlueT      A3     // gate Spínání napájení pro BlueT modul
#define PIN_VODIVOST          A6     // Měření vodivosti
#define PIN_BAT_METER         A7     // Měření napětí baterie (dělič 10k/10k)
  

// --- NASTAVENÍ SENZORŮ ---
#define MAX_VZDALENOST       450     // Maximální vzdálenost v cm pro Ultrazvuk
#define MEDIAN_POCET           5     // Počet měření pro výpočet mediánu

// ---DEFINICE JINÝCH PROMĚNNÝCH
extern int pocetMereniVBufferu; // DEKLARACE (neobsahuje HODNOTU)

#include <Arduino.h> // Nutné pro typ String
// Globální proměnné - sdílené mezi záložkami
extern int measurementCount;
extern String dataBuffer;
extern int vysledekVzdalenost;
extern float teplotaVoda;
extern float teplotaVzduch;
extern int vysledekVodivost;
extern float vysledekBaterie;  
#include <DS1302.h>
extern DS1302 rtc;
#endif // KONFIGURACE_H

#define EEPROM_ADRESA 0   // Adresa v paměti pro uložení pozice

// Klíčové slovo extern říká všem záložkám, že tato proměnná existuje v Main.ino
extern bool sdKartaZaneprazdnena; 
