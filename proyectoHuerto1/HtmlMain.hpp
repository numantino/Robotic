#include "HtmlUtils.hpp"

// Maximo numero de minutos que puedo configurar
const String MAX_MMINUTOS = "20";

// Verbo de las paginas
const String GET_CONFIG = "/confRiego";
const String SET_CONFIG = "/setConf";
const String GET_MANUAL = "/riegoManual";
const String SET_MANUAL = "/iniciarRiego";

/**
 * Definimos el boton
 * @param titulo indica el tirulo del boton
 * @param dato son los datos que queremos mostrar
 * @param datoAux si queremos mostrar una segunda linea con datos
 * @param link nos indica si ese boton redirige a alguna pagina
 * @param extraClass si tiene alguna consideracion
 */
String buildBoton(String titulo,
                  String dato,
                  String datoAux = "",
                  String link = "#",
                  String extraClass = "")
{
    String html = "<a href='" + link + "' class='btn";

    if (extraClass.length() > 0) {
        html += " " + extraClass;
    }

    html += "'>";

    html += "<div class='titulo'>" + titulo + "</div>";
    html += "<div class='valor'>" + dato + "</div>";

    if (datoAux.length() > 0) {
        html += "<div class='valor'>" + datoAux + "</div>";
    }

    html += "</a>";
    return html;
}

/**
 * Esta es la pagina principal
 * Esta definida para tener como maximo 6 botones
 */
String buildMainPage(TempAndHumidity datosT, bool depositoLleno, String tRiego, String hRiego)
{
    String html = htmlHeader("Riego Plantas");
    html += htmlMovil();
    html += estiloPrincipal();

    html += "<div class='grid'>";

    // Botón 1: Temperatura
    html += buildBoton("Temperatura ambiente",
                       String(datosT.temperature, 1) + " ºC");

    // Botón 2: Humedad
    html += buildBoton("Humedad ambiente",
                       String(datosT.humidity, 1) + " %");

    // Botón 3: Depósito (con rojo si vacío)
    html += buildBoton(
        "Depósito",
        depositoLleno ? "Lleno" : "Vacío",
        "",
        "#",
        depositoLleno ? "" : "rojo"
    );

    // Botón 4: Programación del riego (dos líneas)
    html += buildBoton("Programación del riego",
                   "Tiempo riego: " + tRiego + " min",
                   "Hora programada: " + hRiego,
                   GET_CONFIG);

    // Botón 5
    if (depositoLleno) {
        html += buildBoton(
            "Riego manual",
            "Activar ahora",
            "",
            GET_MANUAL
        );
    }
    else {
        html += "<div class='btn disabled'></div>";
    }

    // Boton 6 (sin uso)
    html += "<div class='btn disabled'></div>";

    html += "</div></body></html>";

    return html;
}

/**
 * Esta es la pagina de configuracion
 * En ella se puede modificar el tiempo de riego o la hora de inicio del riego
 */
String buildRiegoConfigPage(String tRiego, String hRiego)
{
    String html = htmlHeader("Configurar riego");
    html += htmlMovil();
    html += estiloConfiguracion();

    // Botón volver arriba izquierda
    html += "<a class='volver' href='/'>&larr; Volver</a>";

    // Contenedor blanco
    html += "<div class='contenedor'>";

    // Formulario (sin botón dentro)
    html += "<form action='" + SET_CONFIG + "' method='GET' id='formRiego'>";

    html += "<label>Minutos de riego:</label>";
    html += "<input type='number' name='minutos' min='1' max='" + MAX_MMINUTOS + "' value='" + tRiego + "'>";

    html += "<label>Hora de inicio:</label>";
    html += "<input type='time' name='hora' value='" + hRiego + "'>";

    html += "</form>";  // Cierra formulario

    html += "</div>";   // Cierra contenedor

    // Botón guardar fuera del contenedor blanco
    html += "<button class='guardar' type='submit' form='formRiego'>Guardar</button>";

    html += "</body></html>";
    return html;
}

/**
 * Esta es la pagina de riego manual
 * Con ella se puede iniciar el riego de una forma manual
 */
String buildRiegoManualPage(String tRiego)
{
    String html = htmlHeader("Riego manual");
    html += htmlMovil();
    html += estiloConfiguracion();

    // Botón volver arriba izquierda
    html += "<a class='volver' href='/'>&larr; Volver</a>";

    // Contenedor blanco
    html += "<div class='contenedor'>";
    html += "<h2 style='margin-top:0; text-align:center;'>Minutos de riego: " + tRiego + "</h2>";
    html += "</div>";   // Cierra contenedor

    // Botón iniciar riego
    html += "<button class='guardar' onclick=\"location.href='" + SET_MANUAL + "'\">Iniciar riego</button>";

    html += "</body></html>";
    return html;
}
