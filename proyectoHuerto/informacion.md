# Proyecto Huerto

Se esta implementando la funcionalidad de un huerto, en el que cada cierto tiempo (cada 24h) se activa una bomba de agua y esta riega.</br>
Si se da al rest del dispositovo, este se reinicia con el valor actual, de tal manera que el riego se iniciara en las proximas 24h.</br>
Despues de 30 segundos despues del riego, el dispositivo se pondra en modo ahorro de energia.

## Componentes usados
- **Modulo NodeMCU**: el controlador encargado de todo.
- **Flotador** (Pin D2): para controlar el nivel de agua.
- **Rele** (Pin D3): con el controlaremos el encendido de la bomba de agua
- **Bomba de agua**: la encargada del riego.
- **Utensilios de riego**: se necesitaa una goma y un cubo.
- **Bateria/pila**: es necesario para el rele y poder activar la bomba de agua.

## Esquema
<img src="./doc/esquema.png" style="max-width: 600px; margin-right: 20px;"></br>

## Librerias
Las librerias que se estan usando son:
- RaulDisp: manejo de los dispositivos
