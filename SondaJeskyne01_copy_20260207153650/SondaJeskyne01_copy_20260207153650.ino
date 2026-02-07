#include "Konfigurace.h"
#include <LowPower.h>
#include <EEPROM.h>

// Čítače a stavy
int measurementCount = 0;
String dataBuffer = ""; 
int vysledekVzdalenost = 0;
float teplotaVoda = 0;
float teplotaVzduch = 0;
int vysledekVodivost = 0;
float vysledekBaterie = 0;
unsigned long nulovaPozice = 0; //pozice posledního čtení SD paměti
bool sdKartaZaneprazdnena = false; 

// volatile je nutné, aby proměnná fungovala uvnitř přerušení v reálném čase
volatile bool tlacitkoFlag = false; 

// Tato mini-funkce se spustí bleskově při stisku, i kdyby procesor spal
void ISR_tlacitko() {
  tlacitkoFlag = true; //Zde nastavujeme praporek
}

void setup() {
  //EEPROM.put(0, nulovaPozice); použije se jen jednou při prvním nastavení SD karty
  dataBuffer.reserve(100); // Rezervuje 200 bajtů v RAM hned na začátku
  inicializaceSystemu();
  // Nastavení přerušení: pin 2, funkce, detekce pádu na LOW (stisk)
  attachInterrupt(digitalPinToInterrupt(PIN_TLACITKO), ISR_tlacitko, FALLING);
  //nastavCasRTC(); //jen jednou při zapnutí hodin či výměně baterie v hodinách
  overeniRTC(); //zaremovat slouží jen k testu hodin
}

void loop() {
  if (tlacitkoFlag) { //kontrola tlacitka
    //pozadavekBlueT = true;
    tlacitkoFlag = false; // Vynulovat příznak
    rutinaBlueT();
  }

// ROZHODOVACÍ LOGIKA (Manažer úloh)
  provedKompletniMereni(); 
  measurementCount++;
  if (measurementCount >= 1) {  //patří 10 
    rutinaZapisSD();
    measurementCount = 0; // Vynuluj čítač po zápisu   
  } 
  usniNaInterval(1); // 10 minut spánku 75
}