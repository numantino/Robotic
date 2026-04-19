#include <RaulDisp.h>
#include "wifiConf.h"
#include "HtmlMain.hpp"

// Conexiones
const int PIN_DHT22 = D4;
const int RELE_1 = D3;
const int PIN_FLOTADOR = D2;

// Componentes
WebServerManager webServer;
SensorDHT22 sensorDHT22;
BombaAgua bombaRiego;
NivelAgua nivel(PIN_FLOTADOR);

// Hora de inicio del riego
String horaRiegoConfig = "08:00";

void setup()
{
  // Inicializacion logs
  Serial.begin(115200);
  webServer.initSTA(SSID, PWD);
  //  Flotador de nivel de agua
  nivel.init();
  // Inicializamos el sensor SensorDHT22
  sensorDHT22.init(PIN_DHT22);
  // Inicializamos el rele con el control de las bombas de agua
  bombaRiego.init(RELE_1, &nivel);
}

void loop()
{
  WiFiClient client = webServer.getClient();
  if (!client)
    return;

  String request = webServer.readRequest(client);

  // ************* Pagina principal **************************
  if (request.indexOf("GET / ") >= 0)
  {
    webServer.showPage(client,
                       buildMainPage(
                           sensorDHT22.leer(),
                           nivel.nivelAlto(),
                           bombaRiego.getTiempo(),
                           horaRiegoConfig));
  }

  // ************* Mostrar configuracion del riego **************************
  if (request.indexOf("GET " + GET_CONFIG) >= 0)
  {
    webServer.showPage(
        client,
        buildRiegoConfigPage(
            bombaRiego.getTiempo(),
            horaRiegoConfig));
  }

  // ************* Modificar configuracion del riego **************************
  if (request.indexOf("GET " + SET_CONFIG) >= 0)
  {
    Serial.println("Modificamos los valores de la configuracion");

    // --- Recuperar minutos ---
    String minutosStr = webServer.getParam(request, "minutos");
    int minutos = minutosStr.toInt();

    // --- Recuperar segundos ---
    String segundosStr = webServer.getParam(request, "segundos");
    int segundos = segundosStr.toInt();

    // Convertir a microsegundos
    long totalMicrosegundos = (long)(minutos * 60 + segundos) * 1000000L;

    // Guardar en la bomba
    bombaRiego.setTiempo(totalMicrosegundos);

    // --- Recuperar hora ---
    String horaStr = webServer.getParam(request, "hora");
    if (horaStr.length() > 0)
    {
      horaRiegoConfig = webServer.urlDecode(horaStr);
    }

    Serial.println("Tiempo recibido (us): " + String(bombaRiego.getTiempo()));
    Serial.println("Hora recibida: " + horaRiegoConfig);

    webServer.redirectToRoot(client);
  }

  // ************* Modo manual de riego **************************
  if (request.indexOf("GET " + GET_MANUAL) >= 0)
  {
    webServer.showPage(client, buildRiegoManualPage(String(bombaRiego.getTiempo())));
  }
  if (request.indexOf("GET " + SET_MANUAL) >= 0)
  {
    Serial.println("Iniciamos el riego manual");
    bombaRiego.riegoAutomatico();
    webServer.redirectToRoot(client);
  }

  // ************* Riego programado **************************
  // bombaRiego.riegoAutomatico();
  // TODO esto falta por implementar!!!!!!
  // TODO el apagado falta por implementar!!!!

  delay(10);
}
