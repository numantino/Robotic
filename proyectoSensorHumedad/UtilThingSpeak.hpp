#include <RaulDisp.h>
#include <RaulWeb.h>
#include <ArduinoJson.h>
#include "wifiConf.h"

// Generamos el mensaje get para enviar informacion y almacenarla
String getRequestSendWrite(String temperatura, String humedad)
{
  String req = "GET /update";
  req += "?api_key=";
  req += apiKey_set;
  req += "&field1=" + temperatura;
  req += "&field2=" + humedad;
  req += " HTTP/1.1\r\nHost: ";
  req += server;
  req += "\r\nConnection: close\r\n\r\n";

  Serial.print("getRequestSendWrite: ");
  Serial.println(req);

  return req;
}

// Generamos el mensaje get para recuperar la informacion
String getRequestSendRead()
{
  String req = "GET /channels/";
  req += channels;
  req += "/feeds.json";
  req += "?api_key=";
  req += apiKey_get;
  req += "&results=2";
  req += " HTTP/1.1\r\nHost: ";
  req += server;
  req += "\r\nConnection: close\r\n\r\n";

  Serial.print("getRequestSendRead: ");
  Serial.println(req);

  return req;
}

/**
 * Parsea un JSON de ThingSpeak y devuelve:
 *  - labelsJSON → horas ("15:54")
 *  - valuesJSON → valores numéricos (23.8)
 *
 * @param json        JSON recibido de ThingSpeak
 * @param field       Campo a extraer (1 = field1, 2 = field2)
 * @param labelsJSON  Salida: array JS con horas
 * @param valuesJSON  Salida: array JS con valores
 */
bool parseThingSpeakJSON(const String& json,
                         int field,
                         String& labelsJSON,
                         String& valuesJSON)
{
    StaticJsonDocument<4096> doc;
    DeserializationError err = deserializeJson(doc, json);
    if (err) {
        Serial.println("Error parseando JSON");
        return false;
    }

    JsonArray feeds = doc["feeds"];
    if (feeds.isNull()) return false;

    labelsJSON = "[";
    valuesJSON = "[";

    bool first = true;

    for (JsonObject f : feeds) {

        String fecha = f["created_at"].as<String>();
        String valor = f[String("field") + field].as<String>();

        if (valor == "null" || valor.length() == 0) continue;

        // Extraer solo la hora → "2026-02-27T15:54:40Z" → "15:54"
        String hora = fecha.substring(11, 16);

        if (!first) {
            labelsJSON += ",";
            valuesJSON += ",";
        }
        first = false;

        labelsJSON += "\"" + hora + "\"";
        valuesJSON += valor;
    }

    labelsJSON += "]";
    valuesJSON += "]";

    return true;
}
