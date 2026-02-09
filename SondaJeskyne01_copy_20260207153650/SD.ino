void rutinaZapisSD() {
  digitalWrite(PIN_MOSFET_SD, HIGH);
  delay(1000);

  if (SD.begin(PIN_SD_CS)) {
    File dataFile = SD.open("data.csv", FILE_WRITE);
    if (dataFile) {
      dataFile.print(dataBuffer);
      dataFile.close();
      Serial.println(F("SD: Zapis uspesny."));
      dataBuffer = ""; 
    } else {
      Serial.println(F("SD: Chyba otevreni souboru."));
    }
  } else {
    Serial.println(F("SD: Karta nenalezena."));
  }
  digitalWrite(PIN_MOSFET_SD, LOW);
}