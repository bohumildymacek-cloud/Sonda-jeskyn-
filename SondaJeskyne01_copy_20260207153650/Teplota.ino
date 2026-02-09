#include <OneWire.h>
#include <DallasTemperature.h>
#include "Konfigurace.h"

void rutinaTeplota() {
  sensors.begin();
  sensors.requestTemperatures();
  teplotaVoda = sensors.getTempCByIndex(0);
  teplotaVzduch = sensors.getTempCByIndex(1);
}