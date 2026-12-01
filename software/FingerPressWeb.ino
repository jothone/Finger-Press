/*
  FINGER PRESS - versión WEB
  ESP32-WROOM-32 (38 pines)

  Qué hace distinto a la versión original:
  - Se conecta a tu WiFi y levanta un servidor web propio (no necesita
    internet, solo la red local).
  - Guarda en memoria cada ronda jugada (tecla, fuerza máxima, tiempo
    de reacción, involuntarias).
  - Expone una página web (para ver desde el celular) que:
      a) Muestra la tabla completa de resultados al terminar la sesión.
      b) Reproduce el sonido de "We Will Rock You" en el momento en que
         se detecta cada presión correcta (usando el parlante del
         celular, en vez del buzzer físico).

  CÓMO USARLO:
  1. Completa WIFI_SSID y WIFI_PASSWORD más abajo con los datos de tu red.
  2. Sube el código. Abre el Monitor Serial (115200) - apenas se conecte
     va a imprimir una dirección IP, por ejemplo: "Conectado! IP: 192.168.1.42"
  3. En el celular (conectado a la MISMA red WiFi), abre el navegador y
     entra a esa dirección, por ejemplo: http://192.168.1.42
  4. Dale play en la página, y empieza a jugar en el dispositivo.

  Pines (según tu esquemático real):
    FSR  : IO35, IO34, IO33, IO32, IO39
    LED  : IO25, IO26, IO27, IO14, IO13
    (ya no se usa el buzzer físico, el sonido sale del celular)
*/

#include <WiFi.h>
#include <WebServer.h>

// ---------------- WIFI ----------------
const char* WIFI_SSID     = "Ari";
const char* WIFI_PASSWORD = "arielita7";

WebServer server(80);

// ---------------- PINES ----------------
const int NUM_TECLAS = 5;
const int PIN_FSR[NUM_TECLAS] = {35, 34, 33, 32, 39};
const int PIN_LED[NUM_TECLAS] = {25, 26, 27, 14, 13};

// ---------------- AJUSTES ----------------
const int UMBRAL_EXTRA      = 60;
const int UMBRAL_INVOLUNT   = 60;

// Umbral individual por tecla (empieza igual a UMBRAL_EXTRA para todas,
// pero puedes subir el de una tecla específica si es muy sensible).
// Tecla 5 (FSR en IO39) subido a 150 porque marcaba muy sensible.
int umbralPorTecla[NUM_TECLAS] = {UMBRAL_EXTRA, UMBRAL_EXTRA, UMBRAL_EXTRA, UMBRAL_EXTRA, UMBRAL_EXTRA};

const unsigned long PAUSA_ENTRE_RONDAS_MS = 600;
const unsigned long TIEMPO_SOLTAR_MAX_MS  = 5000;
const bool MODO_DEBUG = false;

// Cuántas presiones correctas dura una sesión. Debe coincidir con
// TOTAL_PRESIONES_SESION en la página web (más abajo, dentro del HTML),
// para que el dispositivo físico y la pantalla de resumen terminen juntos.
const int TOTAL_PRESIONES_SESION = 20;
bool sesionTerminada = false;

// ---------------- VARIABLES DE JUEGO ----------------
int lineaBase[NUM_TECLAS];
int teclaObjetivo = -1;
int teclaAnterior = -1;
unsigned long numeroRonda = 0;

// Contador de "golpe de la canción" (0,1,2 -> TU,TU,CLAP y vuelve a 0).
// El celular lo consulta para saber qué sonido tocar a continuación.
volatile int golpeActual = 0;
volatile unsigned long eventoId = 0;   // se incrementa cada vez que hay un golpe nuevo que sonar

// ---------------- REGISTRO (para la tabla web) ----------------
struct Registro {
  unsigned long ronda;
  int tecla;
  int fuerzaMax;
  unsigned long reaccionMs;
  bool involuntaria[NUM_TECLAS];
};

const int MAX_REGISTROS = 200;   // suficiente para una sesión larga
Registro historial[MAX_REGISTROS];
int numRegistros = 0;

// ---------------- SENSORES ----------------
int leerFuerza(int i) {
  long suma = 0;
  for (int k = 0; k < 4; k++) suma += analogRead(PIN_FSR[i]);
  return (int)(suma / 4) - lineaBase[i];
}

void calibrar() {
  Serial.println("Calibrando... no toques las teclas");
  for (int i = 0; i < NUM_TECLAS; i++) {
    long suma = 0;
    for (int k = 0; k < 50; k++) {
      suma += analogRead(PIN_FSR[i]);
      delay(5);
    }
    lineaBase[i] = suma / 50;
  }
  Serial.println("Calibracion lista. Listo para usar!");
}

void apagarLeds() {
  for (int i = 0; i < NUM_TECLAS; i++) digitalWrite(PIN_LED[i], LOW);
}

void avisoListo() {
  for (int i = 0; i < NUM_TECLAS; i++) digitalWrite(PIN_LED[i], HIGH);
  delay(400);
  apagarLeds();
}

// ---------------- PÁGINA WEB (HTML + JS) ----------------
// Se genera una sola vez; el JS adentro consulta /estado y /historial
// periódicamente, y usa Web Audio API para sonar en el celular.
const char PAGINA_HTML[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>FingerPress</title>
<style>
  :root{
    --rosa:#ff6fb5;
    --morado:#9b6bff;
    --celeste:#5ec8ff;
    --rosa-suave:#ffd6ec;
    --fondo-a:#2a1b4d;
    --fondo-b:#4a1b6d;
    --texto:#ffffff;
    --texto-sub:#dcd1ff;
    --tarjeta:rgba(255,255,255,0.08);
    --borde:rgba(255,255,255,0.18);
  }
  *{box-sizing:border-box}
  body{
    margin:0;
    min-height:100vh;
    font-family:'Segoe UI',system-ui,-apple-system,sans-serif;
    background:linear-gradient(160deg, var(--fondo-a), var(--morado) 55%, var(--fondo-b));
    background-attachment:fixed;
    color:var(--texto);
    display:flex;
    flex-direction:column;
    align-items:center;
    padding:24px 16px 40px;
  }
  .pantalla{
    width:100%;
    max-width:480px;
    display:none;
    flex-direction:column;
    align-items:center;
    text-align:center;
    animation:aparecer .4s ease;
  }
  .pantalla.activa{display:flex}
  @keyframes aparecer{from{opacity:0;transform:translateY(10px)}to{opacity:1;transform:translateY(0)}}

  .logo{
    font-size:2.1rem;
    font-weight:800;
    background:linear-gradient(90deg, var(--rosa), var(--celeste));
    -webkit-background-clip:text;
    background-clip:text;
    color:transparent;
    margin-bottom:6px;
    letter-spacing:-0.02em;
  }
  .subt{color:var(--texto-sub);font-size:0.95rem;margin:0 0 28px;max-width:38ch}

  .btn-principal{
    border:none;
    border-radius:16px;
    padding:16px 28px;
    font-size:1.05rem;
    font-weight:700;
    color:#2a1b4d;
    background:linear-gradient(90deg, var(--rosa), var(--celeste));
    width:100%;
    cursor:pointer;
    box-shadow:0 8px 24px rgba(155,107,255,0.35);
    transition:transform .15s ease;
  }
  .btn-principal:active{transform:scale(0.97)}
  .btn-principal:disabled{opacity:0.5;cursor:not-allowed}

  .emoji-grande{font-size:3.4rem;margin-bottom:10px}

  /* ---- Pantalla 2: selección de canción ---- */
  .grid-canciones{
    display:grid;
    grid-template-columns:1fr 1fr;
    gap:14px;
    width:100%;
    margin-bottom:22px;
  }
  .tarjeta-cancion{
    background:var(--tarjeta);
    border:2px solid var(--borde);
    border-radius:16px;
    padding:16px 10px;
    display:flex;
    flex-direction:column;
    align-items:center;
    gap:8px;
    cursor:pointer;
    transition:border-color .15s ease, transform .15s ease;
  }
  .tarjeta-cancion:hover{transform:translateY(-2px)}
  .tarjeta-cancion.seleccionada{
    border-color:var(--rosa);
    background:rgba(255,111,181,0.18);
  }
  .tarjeta-cancion .icono{font-size:2rem}
  .tarjeta-cancion .nombre{font-size:0.82rem;font-weight:600;color:var(--texto)}

  .campo{
    width:100%;
    text-align:left;
    margin-bottom:16px;
  }
  .campo label{
    display:block;
    font-size:0.78rem;
    color:var(--texto-sub);
    margin-bottom:5px;
    text-transform:uppercase;
    letter-spacing:0.05em;
  }
  .campo input[type=file]{
    width:100%;
    color:var(--texto);
    background:var(--tarjeta);
    border:1px solid var(--borde);
    border-radius:10px;
    padding:10px;
    font-size:0.85rem;
  }

  /* ---- Pantalla 3: juego ---- */
  .estado-sonido{
    font-size:0.85rem;
    color:var(--texto-sub);
    margin-bottom:18px;
  }
  .progreso-wrap{
    width:100%;
    background:rgba(255,255,255,0.12);
    border-radius:999px;
    height:10px;
    margin-bottom:6px;
    overflow:hidden;
  }
  .progreso-barra{
    height:100%;
    width:0%;
    background:linear-gradient(90deg, var(--rosa), var(--morado), var(--celeste));
    border-radius:999px;
    transition:width .3s ease;
  }
  .progreso-texto{font-size:0.8rem;color:var(--texto-sub);margin-bottom:24px}

  table{width:100%;border-collapse:collapse;font-size:0.78rem;background:var(--tarjeta);border-radius:14px;overflow:hidden}
  th,td{padding:8px 4px;text-align:center;border-bottom:1px solid var(--borde)}
  th{color:var(--texto-sub);font-weight:600;font-size:0.72rem;text-transform:uppercase}
  .ok{color:#8fe8a0}
  .bad{color:#ff9d9d}

  /* ---- Pantalla 4: resumen ---- */
  .tarjeta-resumen{
    width:100%;
    background:var(--tarjeta);
    border:2px solid var(--borde);
    border-radius:18px;
    padding:22px;
    margin-bottom:10px;
  }
  .fila-resumen{
    display:flex;
    justify-content:space-between;
    padding:10px 0;
    border-bottom:1px solid var(--borde);
    font-size:0.92rem;
  }
  .fila-resumen:last-child{border-bottom:none}
  .fila-resumen .valor{font-weight:700;color:var(--celeste)}
</style>
</head>
<body>

  <!-- PANTALLA 1: bienvenida -->
  <section class="pantalla activa" id="pantalla1">
    <div class="emoji-grande">🎹</div>
    <div class="logo">FingerPress</div>
    <p class="subt">Rehabilitación de mano, un toque a la vez. Presiona el botón para comenzar tu sesión.</p>
    <button class="btn-principal" id="btnEmpezarSesion">Empieza tu sesión en FingerPress</button>
  </section>

  <!-- PANTALLA 2: elegir canción -->
  <section class="pantalla" id="pantalla2">
    <div class="logo" style="font-size:1.5rem">Elige tu canción</div>
    <p class="subt">Toca una canción de la lista o carga tu propio MP3 abajo.</p>

        <div class="grid-canciones" id="gridCanciones">
      <!-- ================================================================
          AQUÍ VAN LOS NOMBRES DE LAS 6 CANCIONES.
          Cambia solo el texto dentro de cada <div class="nombre">...</div>.
          El "data-archivo" es el nombre de archivo esperado dentro de la
          carpeta que configures en BIBLIOTECA_MUSICA (más abajo).
          El "data-inicio" es el segundo del MP3 en el que debe empezar
          a sonar (0 = desde el inicio).
      ================================================================= -->
      <div class="tarjeta-cancion" data-archivo="cuando_empezare_a_vivir.mp3" data-inicio="0">
        <div class="icono">🎵</div>
        <div class="nombre">¿Cuándo empezaré a vivir? - Enredados</div>
      </div>
      <div class="tarjeta-cancion" data-archivo="Hakuna_matata.mp3" data-inicio="5">
        <div class="icono">🎶</div>
        <div class="nombre">Hakuna Matata</div>
      </div>
      <div class="tarjeta-cancion" data-archivo="bajo_del_mar.mp3" data-inicio="0">
        <div class="icono">🎤</div>
        <div class="nombre">La Sirenita - Bajo del mar</div>
      </div>
      <div class="tarjeta-cancion" data-archivo="un_poco_loco.mp3" data-inicio="0">
        <div class="icono">🎧</div>
        <div class="nombre">Un poco loco</div>
      </div>
      <div class="tarjeta-cancion" data-archivo="cancion5.mp3" data-inicio="0">
        <div class="icono">🪩</div>
        <div class="nombre">Canción 5</div>
      </div>
      <div class="tarjeta-cancion" data-archivo="cancion6.mp3" data-inicio="0">
        <div class="icono">🎸</div>
        <div class="nombre">Canción 6</div>
      </div>
    </div>

    <div class="campo">
      <label>O carga tu propio archivo MP3</label>
      <input type="file" id="inputMp3" accept="audio/*">
    </div>

    <button class="btn-principal" id="btnIrAJuego" disabled>Continuar</button>
  </section>

  <!-- PANTALLA 3: juego / registro -->
  <section class="pantalla" id="pantalla3">
    <div class="logo" style="font-size:1.5rem">Sesión en curso</div>
    <p class="estado-sonido" id="estadoAudio">Toca "Activar sonido" para comenzar a registrar</p>
    <button class="btn-principal" id="btnActivar" style="margin-bottom:22px">Activar sonido</button>

    <div class="progreso-wrap"><div class="progreso-barra" id="barraProgreso"></div></div>
    <p class="progreso-texto" id="textoProgreso">0 / 20 presiones</p>

    <table>
      <thead>
        <tr><th>Ronda</th><th>Tecla</th><th>Fuerza max</th><th>Reacción (ms)</th><th>Involuntarias</th></tr>
      </thead>
      <tbody id="tbody"></tbody>
    </table>
  </section>

  <!-- PANTALLA 4: resumen final -->
  <section class="pantalla" id="pantalla4">
    <div class="emoji-grande">🎉</div>
    <div class="logo" style="font-size:1.4rem">¡Sesión de rehabilitación completada!</div>
    <p class="subt">Este es el resumen de tu sesión de hoy.</p>

    <div class="tarjeta-resumen">
      <div class="fila-resumen"><span>Rondas jugadas</span><span class="valor" id="resRondas">-</span></div>
      <div class="fila-resumen"><span>Fuerza promedio</span><span class="valor" id="resFuerza">-</span></div>
      <div class="fila-resumen"><span>Tiempo de reacción promedio</span><span class="valor" id="resReaccion">-</span></div>
      <div class="fila-resumen"><span>Presiones involuntarias totales</span><span class="valor" id="resInvol">-</span></div>
    </div>

    <button class="btn-principal" id="btnDetenerMusica" style="margin-bottom:14px;background:rgba(255,255,255,0.12);color:#fff;box-shadow:none">⏸ Detener música</button>
    <button class="btn-principal" id="btnNuevaSesion">Iniciar nueva sesión</button>
  </section>

<script>
/* =====================================================================
   BIBLIOTECA DE MÚSICA
   Pon aquí la ruta/URL donde están tus archivos MP3 (por ejemplo una
   carpeta servida en tu red local, o una URL pública). Debe terminar
   en "/". Los nombres de archivo de cada tarjeta de canción (arriba,
   en el HTML) se unen a esta ruta.
   Ejemplo: "http://192.168.1.50:8000/musica/"
===================================================================== */
const BIBLIOTECA_MUSICA = "http://172.20.10.3:8000/";

const TOTAL_PRESIONES_SESION = 20;
const DURACION_TRAMO_SEG = 1.5;

let pantallaActual = 1;
let archivoListo = false;
let urlCancionElegida = null;
let inicioCancionSeg = 0;   // segundo en el que arranca la canción elegida
let ultimoEvento = -1;
let tiempoActual = 0;
let presionesContadas = 0;
let sesionTerminada = false;
let sumaFuerza = 0, sumaReaccion = 0, sumaInvol = 0;

const mostrarPantalla = (n) => {
  document.querySelectorAll('.pantalla').forEach(p => p.classList.remove('activa'));
  document.getElementById('pantalla' + n).classList.add('activa');
  pantallaActual = n;
}

document.getElementById('btnEmpezarSesion').addEventListener('click', () => mostrarPantalla(2));

document.querySelectorAll('.tarjeta-cancion').forEach(tarjeta => {
  tarjeta.addEventListener('click', () => {
    document.querySelectorAll('.tarjeta-cancion').forEach(t => t.classList.remove('seleccionada'));
    tarjeta.classList.add('seleccionada');
    const archivo = tarjeta.getAttribute('data-archivo');
    urlCancionElegida = BIBLIOTECA_MUSICA + archivo;
    inicioCancionSeg = parseFloat(tarjeta.getAttribute('data-inicio')) || 0;
    archivoListo = true;
    document.getElementById('btnIrAJuego').disabled = false;
  });
});

document.getElementById('inputMp3').addEventListener('change', (e) => {
  const archivo = e.target.files[0];
  if (!archivo) return;
  document.querySelectorAll('.tarjeta-cancion').forEach(t => t.classList.remove('seleccionada'));
  urlCancionElegida = URL.createObjectURL(archivo);
  inicioCancionSeg = 0;   // un archivo cargado manualmente siempre empieza desde el inicio
  archivoListo = true;
  document.getElementById('btnIrAJuego').disabled = false;
});

document.getElementById('btnIrAJuego').addEventListener('click', () => {
  const audioEl = document.getElementById('reproductorOculto') || crearReproductor();
  audioEl.src = urlCancionElegida;
  mostrarPantalla(3);
});

const crearReproductor = () => {
  const audioEl = document.createElement('audio');
  audioEl.id = 'reproductorOculto';
  audioEl.style.display = 'none';
  document.body.appendChild(audioEl);
  return audioEl;
}

document.getElementById('btnActivar').addEventListener('click', async () => {
  const audioEl = document.getElementById('reproductorOculto');
  if (!audioEl) {
    document.getElementById('estadoAudio').textContent = 'Primero elige una canción';
    return;
  }
  tiempoActual = inicioCancionSeg;
  audioEl.currentTime = inicioCancionSeg;
  try {
    await audioEl.play();
    audioEl.pause();
    document.getElementById('estadoAudio').textContent = 'Sonido activado — ¡comienza a presionar!';
  } catch (e) {
    document.getElementById('estadoAudio').textContent = 'No se pudo activar el audio: ' + e.message;
  }
});

let idPausaPendiente = null;

const avanzarTramo = () => {
  const audioEl = document.getElementById('reproductorOculto');
  if (!audioEl) return;

  // Si había un tramo anterior esperando para pausar, lo cancelamos:
  // así nunca hay dos temporizadores compitiendo entre sí.
  if (idPausaPendiente !== null) {
    clearTimeout(idPausaPendiente);
    idPausaPendiente = null;
  }

  audioEl.currentTime = tiempoActual;
  audioEl.play();
  tiempoActual += DURACION_TRAMO_SEG;

  idPausaPendiente = setTimeout(() => {
    audioEl.pause();
    idPausaPendiente = null;
  }, DURACION_TRAMO_SEG * 1000);
}

const actualizarProgreso = () => {
  const pct = Math.min(100, (presionesContadas / TOTAL_PRESIONES_SESION) * 100);
  document.getElementById('barraProgreso').style.width = pct + '%';
  document.getElementById('textoProgreso').textContent = presionesContadas + ' / ' + TOTAL_PRESIONES_SESION + ' presiones';
}

const mostrarResumen = () => {
  const rondas = presionesContadas;
  document.getElementById('resRondas').textContent = rondas;
  document.getElementById('resFuerza').textContent = rondas > 0 ? (sumaFuerza / rondas).toFixed(0) : '-';
  document.getElementById('resReaccion').textContent = rondas > 0 ? (sumaReaccion / rondas).toFixed(0) + ' ms' : '-';
  document.getElementById('resInvol').textContent = sumaInvol;

  // Al terminar la sesión dejamos que la canción siga sonando libre
  // (sin cortarse en tramos) hasta que se detenga manualmente abajo.
  if (idPausaPendiente !== null) {
    clearTimeout(idPausaPendiente);
    idPausaPendiente = null;
  }
  const audioEl = document.getElementById('reproductorOculto');
  if (audioEl) audioEl.play();

  mostrarPantalla(4);
}

document.getElementById('btnDetenerMusica').addEventListener('click', () => {
  const audioEl = document.getElementById('reproductorOculto');
  const boton = document.getElementById('btnDetenerMusica');
  if (!audioEl) return;
  if (audioEl.paused) {
    audioEl.play();
    boton.textContent = '⏸ Detener música';
  } else {
    audioEl.pause();
    boton.textContent = '▶ Reanudar música';
  }
});

document.getElementById('btnNuevaSesion').addEventListener('click', async () => {
  // avisa al ESP32 que reinicie su contador de rondas y vuelva a jugar
  try { await fetch('/reiniciar'); } catch (e) {}

  presionesContadas = 0;
  sumaFuerza = 0; sumaReaccion = 0; sumaInvol = 0;
  sesionTerminada = false;
  ultimoEvento = -1;
  tiempoActual = 0;
  inicioCancionSeg = 0;
  archivoListo = false;
  urlCancionElegida = null;
  document.querySelectorAll('.tarjeta-cancion').forEach(t => t.classList.remove('seleccionada'));
  document.getElementById('btnIrAJuego').disabled = true;
  document.getElementById('tbody').innerHTML = '';
  actualizarProgreso();
  mostrarPantalla(1);
});

const consultarEstado = async () => {
  if (pantallaActual !== 3 || sesionTerminada) return;
  try {
    const r = await fetch('/estado');
    const j = await r.json();
    if (j.eventoId !== ultimoEvento) {
      ultimoEvento = j.eventoId;
      if (ultimoEvento > 0) avanzarTramo();
    }
  } catch (e) {}
}

const consultarHistorial = async () => {
  if (pantallaActual !== 3 || sesionTerminada) return;
  try {
    const r = await fetch('/historial');
    const j = await r.json();

    presionesContadas = j.length;
    sumaFuerza = 0; sumaReaccion = 0; sumaInvol = 0;
    for (const row of j) {
      sumaFuerza += row.fuerza;
      sumaReaccion += row.reaccion;
      sumaInvol += row.inv.filter(Boolean).length;
    }
    actualizarProgreso();

    const tbody = document.getElementById('tbody');
    tbody.innerHTML = '';
    for (const row of [...j].reverse()) {
      const invol = row.inv.map((v, idx) => v ? `T${idx+1}` : null).filter(Boolean).join(', ') || '-';
      const tr = document.createElement('tr');
      tr.innerHTML = `<td>${row.ronda}</td><td>${row.tecla}</td><td>${row.fuerza}</td><td>${row.reaccion}</td><td class="${row.inv.some(Boolean) ? 'bad' : 'ok'}">${invol}</td>`;
      tbody.appendChild(tr);
    }

    if (presionesContadas >= TOTAL_PRESIONES_SESION && !sesionTerminada) {
      sesionTerminada = true;
      mostrarResumen();
    }
  } catch (e) {}
}

setInterval(consultarEstado, 120);
setInterval(consultarHistorial, 1500);
</script>
</body>
</html>
)HTML";
// ---------------- RUTAS DEL SERVIDOR ----------------
void manejarRaiz() {
  server.send_P(200, "text/html", PAGINA_HTML);
}

void manejarEstado() {
  String json = "{\"eventoId\":" + String(eventoId) + ",\"golpe\":" + String(golpeActual) + "}";
  server.send(200, "application/json", json);
}

void manejarReiniciar() {
  numeroRonda = 0;
  numRegistros = 0;
  eventoId = 0;
  golpeActual = 0;
  teclaAnterior = -1;
  sesionTerminada = false;
  apagarLeds();
  server.send(200, "application/json", "{\"ok\":true}");
}

void manejarHistorial() {
  // Construimos el JSON en un buffer fijo con snprintf en vez de
  // concatenar muchos String pequeños: eso fragmentaba la memoria del
  // ESP32 y, tras ~20 rondas, provocaba un reinicio del chip a mitad
  // de sesión (se veía como los 5 LEDs encendidos de golpe, que en
  // realidad es el aviso de arranque de setup() corriendo de nuevo).
  static char buffer[4096];
  int pos = 0;
  pos += snprintf(buffer + pos, sizeof(buffer) - pos, "[");

  for (int i = 0; i < numRegistros && pos < (int)sizeof(buffer) - 150; i++) {
    Registro &r = historial[i];
    pos += snprintf(buffer + pos, sizeof(buffer) - pos,
      "%s{\"ronda\":%lu,\"tecla\":%d,\"fuerza\":%d,\"reaccion\":%lu,\"inv\":[%s,%s,%s,%s,%s]}",
      (i > 0 ? "," : ""),
      r.ronda, r.tecla, r.fuerzaMax, r.reaccionMs,
      r.involuntaria[0] ? "true" : "false",
      r.involuntaria[1] ? "true" : "false",
      r.involuntaria[2] ? "true" : "false",
      r.involuntaria[3] ? "true" : "false",
      r.involuntaria[4] ? "true" : "false");
  }
  pos += snprintf(buffer + pos, sizeof(buffer) - pos, "]");

  server.send(200, "application/json", buffer);
}

// ---------------- RONDA DE JUEGO ----------------
void jugarRonda() {
  do {
    teclaObjetivo = random(0, NUM_TECLAS);
  } while (teclaObjetivo == teclaAnterior);
  teclaAnterior = teclaObjetivo;

  apagarLeds();
  digitalWrite(PIN_LED[teclaObjetivo], HIGH);

  int fuerzaMax = 0;
  bool involuntaria[NUM_TECLAS] = {false};
  bool presionada = false;
  unsigned long tInicio = millis();

  while (!presionada) {
    server.handleClient();   // sigue atendiendo al celular mientras espera
    for (int i = 0; i < NUM_TECLAS; i++) {
      int f = leerFuerza(i);
      if (i == teclaObjetivo) {
        if (f > umbralPorTecla[i]) presionada = true;
        if (f > fuerzaMax) fuerzaMax = f;
      } else if (f > umbralPorTecla[i]) {
        involuntaria[i] = true;
      }
    }
    delay(5);
  }
  unsigned long tReaccion = millis() - tInicio;

  // avisar al celular que suene el siguiente golpe de la canción
  eventoId++;
  golpeActual = (golpeActual + 1) % 3;

  unsigned long tSoltar = millis();
  while (millis() - tSoltar < TIEMPO_SOLTAR_MAX_MS) {
    server.handleClient();
    for (int i = 0; i < NUM_TECLAS; i++) {
      int f = leerFuerza(i);
      if (i == teclaObjetivo) {
        if (f > fuerzaMax) fuerzaMax = f;
      } else if (f > umbralPorTecla[i]) {
        involuntaria[i] = true;
      }
    }
    if (leerFuerza(teclaObjetivo) < umbralPorTecla[teclaObjetivo] / 2) break;
    delay(5);
  }

  digitalWrite(PIN_LED[teclaObjetivo], LOW);

  numeroRonda++;
  if (numRegistros < MAX_REGISTROS) {
    Registro &r = historial[numRegistros];
    r.ronda = numeroRonda;
    r.tecla = teclaObjetivo + 1;
    r.fuerzaMax = fuerzaMax;
    r.reaccionMs = tReaccion;
    for (int i = 0; i < NUM_TECLAS; i++) r.involuntaria[i] = involuntaria[i];
    numRegistros++;
  }

  Serial.print(numeroRonda); Serial.print(",");
  Serial.print(teclaObjetivo + 1); Serial.print(",");
  Serial.print(fuerzaMax); Serial.print(",");
  Serial.println(tReaccion);

  delay(PAUSA_ENTRE_RONDAS_MS);
}

// ---------------- SETUP / LOOP ----------------
void setup() {
  Serial.begin(115200);
  delay(500);

  for (int i = 0; i < NUM_TECLAS; i++) {
    pinMode(PIN_LED[i], OUTPUT);
    digitalWrite(PIN_LED[i], LOW);
    pinMode(PIN_FSR[i], INPUT);
  }

  analogReadResolution(12);
  randomSeed(esp_random());

  Serial.print("Conectando a WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Conectado! IP: ");
  Serial.println(WiFi.localIP());
  Serial.println("Abre esa direccion en el navegador del celular.");

  server.on("/", manejarRaiz);
  server.on("/estado", manejarEstado);
  server.on("/historial", manejarHistorial);
  server.on("/reiniciar", manejarReiniciar);
  server.begin();

  calibrar();
  avisoListo();
}

void loop() {
  server.handleClient();

  if (sesionTerminada) {
    // Sesión completa: dejamos los 5 LEDs fijos encendidos como aviso
    // y ya no jugamos más rondas, pero seguimos atendiendo la web para
    // que la pantalla de resumen pueda seguir leyendo /historial.
    for (int i = 0; i < NUM_TECLAS; i++) digitalWrite(PIN_LED[i], HIGH);
    return;
  }

  if (numeroRonda >= TOTAL_PRESIONES_SESION) {
    sesionTerminada = true;
    return;
  }

  jugarRonda();
}