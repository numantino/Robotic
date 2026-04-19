# Proyecto Huerto Wifi

Se esta implementando la funcionalidad de un huerto, en el que cada cierto tiempo se activa una bomba de agua y esta riega.</br>
Ademas como extra se usara un componente para poder saber la temperatura y humedad hambiente.
Todo ello se podra ir controlando por medio del movil.

## Componentes usados
- **Modulo NodeMCU**: el controlador encargado de todo.
- **Sensor DHT22** (Pin D4): con este podremos recuperar la humedad y temperatura del medio.
- **Flotador** (Pin D2): para controlar el nivel de agua.
- **Rele** (Pin D3): con el controlaremos el encendido de la bomba de agua
- **Bomba de agua**: la encargada del riego.
- **Utensilios de riego**: se necesitaa una goma y un cubo.
- **Bateria/pila**: es necesario para el rele y poder activar la bomba de agua.

## Esquema

## Interfaz grafica
El dispositivo se podra conectar sobre una interfaz grafica en la que se indicara la temperatura, humedad y parametros de riego.</br>
<img src="./doc/interfazMain.png" style="max-width: 600px; margin-right: 20px;"></br>
Ademas tendra un boton para modificar los datos de configuracion.</br>
<img src="./doc/interfazConfiguracion.png" style="max-width: 600px; margin-right: 20px;"></br>
Y otro para poder realizar un riego de forma manual.</br>
<img src="./doc/interfazManual.png" style="max-width: 600px; margin-right: 20px;"></br>

## Fichero wifiConf.h
En este fichero esta la configuracion sensible de la conexion con la wifi, se tendra que crear antes de realizar la compilacion.
```CPP
    // Datos de conexion de la wifi
    #define SSID "NOMBRE DE LA RED"
    #define PWD "CONTRASEÑA"
```
