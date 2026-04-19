#include <RaulDisp.h>
#include "SleepDispositivo.hpp"
#include "EEPROMUtil.hpp"


// Pines
const int RELE_1 = D4;
const int PIN_FLOTADOR = D3;

// Componentes
BombaAgua bombaRiego;
NivelAgua nivel(PIN_FLOTADOR);

// Configuración guardada
String horaRiegoConfig = "08:00";   // Valor por defecto
int tiempoRiego = 3000;            // 3 segundos


void setup() {
  Serial.begin(115200);

  // Cargar hora guardada
  horaRiegoConfig = loadHora();
  if (horaRiegoConfig.length() != 5) horaRiegoConfig = "08:00";

  // Detectar reset manual
  String motivo = ESP.getResetReason();
  Serial.println("Reset reason: " + motivo);

  if (motivo == "External System") {
    horaRiegoConfig = horaActual();
    saveHora(horaRiegoConfig);
    Serial.println("Nueva hora de riego guardada: " + horaRiegoConfig);
  }

  // Calcular tiempo hasta el próximo riego
  int minutosSleep = minutosHasta(horaRiegoConfig);
  Serial.print("Dormiremos hasta la hora de riego: ");
  Serial.println(horaRiegoConfig);
  Serial.print("Minutos hasta riego: ");
  Serial.println(minutosSleep);

  // Si ya estamos en la hora → regar
  if (minutosSleep == 0) {
    nivel.init();
    bombaRiego.init(RELE_1, &nivel);

    Serial.println("Iniciamos riego...");
    bombaRiego.setTiempo(tiempoRiego);
    bombaRiego.riegoAutomatico();

    Serial.println("Esperando 30 segundos antes de dormir...");
    delay(30000);

    Serial.println("Durmiendo 24h...");
    sleepMinutes(24 * 60);
  }

  // Si aún no toca → dormir hasta la hora
  Serial.println("Esperando 30 segundos antes de dormir...");
  delay(30000);

  Serial.println("Durmiendo hasta la hora programada...");
  sleepMinutes(minutosSleep);
}

void loop() {}
