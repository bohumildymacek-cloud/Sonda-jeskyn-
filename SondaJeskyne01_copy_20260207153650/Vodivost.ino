#include "Konfigurace.h"

// Finální kalibrační konstanty z vaší regrese
const float KAL_SLOPE = 1.0452;     
const float KAL_INTERCEPT = -5.21;  

void rutinaVodivost() {
  int cteni = analogRead(PIN_VODIVOST);
  
  // Ošetření mezních stavů (voda tam není nebo je čistý zkrat)
  if (cteni <= 10 || cteni >= 1010) { 
    vysledekVodivost = 0; 
    return; 
  }

  // 1. Výpočet odporu (předpokládá 10k rezistor k VCC)
  float odporVody = 10000.0 * (float(cteni) / (1023.0 - float(cteni)));
  float vodivostRaw = 1000000.0 / odporVody;

  // 2. Teplotní kompenzace na 25 °C (nelineární korekce pro jeskynní vody)
  // Používáme koeficient 2 % na stupeň Celsia
  float jmenovatel = 1.0 + 0.02 * (teplotaVoda - 25.0);
  if (jmenovatel < 0.1) jmenovatel = 0.1; // Pojistka proti dělení nulou
  
  float vodivostKorigovana = vodivostRaw / jmenovatel;

  // 3. Aplikace kalibrační křivky (Lineární regrese)
  float vypocet = (vodivostKorigovana * KAL_SLOPE) + KAL_INTERCEPT;
  
  vysledekVodivost = (int)vypocet;
  if (vysledekVodivost < 0) vysledekVodivost = 0;

  // Výpis pro kontrolu (v jeskyni uvidíte přes Bluetooth)
  // Serial.print(F("Vodivost korig.: ")); Serial.println(vysledekVodivost);
}