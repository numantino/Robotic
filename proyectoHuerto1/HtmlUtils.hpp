#pragma once
#include <Arduino.h>

inline String estiloPrincipal()
{
    return "<style>"
        "body {"
        "  margin:0;"
        "  padding:25px;"                 /* MÁS MARGEN EXTERIOR */
        "  font-family:Arial;"
        "  background:#74b9ff;"           /* FONDO AZUL */
        "  box-sizing:border-box;"
        "}"

        ".grid {"
        "  display:grid;"
        "  grid-template-columns: repeat(2, 1fr);"
        "  grid-auto-rows: 1fr;"
        "  gap:25px;"                     /* MÁS ESPACIO ENTRE BOTONES */
        "  height:75vh;"                  /* SOLO 3/4 DE PANTALLA */
        "  padding:10px;"                 /* MARGEN INTERNO EXTRA */
        "}"

        ".btn {"
        "  display:flex;"
        "  flex-direction:column;"
        "  justify-content:center;"
        "  align-items:center;"
        "  text-decoration:none;"
        "  border-radius:16px;"
        "  padding:20px;"
        "  font-size:22px;"
        "  color:black;"
        "  background:white;"
        "  box-shadow:0 6px 14px rgba(0,0,0,0.25);"   /* RELIEVE */
        "  transition:transform 0.1s, box-shadow 0.1s;"
        "}"

        ".btn:hover { background:#f0f0f0; }"

        ".btn:active {"
        "  transform:scale(0.96);"
        "  box-shadow:0 3px 6px rgba(0,0,0,0.3);"
        "}"

        ".titulo { font-weight:bold; font-size:22px; }"
        ".valor { font-size:20px; margin-top:6px; }"

        ".rojo { background:#ff6b6b !important; color:white !important; }"

        ".disabled { display:none !important; }"   /* NO SE MUESTRAN */
        "</style>";
}

inline String estiloConfiguracion()
{
  return "<style>"
    "body {"
    "  margin:0;"
    "  padding:30px;"
    "  font-family:Arial;"
    "  background:#74b9ff;"
    "  box-sizing:border-box;"
    "}"

    ".volver {"
    "  position:absolute;"
    "  top:20px;"
    "  left:20px;"
    "  font-size:26px;"
    "  text-decoration:none;"
    "  color:white;"
    "  background:#0984e3;"
    "  padding:14px 26px;"
    "  border-radius:14px;"
    "  box-shadow:0 6px 12px rgba(0,0,0,0.25);"
    "}"

    ".contenedor {"
    "  margin-top:110px;"
    "  background:white;"
    "  padding:25px;"
    "  border-radius:16px;"
    "  box-shadow:0 8px 16px rgba(0,0,0,0.25);"
    "}"

    "label {"
    "  font-size:22px;"
    "  font-weight:bold;"
    "  display:block;"
    "  margin-top:20px;"
    "}"

    "input {"
    "  font-size:22px;"
    "  padding:10px;"
    "  width:100%;"
    "  border-radius:10px;"
    "  border:1px solid #ccc;"
    "  margin-top:8px;"
    "}"

    ".guardar {"
    "  width:100%;"
    "  margin-top:30px;"
    "  font-size:26px;"
    "  padding:18px;"
    "  background:#0984e3;"
    "  color:white;"
    "  border:none;"
    "  border-radius:16px;"
    "  box-shadow:0 6px 12px rgba(0,0,0,0.25);"
    "}"

    ".guardar:active {"
    "  transform:scale(0.97);"
    "}"
    "</style>";
}

inline String htmlMovil(){
  return "<style>"
          "body { font-family: Arial; background:#f4f4f4; color:#222; padding:10px; }"
          ".value { font-size: 2rem; margin-bottom: 10px; }"
          "p, h3, label, input { font-size: 1.2rem; }"
          "input[type='number'], input[type='time'] { padding: 8px; width: 100%; max-width: 250px; font-size: 1.2rem; }"
          "input[type='submit'] { padding: 10px 20px; font-size: 1.2rem; margin-top: 10px; }"

          /* --- MODO MÓVIL --- */
          "@media (max-width: 600px) {"
          "  .value { font-size: 3rem; }"
          "  p, h3, label { font-size: 1.6rem; }"
          "  input[type='number'], input[type='time'] { font-size: 1.6rem; padding: 12px; }"
          "  input[type='submit'] { font-size: 1.6rem; padding: 14px 24px; }"
          "}"
          "</style>";
}

inline String htmlHeader(String titulo, String extraHead = "")
{
  String html = R"rawliteral(
<!DOCTYPE html><html lang="es">
<head>
  <meta charset="UTF-8">
)rawliteral";

  html += extraHead; // Aquí metemos refresh dinámico

  html += R"rawliteral(
  <style>
    body { font-family: Arial; background:#111; color:#fff; text-align:center; }
    h1 { margin-bottom: 10px; }
    .container { display:flex; justify-content:center; align-items:center; margin-top:30px; }
    .col { width:40%; }
    .separator { width:2px; height:120px; background:#444; margin:0 20px; }
    .value {
      font-size: clamp(1.2rem, 4vw, 2rem);
      font-weight: bold;
    }
    .title {
      font-size: clamp(0.9rem, 2.5vw, 1.2rem);
    }
    .temp { color:#ff4c29; }
    .hum { color:#4cd3ff; }
    .soil { color:#4cd3ff; }
    .status-ok { color:#4cff4c; }
    .status-bad { color:#ff4c29; }

    /* Tarjetas para sensores */
    .grid { 
      display: flex; 
      flex-wrap: wrap; 
      gap: 30px; 
      justify-content: center;
      margin-top: 30px;
    }

    .card { 
      background: #222; 
      border-radius: 10px; 
      padding: 20px;
      box-shadow: 0 2px 6px rgba(0,0,0,0.4); 
      width: 320px;   /* antes 260px */
    }

  </style>
</head>
<body>
)rawliteral";

  html += "<h1>" + titulo + "</h1>";
  return html;
}

inline String htmlFooter()
{
  return "</body></html>";
}
