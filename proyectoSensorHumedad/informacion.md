# Proyecto Sensor de Temperatura y humedad ambiente
Este proyecto es una forma sencilla de poder usar el dispositivo DHT22 que reupera la humedad y la temperatura del medio.<br>
Pero las caracteristicas es que se activara el dispositivo cada cierto tiempo y ademas enviara la informacio a un servidor **IFTTT**

## Componentes usados
- **Modulo NodeMCU**: el controlador encargado de todo.
- **Sensor DHT22** (Pin D4): con este podremos recuperar la humedad y temperatura del medio.

## Que estoy usando
En estos momentos estoy usando https://thingspeak.mathworks.com/ para almacenar la informacion.

## Fichero wifiConf.h
En este fichero esta la configuracion sensible de la conexion con la wifi, se tendra que crear antes de realizar la compilacion.
```CPP
    // Datos de conexion de la wifi
    #define SSID "NOMBRE DE LA RED"
    #define PWD "CONTRASEÑA"

    // Configuración IFTTT
    const char* apiKey = "clave publica de tu medio iftt";  
```
