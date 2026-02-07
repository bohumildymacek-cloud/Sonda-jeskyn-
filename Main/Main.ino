#include "Konfigurace.h"
#include <LowPower.h>


// Čítače a stavy
//bool pozadavekBlueT = false; 

int measurementCount = 0;
String dataBuffer = ""; 
int vysledekVzdalenost = 0;
float teplotaVoda = 0;
float teplotaVzduch = 0;
int vysledekVodivost = 0;
float vysledekBaterie = 0;

// Na začátek Main.ino k proměnným
// volatile je nutné, aby proměnná fungovala uvnitř přerušení v reálném čase
volatile bool tlacitkoFlag = false; 

// Tato mini-funkce se spustí bleskově při stisku, i kdyby procesor spal
void ISR_tlacitko() {
  tlacitkoFlag = true; //Zde nastavujeme praporek
}

void setup() {
  inicializaceSystemu();
  // Nastavení přerušení: pin 2, funkce, detekce pádu na LOW (stisk)
  attachInterrupt(digitalPinToInterrupt(PIN_TLACITKO), ISR_tlacitko, FALLING);
  //nastavCasRTC(); //jen jednou při zapnutí hodin či výměně baterie v hodinách
}

void loop() {
  //tlacitkoFlag = true;
  // Teď už loop jen kontroluje příznak
  if (tlacitkoFlag) {
    //pozadavekBlueT = true;
    tlacitkoFlag = false; // Vynulovat příznak
    rutinaBlueT();
  }

// ROZHODOVACÍ LOGIKA (Manažer úloh)
  provedKompletniMereni(); 
  measurementCount++;
  if (measurementCount >= 2) {  //patří 10
    rutinaZapisSD();
    measurementCount = 0; // Vynuluj čítač po zápisu   
  } 
  usniNaInterval(1); // 10 minut spánku 75
}