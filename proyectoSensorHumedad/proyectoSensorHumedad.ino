#include <RaulDisp.h>
#include <RaulWeb.h>
#include "HtmlMain.hpp"
#include "UtilThingSpeak.hpp"

const int PIN_DHT22 = D4;

// Sensor
SensorDHT22 sensorDHT22;

// cliente web
WebServerManager webServer;

void setup()
{
  Serial.begin(115200);
  delay(200);

  // Iniciar el servidor
  webServer.initSTA(SSID, PWD);

  // Inicializamos el sensor SensorDHT22
  sensorDHT22.init(PIN_DHT22);
}

void loop()
{
  WiFiClient client = webServer.getClient();
  if (!client)
    return;
  String request = webServer.readRequest(client);

  // Leer sensor
  TempAndHumidity data = sensorDHT22.leer();
  sensorDHT22.toConsole(data);
  // Enviar informacion del sensor
  HttpHelper::sendRaw(
      server,
      port,
      getRequestSendWrite(String(data.temperature, 1), String(data.humidity, 1))
    );

  // ************* Pagina principal **************************
  if (request.indexOf("GET / ") >= 0)
  {
    webServer.showPage(client, buildMainPage(sensorDHT22.leer()));
  }

  // ************* Grafica de la temperatura **************************
  if (request.indexOf("GET " + GET_TEMPERATURA) >= 0)
  {
    /*
    String labels = "[\"10:00\",\"11:00\",\"12:00\",\"13:00\"]";
    String values = "[22.5, 23.1, 24.0, 23.7]";

    webServer.showPage(
        client,
        buildGraficaPage("Temperatura ambiente", labels, values, "ºC"));
        */
    String json = HttpHelper::sendRaw(server, port, getRequestSendRead());
    String labels, values;
    if (parseThingSpeakJSON(json, 1, labels, values))
    {
      webServer.showPage(
          client,
          buildGraficaPage("Temperatura ambiente", labels, values, "ºC"));
    }
  }

  // ************* Grafica de la humedad **************************
  if (request.indexOf("GET " + GET_HUMEDAD) >= 0)
  {
  }
}
