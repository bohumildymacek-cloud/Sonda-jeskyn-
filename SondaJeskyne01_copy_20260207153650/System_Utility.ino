void usniNaInterval(int cykly) {
  Serial.println(F("Spanek..."));
  Serial.flush();

//  digitalWrite(PIN_MOSFET_SENSORS, LOW);
  digitalWrite(PIN_MOSFET_SD, LOW);
  digitalWrite(PIN_MOSFET_BlueT, LOW);

  for (int i = 0; i < cykly; i++) {
    LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);
  }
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