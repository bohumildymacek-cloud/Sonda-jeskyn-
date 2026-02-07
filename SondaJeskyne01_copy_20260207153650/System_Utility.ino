#include "Konfigurace.h"
#include <LowPower.h>

/**
 * Funkce pro hluboký spánek na delší časový interval.
 * Jeden cyklus trvá cca 8 sekund.
 * Příklad: usniNaInterval(75) = cca 600 sekund = 10 minut.
 */
void usniNaInterval(int cykly) {
  
  //Softwarové odpojení pinů (přerušení parazitního napájení)
  nastavPinyProSpanek();

  //Samotný spánek
  for (int i = 0; i < cykly; i++) {
    LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);
  }

  //Probuzení - piny musí zpět do pracovního režimu
  nastavPinyProProvoz();
  // Pro jistotu vyprázdníme Serial buffer, aby nedošlo k chybám v komunikaci po probuzení
  Serial.flush();
} 

void systemovyStop() {
  Serial.println(F("KRITICKY NIZKA BATERIE! VYPINAM."));
  digitalWrite(PIN_MOSFET_SENSORS, LOW);
  digitalWrite(PIN_MOSFET_BlueT, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);
  
  // Zde přidáte případně odpojení všech ostatních pinů na INPUT
  // ...
  
  while(true) { // Nekonečná smyčka spánku do výměny baterie
    LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);
  }
}

void nastavPinyProSpanek() {
  //Serial.println(F("Uložení k spánku"));
  Serial.flush(); // <--- ZÁSADNÍ PŘÍKAZ: Počká na fyzické odeslání dat
  delay(50);      // Malá pojistka pro stabilitu

  // Před spánkem vypneme vše, co by mohlo odebírat proud
  digitalWrite(PIN_MOSFET_SENSORS, LOW);
  digitalWrite(PIN_MOSFET_BlueT, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);
  ADCSRA &= ~_BV(ADEN); // Vypne ADC
  ACSR |= _BV(ACD);    // Vypne komparátor

  // Všechny piny vedoucí k vypnutým modulům do INPUT
  pinMode(PIN_BlueT_RX, INPUT);
  pinMode(PIN_BlueT_TX, INPUT);
  pinMode(PIN_TRIG, INPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_DS18B20, INPUT);
  
  //SD.end();
  //pinMode(PIN_SD_CS, INPUT);
  //pinMode(11, INPUT); // MOSI
  //pinMode(12, INPUT); // MISO
  //pinMode(13, INPUT); // SCK
  
  pinMode(PIN_RTC_CLK, INPUT);
  pinMode(PIN_RTC_DAT, INPUT);
  pinMode(PIN_RTC_RST, INPUT);
  
  pinMode(PIN_VODIVOST, INPUT); 
  pinMode(PIN_BAT_METER, INPUT); 
  pinMode(A5, INPUT); 
  pinMode(A4, INPUT);  
}

void nastavPinyProProvoz() {
  //Serial.println(F("Probuzení ze spánku"));
  //Serial.flush(); // <--- ZÁSADNÍ PŘÍKAZ: Počká na fyzické odeslání dat
  delay(10);      // Malá pojistka pro stabilitu
  // 1. NEJDŘÍVE MOSFETy (Základna pro senzory)
  // MOSFETy musí zůstat v OUTPUT, aby držely logickou nulu (vypnuto) nebo jedničku (zapnuto)
  ADCSRA |= _BV(ADEN);  // ZAPNE ADC (Klíčové pro měření baterie!)
  ACSR &= ~_BV(ACD);   // ZAPNE komparátor
  pinMode(PIN_MOSFET_SENSORS, OUTPUT);
  pinMode(PIN_MOSFET_SD, OUTPUT);
  pinMode(PIN_MOSFET_BlueT, OUTPUT);
  

  // 2. MĚŘICÍ ČÁST (Ultrazvuk a Teplota)
  pinMode(PIN_TRIG, OUTPUT);
  digitalWrite(PIN_TRIG, LOW); // Klidový stav ultrazvuku
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_DS18B20, INPUT_PULLUP); // Nutné pro OneWire sběrnici

  // 3. SD KARTA (SPI sběrnice)
  //pinMode(PIN_SD_CS, OUTPUT);
  //digitalWrite(PIN_SD_CS, HIGH); // CS musí být v nečinnosti HIGH
  //pinMode(11, OUTPUT); // MOSI
  //pinMode(12, INPUT);  // MISO
  //pinMode(13, OUTPUT); // SCK
  // POZOR: SD.begin() voláme až v rutinaZapisSD(), kdy zapneme MOSFET_SD

  // 4. HODINY (RTC DS1302)
  // Knihovna DS1302 si piny nastaví sama při prvním rtc.getTime(),
  // ale je dobré zajistit, aby RST nebyl v náhodném stavu.
  //Serial.println(F("Probuzení ze spánku hodiny"));

// OŽIVENÍ HODIN DS1302
  pinMode(PIN_RTC_RST, OUTPUT);
  pinMode(PIN_RTC_CLK, OUTPUT);
  pinMode(PIN_RTC_DAT, OUTPUT); // Dočasně jako output pro inicializaci

  digitalWrite(PIN_RTC_RST, LOW); // Hardwarový reset komunikace
  digitalWrite(PIN_RTC_CLK, LOW);
  delay(10); 

  // 5. ANALOGOVÉ PINY (Vodivost a Baterie)
  // U nich stačí pinMode INPUT, což už mají ze spánku, 
  // ale pro jistotu je zde definujeme znovu (analogRead si je přepne).
  pinMode(PIN_VODIVOST, INPUT);
  pinMode(PIN_BAT_METER, INPUT);

  // 6. BLUETOOTH (SoftwareSerial)
  pinMode(PIN_BlueT_RX, INPUT);
  pinMode(PIN_BlueT_TX, OUTPUT);

  //seriova linka
  //Serial.begin(9600); // Pro jistotu restart linky
  
  delay(100); // Nechat ADC, aby se "rozkoukalo"
}