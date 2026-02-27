#include <RaulDisp.h>
#include "wifiConf.h"
#include "HtmlMain.hpp"

const int PIN_DHT22 = D4;

// Sensor
SensorDHT22 sensorDHT22;

// cliente web
WebServerManager webServer;

// Datos para el iftt
IFTTTManager clienteLot;

const char *server = "api.thingspeak.com";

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

  // Enviar informacion del sensor
  enviarInformacionSensor();

  // ************* Pagina principal **************************
  if (request.indexOf("GET / ") >= 0)
  {
    webServer.showPage(client, buildMainPage(sensorDHT22.leer()));
  }

  // ************* Grafica de la temperatura **************************
  if (request.indexOf("GET " + GET_TEMPERATURA) >= 0)
  {
    String labels = "[\"10:00\",\"11:00\",\"12:00\",\"13:00\"]";
    String values = "[22.5, 23.1, 24.0, 23.7]";

    webServer.showPage(
        client,
        buildGraficaPage("Temperatura ambiente", labels, values, "ºC"));
  }

  // ************* Grafica de la humedad **************************
  if (request.indexOf("GET " + GET_HUMEDAD) >= 0)
  {

  }
}

// Metodo que manda la informacion del sensor
void enviarInformacionSensor()
{
  // Leer sensor
  TempAndHumidity data = sensorDHT22.leer();
  sensorDHT22.toConsole(data);

  // Enviamos la informacion
  clienteLot.begin(SSID, PWD, apiKey, server);
  clienteLot.sendReading(getRequestThingSpeak(data));
}

// Generamos el mensaje get para enviar
String getRequestThingSpeak(TempAndHumidity data)
{
  String req = "GET /update?api_key=";
  req += apiKey;
  req += "&field1=" + String(data.temperature, 1);
  req += "&field2=" + String(data.humidity, 1);
  req += " HTTP/1.1\r\nHost: ";
  req += server;
  req += "\r\nConnection: close\r\n\r\n";

  Serial.print("Request: ");
  Serial.println(req);

  return req;
}
