#include <EEPROM.h>


/**
 * Almacena la hora en EEPROM
 */
void saveHora(String h) {
  EEPROM.begin(32);
  for (int i = 0; i < 5; i++) EEPROM.write(i, h[i]);
  EEPROM.commit();
}

/**
 * Carga la hora desde EEPROM
 */
String loadHora() {
  EEPROM.begin(32);
  char buf[6];
  for (int i = 0; i < 5; i++) buf[i] = EEPROM.read(i);
  buf[5] = 0;
  return String(buf);
}