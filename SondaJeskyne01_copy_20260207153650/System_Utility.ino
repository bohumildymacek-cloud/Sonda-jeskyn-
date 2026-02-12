void usniNaInterval(int cykly) {
  Serial.println(F("Spanek..."));
  Serial.flush();

  digitalWrite(PIN_MOSFET_SENSORS, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);
  digitalWrite(PIN_MOSFET_BlueT, LOW);
  nastavPinyProSpanek();

  for (int i = 0; i < cykly; i++) {
    LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);
  }
  nastavPinyProProvoz();
  Serial.println(F("Probuzeni."));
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
  // 1. Ultrazvuk a Teplota
  pinMode(PIN_TRIG, INPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_DS18B20, INPUT);
  // Hodiny
  //pinMode(PIN_RTC_CLK, INPUT);
  //pinMode(PIN_RTC_DAT, INPUT);
  //pinMode(PIN_RTC_RST, INPUT);
  //BlueT
  //pinMode(PIN_BlueT_RX, INPUT);
  //pinMode(PIN_BlueT_TX, INPUT);
  //SD
  pinMode(11, INPUT); // MOSI
  pinMode(12, INPUT); // MISO
  pinMode(13, INPUT); // SCK
  pinMode(PIN_SD_CS, INPUT); // CS
  // Tlačítko - vynutit Pull-up, aby neplavalo a nespouštělo BT šumem
  pinMode(PIN_TLACITKO, INPUT_PULLUP); 
  // DŮLEŽITÉ: Baterie (A7) a Vodivost (A6) jsou jen analogové vstupy, 
  // ty nechte být, ty proud ve spánku neberou.
}

void nastavPinyProProvoz(){
 // 1. OBNOVA ANALOGOVÉ ČÁSTI (Reference a ADC)
  // Vynutíme standardní reference dříve, než začneme cokoli měřit
  analogReference(DEFAULT); 
  
  // 2. OBNOVA MOSFETŮ (Základ pro všechno ostatní)
  // Musí být OUTPUT, aby udržely logickou nulu (vypnuto) nebo jedničku
  pinMode(PIN_MOSFET_SENSORS, OUTPUT);
  pinMode(PIN_MOSFET_SD, OUTPUT);
  pinMode(PIN_MOSFET_BlueT, OUTPUT);

  // 3. OBNOVA ULTRAZVUKU (NewPing piny)
  pinMode(PIN_TRIG, OUTPUT);
  digitalWrite(PIN_TRIG, LOW); // Klidový stav
  pinMode(PIN_ECHO, INPUT);

  // 4. OBNOVA TEPLOMĚRŮ (OneWire)
  pinMode(PIN_DS18B20, INPUT_PULLUP); // Dallas potřebuje Pull-up

  // 5. OBNOVA HODIN (RTC DS1302)
  // Knihovna si piny řídí sama, ale pro jistotu je definujeme jako OUTPUT
  //pinMode(PIN_RTC_RST, OUTPUT);
  //pinMode(PIN_RTC_CLK, OUTPUT);
  //pinMode(PIN_RTC_DAT, OUTPUT);

  // 6. OBNOVA BLUETOOTH (SoftwareSerial)
  //pinMode(PIN_BlueT_RX, INPUT);
  //pinMode(PIN_BlueT_TX, OUTPUT);

  // 7. OBNOVA SD KARTY (SPI sběrnice)
  pinMode(PIN_SD_CS, OUTPUT);
  digitalWrite(PIN_SD_CS, HIGH); // CS v klidu HIGH (neaktivní)
  pinMode(11, OUTPUT); // MOSI
  pinMode(12, INPUT);  // MISO
  pinMode(13, OUTPUT); // SCK

  // KRITICKÉ: Krátká pauza, aby se napěťové úrovně na pinech usadily
  delay(100); 
}

bool jeValidniDatumCas(const char* str) {
  int r, m, d, hod, min;

  // 1. Kontrola formátu: 6 cifer, mezera, 4 cifry
  // %2d načte právě 2 cifry. Pokud sscanf nevrátí 5 úspěšných shod, formát je špatně.
  if (sscanf(str, "%2d%2d%2d %2d%2d", &r, &m, &d, &hod, &min) != 5) {
    return false;
  }

  // 2. Kontrola délky (aby tam nebylo něco navíc, např. "123456 12345")
  if (strlen(str) != 11) return false;

  // 3. Logická validace hodnot
  if (m < 1 || m > 12) return false;
  if (d < 1 || d > 31) return false; // Pro zjednodušení (lze doladit podle měsíců)
  if (hod < 0 || hod > 23) return false;
  if (min < 0 || min > 59) return false;

  // Specifická kontrola dnů v měsíci (volitelné)
  if (m == 4 || m == 6 || m == 9 || m == 11) {
    if (d > 30) return false;
  } else if (m == 2) {
    // Přestupný rok zjednodušeně (stačí pro roky 2000-2099)
    bool prestupny = (r % 4 == 0);
    if (d > (prestupny ? 29 : 28)) return false;
  }

  return true;
}