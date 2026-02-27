#include <RaulWeb.h>

const String GET_TEMPERATURA = "/temp";
const String GET_HUMEDAD = "/hum";

/**
 * Esta es la pagina principal
 * Esta definida para tener como maximo 6 botones
 */
String buildMainPage(TempAndHumidity datosT)
{
    String html;
    html += htmlHeader(
        "Informacion de la temperatura",
        {
            estiloPaginaPrincipal(), // base
            estiloMovil()            // móvil
        },
        {});

    html += "<div class='grid'>";

    // Botón 1: Temperatura
    html += buildBoton("Temperatura ambiente", String(datosT.temperature, 1) + " ºC", "", GET_TEMPERATURA);

    // Botón 2: Humedad
    html += buildBoton("Humedad ambiente", String(datosT.humidity, 1) + " %", "", GET_HUMEDAD);

    // Botón 3 (sin uso)
    html += "<div class='btn disabled'></div>";
    // Botón 4 (sin uso)
    html += "<div class='btn disabled'></div>";
    // Botón 5 (sin uso)
    html += "<div class='btn disabled'></div>";
    // Boton 6 (sin uso)
    html += "<div class='btn disabled'></div>";

    html += "</div>";
    html += htmlFooter();

    return html;
}

/**
 *
 */
String buildGraficaPage(const String &titulo,
                        const String &labelsJSON,
                        const String &valuesJSON,
                        const String &unidad = "")
{
    String html;

    html += htmlHeader(
        titulo,
        {
            estiloPaginaSecundaria(),
            estiloMovil(),
            estiloGrafica("#222", "white", "rgba(0,0,0,0.35)")
        },
        {"<script src='https://cdn.jsdelivr.net/npm/chart.js'></script>"},
        true
    );

    html += "<div class='grafica-box'>";
    html += "<canvas id='grafica'></canvas>";
    html += "</div>";

    html += scriptGraficaLineal(titulo, unidad, labelsJSON, valuesJSON);


    html += htmlFooter();

    return html;
}
