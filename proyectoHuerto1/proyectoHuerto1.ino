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

void loop() {
  WiFiClient client = webServer.getClient();
  if (!client) return;

  String request = webServer.readRequest(client);

  // ************* Pagina principal **************************
  if (request.indexOf("GET / ") >= 0) {
    webServer.showPage(client, 
      buildMainPage(
        sensorDHT22.leer(), 
        nivel.nivelAlto(), 
        String(bombaRiego.getTiempoMinutos()), 
        horaRiegoConfig)
      );
  }

  // ************* Mostrar configuracion del riego **************************
  if (request.indexOf("GET " + GET_CONFIG) >= 0) {
    webServer.showPage(
      client,
      buildRiegoConfigPage(
        String(bombaRiego.getTiempoMinutos()),
        horaRiegoConfig
      )
    );
  }

  // ************* Modificar configuracion del riego **************************
  if (request.indexOf("GET " + SET_CONFIG) >= 0) {
    Serial.println("Modificamos los valores de la configuracion");
    String minutosStr = webServer.getParam(request, "minutos");
    if (minutosStr.length() > 0) {
      // Recuperamos los datos del tiempo, pero este esta en minutos
      bombaRiego.setTiempo(minutosStr.toInt() * 60000);
    }

    String horaStr = webServer.getParam(request, "hora");
    if (horaStr.length() > 0) {
        horaRiegoConfig = webServer.urlDecode(horaStr);
    }

    Serial.println("Minutos recibidos: " + String(bombaRiego.getTiempoMinutos()));
    Serial.println("Hora recibida: " + horaRiegoConfig);

    webServer.redirectToRoot(client); 
  }

  // ************* Modo manual de riego **************************
  if (request.indexOf("GET " + GET_MANUAL) >= 0) {
    webServer.showPage(client, buildRiegoManualPage(String(bombaRiego.getTiempoMinutos())));
  }
  if (request.indexOf("GET " + SET_MANUAL) >= 0) {
    Serial.println("Iniciamos el riego manual");
    bombaRiego.riegoAutomatico();
    webServer.redirectToRoot(client);
  }

  // ************* Riego programado **************************
  // bombaRiego.riegoAutomatico();

  delay(10);
}
