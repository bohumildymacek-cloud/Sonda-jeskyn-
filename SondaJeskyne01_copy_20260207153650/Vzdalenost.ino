#include <NewPing.h>
#include "Konfigurace.h"

// Inicializace objektu s piny z Konfigurace.h
NewPing sonar(PIN_TRIG, PIN_ECHO, MAX_VZDALENOST);

void rutinaVzdalenost() {
  // ping_median(5) provede 5 měření, vyřadí extrémy a vrátí střední hodnotu (medián) v mikrosekundách
  // US_ROUNDTRIP_CM je konstanta z knihovny pro přepočet na centimetry
  unsigned int uS = sonar.ping_median(MEDIAN_POCET);
  
  // Přepočet na centimetry
  int vzdalenost = uS / US_ROUNDTRIP_CM;

  // Uložení do globální proměnné, kterou používá Main a Utility
  if (vzdalenost > 0) {
    vysledekVzdalenost = vzdalenost;
  } else {
    // Pokud je medián 0, znamená to, že většina z 5 měření byla mimo rozsah
    vysledekVzdalenost = 0;
  }
}



