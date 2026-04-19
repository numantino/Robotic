/**
 * Convierte la hora actual a minutos
 */
int horaToMin(String h) {
  int hh = h.substring(0,2).toInt();
  int mm = h.substring(3,5).toInt();
  return hh * 60 + mm;
}

/**
 * Calculamos los minutos hasta la hora objetivo
 */
int minutosHasta(String objetivo) {
  time_t now = time(nullptr);
  struct tm* t = localtime(&now);

  int actual = t->tm_hour * 60 + t->tm_min;
  int target = horaToMin(objetivo);

  if (actual <= target) return target - actual;
  else return (24*60 - actual) + target;  // día siguiente
}

/**
 * Nos calcula la hora actual
 */
String horaActual() {
      // Hora actual → nueva hora de riego
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);

    char nuevaHora[6];
    sprintf(nuevaHora, "%02d:%02d", t->tm_hour, t->tm_min);

    return String(nuevaHora);
}

/**
 * Deep sleep en minutos
 */
void sleepMinutes(uint32_t minutes) {
  uint64_t us = (uint64_t)minutes * 60ULL * 1000000ULL;
  ESP.deepSleep(us);
}
