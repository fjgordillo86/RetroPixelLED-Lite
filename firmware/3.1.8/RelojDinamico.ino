// ====================================================================
//  RELOJ DINÁMICO — bucle (pestaña nueva del sketch: RelojDinamico.ino)
//
//  Sigue el mismo "patrón" que mostrarRelojLite(): se queda en el bucle
//  clockDuration segundos atendiendo botón, IR, servidor web y marquesina
//  TCP, y sale si se abre el menú, entra el temporizador de sueño o alguien
//  pide interrumpir. Así se reutilizan tal cual todos los sitios que ya
//  llaman al reloj (modo solo reloj, reloj cada N GIFs, etc.).
// ====================================================================

static unsigned long rdSalidaMs  = 0;   // cuándo salimos la última vez
static int           rdCaraVista = -1;  // qué cara se estaba mostrando
static int           rdRotIdx    = -1;  // cara actual en modo "rotar"
static unsigned long rdRotDesde  = 0;   // cuándo se eligió

// Caras que participan en Aleatoria/Rotar (dynMask; vacía = todas)
static bool dynCaraActiva(int idx) {
    uint32_t m = dynMask & RD_MASK_TODAS;
    if (m == 0) return true;
    return (m >> idx) & 1UL;
}
static int dynContarActivas() {
    int n = 0;
    for (int i = 0; i < RD_NUM_CARAS; i++) if (dynCaraActiva(i)) n++;
    return n;
}
// Aleatoria: una cara activa al azar, distinta de la anterior si hay más de una
static int dynElegirAleatoria(int excluir) {
    const bool evitar = (dynContarActivas() > 1);
    int validas = 0;
    for (int i = 0; i < RD_NUM_CARAS; i++) if (dynCaraActiva(i) && !(evitar && i == excluir)) validas++;
    if (validas == 0) return 0;
    int k = random(validas);
    for (int i = 0; i < RD_NUM_CARAS; i++) {
        if (!dynCaraActiva(i) || (evitar && i == excluir)) continue;
        if (k-- == 0) return i;
    }
    return 0;
}
// Rotar: la siguiente cara activa a partir de 'desde'
static int dynSiguienteActiva(int desde) {
    for (int k = 1; k <= RD_NUM_CARAS; k++) {
        int i = (desde + k) % RD_NUM_CARAS;
        if (dynCaraActiva(i)) return i;
    }
    return desde;
}

int siguienteDynRot(int actual) {
    for (int i = 0; i < DYN_ROT_NUM; i++) {
        if (dynRotOpciones[i] > actual) return dynRotOpciones[i];
    }
    return dynRotOpciones[0];
}

void sincronizarRelojDinamico() {
    relojDinamico = (relojTipo == 1) ? dynTema : 0;
}

// relojDinamico: 0 = desactivado (reloj Lite), 1..RD_NUM_CARAS = cara + 1
void mostrarRelojDinamico(bool conTransicion) {
    (void)conTransicion;   // la transición de partículas es del reloj Lite
    if (!display) return;
    if (arcadeEnable > 0 && estadoActual == ESTADO_ARCADE) return;

    int idx = relojDinamico - 1;
    const int modoEntrada = dynModo;
    if (dynModo != 0 && RD_NUM_CARAS > 1) {
        const bool reentrada = (rdCaraVista >= 0) && (millis() - rdSalidaMs < 1500UL);
        if (dynModo == 1) {                                  // aleatoria: una distinta cada vez que aparece el reloj
            if (reentrada) idx = rdCaraVista;
            else { idx = dynElegirAleatoria(rdCaraVista); }
        } else {                                             // rotar: la siguiente cara cada dynRotMin minutos
            if (rdRotIdx < 0) { rdRotIdx = dynCaraActiva(idx) ? idx : dynSiguienteActiva(idx); rdRotDesde = millis(); }
            if (millis() - rdRotDesde >= (unsigned long)dynRotMin * 60000UL) { rdRotIdx = dynSiguienteActiva(rdRotIdx); rdRotDesde = millis(); }
            idx = rdRotIdx;
        }
    }
    if (idx < 0 || idx >= RD_NUM_CARAS) idx = 0;
    interrumpirReproduccion = false;

    struct tm t;
    if (!getLocalTime(&t)) return;

    // Con DOUBLE_BUFF=1 el motor repinta la escena completa (2 frames tras
    // cada cambio). Misma condición que usa setup() para activar el buffer doble.
    const bool doble = (doubleBuff == 1) && (arcadeEnable == 0) && (transitionEnable != 1);

    // En modo "solo reloj" el bucle principal vuelve a llamarnos cada
    // clockDuration segundos: si es una re-entrada inmediata y la pantalla
    // sigue siendo nuestra, NO reiniciamos la escena (el fontanero no salta).
    const bool continuar = (rdCaraVista == idx) && (millis() - rdSalidaMs < 1500UL);
    if (!continuar) {
        rdIniciar(idx, t.tm_hour, t.tm_min, t.tm_sec, offset, PANEL_RES_X * panelChain, doble);
        display->flipDMABuffer();
        rdCaraVista = idx;
    }

    unsigned long startTime = millis();
    while (millis() - startTime < (clockDuration * 1000UL) && !interrumpirReproduccion) {

        gestionarBotonMenu();
        leerControlRemoto();
        server.handleClient();
        verificarMarquesinaTCP();

        if (isSleeping || estadoActual != ESTADO_GIFS) {
            interrumpirReproduccion = true;
            rdCaraVista = -1;               // el menú/otro modo pisa la pantalla
            break;
        }

        // Si desde la PWA/OSD cambian de cara (o la desactivan), salimos ya
        // y el bucle principal volverá a entrar con la nueva configuración.
        if (relojDinamico == 0 || dynModo != modoEntrada || (dynModo == 0 && relojDinamico != idx + 1)) { rdCaraVista = -1; break; }
        if (dynModo == 2 && (millis() - rdRotDesde) >= (unsigned long)dynRotMin * 60000UL) break;   // toca rotar a la siguiente cara

        if (!getLocalTime(&t)) break;

        if (rdActualizar(t.tm_hour, t.tm_min, t.tm_sec, millis()))
            display->flipDMABuffer();

        delay(10);
    }
    rdSalidaMs = millis();
}
