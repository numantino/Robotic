#include <RaulWeb.h>

// Maximo numero de minutos que puedo configurar
const String MAX_MMINUTOS = "20";

// Verbo de las paginas
const String GET_CONFIG = "/confRiego";
const String SET_CONFIG = "/setConf";
const String GET_MANUAL = "/riegoManual";
const String SET_MANUAL = "/iniciarRiego";

String getSegundos(int tRiego)
{
    long totalSeg = tRiego / 1000000; // a segundos
    return String(totalSeg % 60);
}

String getMinutos(int tRiego)
{
    long totalSeg = tRiego / 1000000; // a segundos
    return String(totalSeg / 60);
}

/**
 * Esta es la pagina principal
 * Esta definida para tener como maximo 6 botones
 */
String buildMainPage(TempAndHumidity datosT, bool depositoLleno, int tRiego, String hRiego)
{
    String html;
    html += htmlHeader(
        "Riego Plantas",
        {
            estiloPaginaPrincipal(), // base
            estiloMovil()            // móvil
        },
        {});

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
        depositoLleno ? "" : "rojo");

    // Botón 4: Programación del riego (dos líneas)
    html += buildBoton("Programación del riego",
                       "Tiempo riego: " + getMinutos(tRiego) + " min. / " + getSegundos(tRiego) + " seg.",
                       "Hora programada: " + hRiego,
                       GET_CONFIG);

    // Botón 5
    if (depositoLleno)
    {
        html += buildBoton(
            "Riego manual",
            "Activar ahora",
            "",
            GET_MANUAL);
    }
    else
    {
        html += "<div class='btn disabled'></div>";
    }

    // Boton 6 (sin uso)
    html += "<div class='btn disabled'></div>";

    html += "</div>";
    html += htmlFooter();

    return html;
}

/**
 * Esta es la pagina de configuracion
 * En ella se puede modificar el tiempo de riego o la hora de inicio del riego
 */
String buildRiegoConfigPage(int tRiego, String hRiego)
{
    String html;
    html += htmlHeader(
        "Configurar riego",
        {
            estiloPaginaSecundaria(), // base
            estiloMovil(),            // móvil
            estiloConfiguracion()    // configuracion
        },
        {},
        true
    );

    // Contenedor blanco
    html += "<div class='contenedor'>";

    // Formulario (sin botón dentro)
    html += "<form action='" + SET_CONFIG + "' method='GET' id='formRiego' class='formulario'>";

    html += "<label>Duración del riego:</label>";
    html += "<input type='number' name='minutos' min='0' max='" + MAX_MMINUTOS + "' value='" + getMinutos(tRiego) + "'> min ";
    html += "<input type='number' name='segundos' min='0' max='59' value='" + getSegundos(tRiego) + "'> seg";

    html += "<label>Hora de inicio:</label>";
    html += "<input type='time' name='hora' value='" + hRiego + "'>";

    html += "</form>"; // Cierra formulario

    // boton guardar
    html += "<button class='guardar' type='submit' form='formRiego'>Guardar</button>";

    html += "</div>"; // Cierra contenedor

    html += htmlFooter();
    return html;
}

/**
 * Esta es la pagina de riego manual
 * Con ella se puede iniciar el riego de una forma manual
 */
String buildRiegoManualPage(String tRiego)
{
    String html;
    html += htmlHeader(
        "Riego manual",
        {
            estiloPaginaSecundaria(),
            estiloMovil(),          
            estiloConfiguracion()   
        },
        {}, 
        true
    );

    // Contenedor blanco
    html += "<div class='contenedor'>";
    html += "<h2 class='titulo-secundario'>Minutos de riego: " + tRiego + "</h2>";

    // Botón iniciar riego
    html += "<button class='guardar' onclick=\"location.href='" + SET_MANUAL + "'\">Iniciar riego</button>";

    html += "</div>"; // Cierra contenedor

    html += htmlFooter();
    return html;
}
