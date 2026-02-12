
#include "Konfigurace.h"
void inicializaceSystemu() {
  Serial.begin(9600);
  
  // Nastavení všech MOSFETů jako výstupy
  pinMode(PIN_MOSFET_SENSORS, OUTPUT);
  pinMode(PIN_MOSFET_BlueT, OUTPUT);
  pinMode(PIN_MOSFET_SD, OUTPUT);
  
  // Ošetření tlačítka vnitřním odporem
  pinMode(PIN_TLACITKO, INPUT_PULLUP); 
  delay(2000); // Nechte napětí po zapnutí stabilizovat
  tlacitkoFlag = false; // Vynulujte příznak po zapnutí, aby se Bluetooth nespustil hned
  
  // VYČIŠTĚNÍ HARDWAROVÉHO REGISTRU (Kritické pro eliminaci startovního jiskření)
  // EIFR je registr příznaků přerušení, zápis 1 do bitu INTF0 ho vymaže
  EIFR = bit(INTF0); 

  // Aktivace přerušení až po úplné stabilizaci
  attachInterrupt(digitalPinToInterrupt(PIN_TLACITKO), ISR_tlacitko, FALLING);

  // Vše vypnuto na začátku
  digitalWrite(PIN_MOSFET_SENSORS, LOW);
  digitalWrite(PIN_MOSFET_BlueT, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);

  Serial.println(F("Hardware inicializovan a registry vycisteny."));
}