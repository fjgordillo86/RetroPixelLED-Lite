#include <WiFi.h>
#include <time.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Preferences.h>  
#include <vector>
#include "SD.h"      
#include "AnimatedGIF.h"  
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <Update.h>
#include <WiFiClientSecure.h>
#include <WebServer.h>
#include <ESP32FtpServer.h>
#include <IRremote.hpp>
#include <ESPmDNS.h>
#include "fuente8pt7b_Bold.h"
#include "fuente8pt7b_Light.h"
#include "fuente8pt7b_Regular.h"
#include "fuente8pt7b_SemiBold.h"
#include "RelojDinamico.h"

// ====================================================================
//                     CONSTANTES & FIRMWARE LITE
// ==================================================================== 

//                        MEJORAS IMPLEMENTADAS

// - Fix fuga de RAM.
// - Ajustar potencia señal WiFi.

#define FIRMWARE_VERSION "3.2.0" 
#define CURRENT_VERSION_NUM 320 // Versión numérica para comparar (2.1.0 -> 210)
#define GITHUB_VERSION_URL "https://github.com/fjgordillo86/RetroPixelLED-Lite/raw/refs/heads/main/docs/version.json"
#define GITHUB_RAW_BASE_URL "https://raw.githubusercontent.com/fjgordillo86/RetroPixelLED-Lite/main/Contenido%20SD/idioma/"
#define GITHUB_WEB_URL "https://raw.githubusercontent.com/fjgordillo86/RetroPixelLED-Lite/main/Contenido%20SD/web/index.htm.gz"
#define WEB_DIR        "/web"
#define WEB_FILE       "/web/index.htm.gz"
#define WEB_FILE_TMP   "/web/index.htm.gz.tmp"
#define WEB_FILE_BAK   "/web/index.htm.gz.bak"
#define CONFIG_FILE "/config.ini"
#define DB_MIN_BLOQUE 50000      // bloque contiguo mínimo libre tras begin() para mantener Double Buffer

// --- PINES HUB75 ---
#define CLK_PIN       16
#define OE_PIN        15
#define LAT_PIN       4
#define A_PIN         33
#define B_PIN         32
#define C_PIN         22
#define D_PIN         17
#define E_PIN         -1 
#define R1_PIN        25
#define G1_PIN        26
#define B1_PIN        27
#define R2_PIN        14
#define G2_PIN        12
#define B2_PIN        13

// --- PINES SPI SD (Nativos VSPI) ---
#define SD_CS_PIN     5   
#define VSPI_MISO     19
#define VSPI_MOSI     23
#define VSPI_SCLK     18

// --- CONFIGURACIÓN DE LAS DIMENSIONES DEL PANEL ---
const int PANEL_RES_X = 64; // Ancho de un solo panel
const int PANEL_RES_Y = 32; // Alto de un solo panel
#define MATRIX_HEIGHT PANEL_RES_Y 

// --- CONFIGURACIÓN DEL BOTÓN DE MENÚ ---
#define PIN_BOTON_MENU 21

// --- CONFIGURACIÓN DEL IR ---
#define IR_RECEIVE_PIN 34


// ====================================================================
//                     VARIABLES GLOBALES LITE
// ====================================================================
AnimatedGIF gif;
MatrixPanel_I2S_DMA *display = nullptr; 
File FSGifFile;

// Variables de Configuración (Valores por defecto seguros)
bool wifiEnable = false;
bool wifiDebeEstarActivo = false;
bool rutasRegistradas = false;
bool mostrarIP = false;
char wifi_ssid[64] = "";
char wifi_pass[64] = "";
char time_zone[64] = "CET-1CEST,M3.5.0,M10.5.0/3";

int modoVisual = 0; // 0 = GIFs, 1 = Solo Reloj
int panelChain = 2;
char colorOrder[4] = "RGB";
int offset = 0;       // origen X de dibujo
bool doubleBuffActivo = false;   // estado REAL del Double Buffer tras begin()
int panelW = 128;     // ancho visible total (PANEL_RES_X * panelChain)
int brightness = 40;
int i2sSpeed = 2;
int refreshMin = 120;
int latchBlank = 1;
int doubleBuff = 0;
int sdSpeed = 10; // MHz: 4, 10, 20 o 25
const int sdSpeedOpciones[] = {4, 10, 20, 25};
const int SD_SPEED_NUM = 4;
int gifDelayPct = 150;   // 25..400, 100 = velocidad real del GIF (mayor = más lento)
int clkPhase = 0;   // 0=false (actual), 1=true
int driverIdx = 0;  // índice en driverNombres[]
const char* const driverNombres[] = {"SHIFTREG","FM6124","FM6126A","ICN2038S","MBI5124","SM5266P","DP3246"};
const int DRIVER_NUM = 7;

int driverIndiceDesdeTexto(const String& t) {
    for (int k = 0; k < DRIVER_NUM; k++) if (t.equalsIgnoreCase(driverNombres[k])) return k;
    return 0; // desconocido -> SHIFTREG
}

// --- Potencia de transmisión WiFi (dBm) ---
const int wifiTxOpciones[] = {8, 11, 13, 15, 17, 19};   // 8 = 8.5 dBm, 19 = 19.5 dBm (máximo)
const char* const wifiTxEtiquetas[] = {"8.5", "11", "13", "15", "17", "19.5"};
const wifi_power_t wifiTxEnum[] = {WIFI_POWER_8_5dBm, WIFI_POWER_11dBm, WIFI_POWER_13dBm,
                                   WIFI_POWER_15dBm, WIFI_POWER_17dBm, WIFI_POWER_19_5dBm};
const int WIFI_TX_NUM = 6;
int wifiTxPower = 13;

int wifiTxIndice(int v) {
    for (int k = 0; k < WIFI_TX_NUM; k++) if (wifiTxOpciones[k] == v) return k;
    return 2;   // valor no válido -> 13 dBm
}

char idiomaActivo[8] = "ES";

bool explEnable = false;
int clockEnable = 0;
int randomMode = 1;
int autoClockInt = 5;
int clockDuration = 10;
int clockStyle = 2;
int relojTipo = 0; 
int dynTema   = 1;
int relojDinamico = 0;
int dynModo = 0;         // 0 = fija, 1 = aleatoria, 2 = rotar
int dynRotMin = 15;      // minutos entre caras en modo rotar
uint32_t dynMask = 0xFFFFFFFFUL;   // bit i = RD_CARAS[i] participa en Aleatoria/Rotar (0 = todas)
#define RD_MASK_TODAS ((1UL << RD_NUM_CARAS) - 1UL)   // válido mientras haya menos de 32 caras
const int dynRotOpciones[] = {5, 15, 30, 60, 120};   // minutos
const int DYN_ROT_NUM = sizeof(dynRotOpciones) / sizeof(dynRotOpciones[0]);
int transitionEnable = 0;
uint32_t clockColor = 0xFF0055;
char clockBg[32] = "";          // nombre del BMP dentro de /relojes/imagenes ("" = sin fondo)
int  clockPos    = 1;           // 0 = izquierda, 1 = centro, 2 = derecha
const int CLOCK_MARGEN = 4;     // margen en px para izquierda/derecha
#define MAX_FONDOS 24
std::vector<String> listaFondos;
volatile bool relojReiniciar = false;
unsigned long ultimaSalidaReloj = 0;
bool salidaPorTiempoReloj = false;

int arcadeEnable = 0;
char replayOS_IP[16] = ""; 
char replayOS_Token[10] = "";
static String ultimoJuegoCargado = "";
static int replayOSFallosConsecutivos = 0;
static unsigned long replayOSIntervaloActual = 3000;

bool textEnable = false;
String textoScrollMsg = "";
String textoScrollMsgProcesado = "";
uint16_t textoScrollAnchoCache = 0;
uint32_t textoScrollColor = 0xFFFFFF;
int textoScrollVelocidad = 30;
int textoScrollX = 0;
int textoScrollAncho = 0;
unsigned long textoScrollUltimoPaso = 0;
const GFXfont* textoScrollFuente = &fuente8pt7b_Bold;

// --- Efectos de entrada del texto ---
#define TXT_FX_SCROLL   0
#define TXT_FX_SUBIR    1
#define TXT_FX_LETRAS   2
#define TXT_FX_FUNDIDO  3
#define TXT_FX_LLUVIA   4
uint8_t  textoEfecto  = TXT_FX_SCROLL;
uint16_t textoPausaMs = 3000;
uint8_t  textoFuenteIdx = 0;   // 0=bold 1=light 2=regular 3=semibold (para poder guardarla)

bool timerEnable = false;
int hOn = 9, mOn = 0;    // Hora de encendido (por defecto 09:00)
int hOff = 23, mOff = 0; // Hora de apagado (por defecto 23:00)
bool isSleeping = false;
bool manualOverride = false; // Controla si se despertó con el botón

unsigned long gifCachePosition = 0;
int gifsPlayed = 0;
int gifsDesdeTexto = 0;     // GIFs reproducidos desde la última vez que se mostró el texto
int autoTextInt = 0;        // cada cuántos GIFs se muestra el texto (0 = nunca)
int textDuration = 10;      // segundos que se muestra el texto
int x_offset = 0;
int y_offset = 0;
const char* ntpServer = "pool.ntp.org";
WebServer server(80);
WiFiServer tcpServer(8888);

// Variables de estado y Navegación OSD
bool confiAppEnable = true;
enum EstadoSistema {
    ESTADO_GIFS,
    ESTADO_ARCADE,
    ESTADO_TEXTO,
    ESTADO_CONFIG_APP,
    ESTADO_MENU_PRINCIPAL,
    ESTADO_SUBMENU_PLAYLIST,
    ESTADO_SUBMENU_REPRODUCCION,
    ESTADO_SUBMENU_BRILLO,
    ESTADO_SUBMENU_RELOJ,
    ESTADO_SUBMENU_RELOJ_LITE,
    ESTADO_SUBMENU_RELOJ_DIN,
    ESTADO_SUBMENU_TIEMPO,
    ESTADO_SUBMENU_WIFI,
    ESTADO_SUBMENU_TEMPORIZADOR,
    ESTADO_SUBMENU_TEXTO,
    ESTADO_SUBMENU_AVANZADO,
    ESTADO_SUBMENU_MAPEADO_IR,
    ESTADO_SUBMENU_ACTUALIZACION,
    ESTADO_SUBMENU_FTP,
    ESTADO_SUBMENU_IDIOMA
};


EstadoSistema estadoActual = ESTADO_GIFS;


// Variables de Navegación
int cursorPrincipal = 0; // Posición de la flecha en el menú principal
int cursorSubmenu = 0;   // Posición de la flecha dentro de los submenús
bool requiereReinicio = false; // Se activará si tocamos ajustes Avanzados
bool confirmadoLargo = false;      // Disparo a 1s
bool confirmadoExtraLargo = false; // Disparo a 4s
bool botonPresionado = false;
bool bloqueoPostSalida = false;
unsigned long tiempoPresionado = 0;
unsigned long ultimoIncremento = 0;
bool saliendoAGifs = false;
bool menuNeedsRedraw = false;

// Variables del sistema de guardado en memoria
char playlistActiva[128] = "";
bool interrumpirReproduccion = false;
volatile bool cambioModoPendiente = false;
bool modoMantenimiento = false;

// Variables de idioma
JsonDocument idiomaDoc; 
bool idiomaCargado = false;

// Variables FTP
FtpServer ftpSrv;

// Variables de lectura dinámica
std::vector<String> listaPlaylists;
std::vector<String> listaIdiomas;

// Variables de Clima
int weatherEnable = 0;
char weatherCustomMsg[32] = "";
char weatherCity[64] = "";
char weatherKey[48] = "";
int weatherInterval = 60; // En minutos
float currentTemp = 0.0;
int weatherConditionCode = 0;
bool isNight = false;
unsigned long lastWeatherUpdate = 0;
bool weatherDataReady = false;

// Iconos 8x8 píxeles
const uint8_t icon_sun[] PROGMEM = {0x00, 0x3c, 0x7e, 0x7e, 0x7e, 0x7e, 0x3c, 0x00};
const uint8_t icon_cloud[] PROGMEM = {0x00, 0x00, 0x1c, 0x3f, 0x7f, 0x7f, 0x00, 0x00};
const uint8_t icon_rain[] PROGMEM = {0x1c, 0x3f, 0x7f, 0x7f, 0x22, 0x44, 0x22, 0x00};
const uint8_t icon_snow[] PROGMEM = {0x24, 0x00, 0xbd, 0x3c, 0x3c, 0xbd, 0x00, 0x24};
const uint8_t icon_storm[] PROGMEM = {0x1c, 0x3f, 0x7f, 0x1c, 0x1c, 0x08, 0x10, 0x00};
const uint8_t icon_fog[] PROGMEM = {0x00, 0x3e, 0x00, 0x7f, 0x00, 0x1c, 0x3e, 0x00};
const uint8_t icon_moon[] PROGMEM = {0x1c, 0x38, 0x70, 0x70, 0x70, 0x38, 0x1c, 0x00};

// --- CONFIGURACIÓN RELOJ ---
const uint8_t font5x8[11][5] PROGMEM = {
  {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
  {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
  {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
  {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
  {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
  {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
  {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
  {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
  {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
  {0x06, 0x49, 0x49, 0x29, 0x1E}, // 9
  {0x00, 0x36, 0x36, 0x00, 0x00}  // :
};

// Variables de control de color para el Reloj
uint32_t parseHexColor(String hex) {
  if (hex.startsWith("#")) hex.remove(0, 1);
  if (hex.length() != 6) return 0xFF0055;
  return strtoul(hex.c_str(), NULL, 16);
}

struct PresetColor {
    const char* nombre;
    uint32_t colorRGB; 
};

PresetColor listaColores[] = {
    {"BLANCO",   0xFFFFFF},
    {"ROJO",     0xFF0000},
    {"VERDE",    0x00FF00},
    {"AZUL",     0x0000FF},
    {"AMARILLO", 0xFFFF00},
    {"CIAN",     0x00FFFF},
    {"MAGENTA",  0xFF00FF},
    {"NARANJA",  0xFF8000},
    {"ROSA",     0xFFC0CB}
};
const int TOTAL_COLORES = sizeof(listaColores) / sizeof(listaColores[0]);

int clockColorIndex = 0;

// --- VARIABLES DINÁMICAS DEL CONTROL REMOTO IR ---
uint32_t ir_btn_on     = 0xF20DFF00;
uint32_t ir_btn_off    = 0xE01FFF00;
uint32_t ir_btn_up     = 0xF609FF00;
uint32_t ir_btn_down   = 0xE21DFF00;
uint32_t ir_btn_menu   = 0xEA15FF00;
uint32_t ir_btn_ok     = 0xED12FF00;
uint32_t ir_btn_subir  = 0xE41BFF00;
uint32_t ir_btn_bajar  = 0xB34CFF00;

// Variable para el estado de mapeo
int pasoMapeo = -1; // -1 significa que estamos navegando, >= 0 significa que estamos capturando
unsigned long tiempoInicioMapeo = 0;
const unsigned long TIMEOUT_MAPEO = 10000; // 10 segundos

// ====================================================================
//                     GESTOR DE CONFIG.INI
// ====================================================================
void leerConfigIni() {
    File configFile = SD.open(CONFIG_FILE, FILE_READ);
    if (!configFile) {
        Serial.println(F("[INI] Error: No se encuentra config.ini. Usando valores por defecto."));
        return;
    }

    Serial.println(F("[INI] Cargando configuración..."));

    while (configFile.available()) {
        String linea = configFile.readStringUntil('\n');
        linea.trim();
        
        // Ignorar comentarios, cabeceras de sección o líneas vacías
        if (linea.startsWith("#") || linea.startsWith("[") || linea.length() == 0) continue;

        // Buscar el separador '='
        int separatorIndex = linea.indexOf('=');
        if (separatorIndex == -1) continue;

        String clave = linea.substring(0, separatorIndex);
        String valor = linea.substring(separatorIndex + 1);
        
        // Limpiar espacios extra
        clave.trim();
        valor.trim();

        // Para `SSID` y `PASS` solo se considera comentario un `#` precedido de un espacio (`SSID=Casa # mi router`). Para el resto de claves no cambia nada.
        int commentIdx = (clave == "SSID" || clave == "PASS") ? valor.indexOf(" #") : valor.indexOf('#');
        if (commentIdx != -1) {
            valor = valor.substring(0, commentIdx);
            valor.trim();
        }

        // --- MAPEO DIRECTO A VARIABLES GLOBALES ---
        // [WIFI_NTP]
        if (clave == "WIFI_ENABLE") wifiEnable = valor.toInt();
        else if (clave == "SSID") strlcpy(wifi_ssid,  valor.c_str(), sizeof(wifi_ssid));
        else if (clave == "PASS") strlcpy(wifi_pass,  valor.c_str(), sizeof(wifi_pass));
        else if (clave == "MOSTRAR_IP") mostrarIP = valor.toInt();
        else if (clave == "TZ") strlcpy(time_zone,  valor.c_str(), sizeof(time_zone));
          
        // [HARDWARE]
        else if (clave == "PANEL_CHAIN") panelChain = valor.toInt();
        else if (clave == "COLOR_ORDER") strlcpy(colorOrder, valor.c_str(), sizeof(colorOrder));
        else if (clave == "BRIGHTNESS") brightness = valor.toInt();
        else if (clave == "I2S_SPEED") i2sSpeed = valor.toInt();
        else if (clave == "REFRESH_MIN") refreshMin = valor.toInt();
        else if (clave == "GIF_DELAY_PCT") { int v = valor.toInt(); gifDelayPct = (v >= 25 && v <= 400) ? v : 150; }
        else if (clave == "DOUBLE_BUFF") doubleBuff = valor.toInt();
        else if (clave == "LATCH_BLANK") latchBlank = valor.toInt();
        else if (clave == "SD_SPEED") sdSpeed = valor.toInt();
        else if (clave == "CLKPHASE") clkPhase = valor.toInt() ? 1 : 0;
        else if (clave == "DRIVER") driverIdx = driverIndiceDesdeTexto(valor);
        else if (clave == "WIFI_TX_POWER") wifiTxPower = wifiTxOpciones[wifiTxIndice(valor.toInt())];

        // [LOGIC]
        else if (clave == "PLAY_MODE") modoVisual = valor.toInt();
        else if (clave == "CONFI_APP_ENABLE") confiAppEnable = valor.toInt();
        else if (clave == "ARCADE_ENABLE") arcadeEnable = valor.toInt();
        else if (clave == "TEXT_ENABLE") textEnable = valor.toInt();
        else if (clave == "AUTO_TEXT_INT") autoTextInt = constrain(valor.toInt(), 0, 99);
        else if (clave == "TEXT_DURATION") textDuration = constrain(valor.toInt(), 1, 120);
        else if (clave == "CLOCK_ENABLE") clockEnable = valor.toInt();
        else if (clave == "EXPLORADOR_ENABLE") explEnable = (valor.toInt() != 0);
        else if (clave == "RANDOM_MODE") randomMode = valor.toInt();
        else if (clave == "AUTO_CLOCK_INT") autoClockInt = valor.toInt();
        else if (clave == "CLOCK_DURATION") clockDuration = valor.toInt();
        else if (clave == "CLOCK_STYLE") clockStyle = valor.toInt();
        else if (clave == "DYN_MODE") { dynModo = valor.toInt(); if (dynModo < 0 || dynModo > 2) dynModo = 0; }
        else if (clave == "DYN_ROT") { dynRotMin = valor.toInt(); if (dynRotMin < 1 || dynRotMin > 240) dynRotMin = 15; }
        else if (clave == "DYN_MASK") { dynMask = (uint32_t)strtoul(valor.c_str(), NULL, 0); }
        else if (clave == "DYN_CLOCK") {
            int v = valor.toInt();
            if (v < 0 || v > RD_NUM_CARAS) v = 0;
            relojTipo = (v > 0) ? 1 : 0;
            if (v > 0) dynTema = v;
            sincronizarRelojDinamico();
        }
        else if (clave == "CLOCK_BG")  valor.toCharArray(clockBg, sizeof(clockBg));
        else if (clave == "CLOCK_POS") clockPos = constrain(valor.toInt(), 0, 2);
        else if (clave == "TRANSITION_ENABLE") transitionEnable = valor.toInt();
        else if (clave == "CLOCK_COLOR") {
            clockColorIndex = valor.toInt();
            if (clockColorIndex != -1) {
                if (clockColorIndex < 0 || clockColorIndex >= TOTAL_COLORES) clockColorIndex = 0;
                clockColor = listaColores[clockColorIndex].colorRGB;
            }
        }
        else if (clave == "CLOCK_COLOR_RGB") {
            if (clockColorIndex == -1) clockColor = strtoul(valor.c_str(), nullptr, 16) & 0xFFFFFF;
        }

        // [WEATHER]
        else if (clave == "WEATHER_ENABLE") weatherEnable = valor.toInt();
        else if (clave == "CITY") strlcpy(weatherCity, valor.c_str(), sizeof(weatherCity));
        else if (clave == "API_KEY") strlcpy(weatherKey, valor.c_str(), sizeof(weatherKey));
        else if (clave == "WEATHER_INT") weatherInterval = valor.toInt();
        else if (clave == "WEATHER_MSG") strlcpy(weatherCustomMsg, valor.c_str(), sizeof(weatherCustomMsg));

        // [LANGUAGE]
        else if (clave == "LANGUAGE") strlcpy(idiomaActivo, valor.c_str(), sizeof(idiomaActivo));

        // [IR_REMOTE]
        else if (clave == "BTN_ON") ir_btn_on = strtoul(valor.c_str(), NULL, 16);
        else if (clave == "BTN_OFF") ir_btn_off = strtoul(valor.c_str(), NULL, 16);
        else if (clave == "BTN_BRILLO_UP") ir_btn_up = strtoul(valor.c_str(), NULL, 16);
        else if (clave == "BTN_BRILLO_DOWN") ir_btn_down = strtoul(valor.c_str(), NULL, 16);
        else if (clave == "BTN_MENU") ir_btn_menu = strtoul(valor.c_str(), NULL, 16);
        else if (clave == "BTN_OK") ir_btn_ok = strtoul(valor.c_str(), NULL, 16);
        else if (clave == "BTN_SUBIR") ir_btn_subir = strtoul(valor.c_str(), NULL, 16);
        else if (clave == "BTN_BAJAR") ir_btn_bajar = strtoul(valor.c_str(), NULL, 16);

        // [REPLAY_OS]
        else if (clave == "IP") strlcpy(replayOS_IP,  valor.c_str(), sizeof(replayOS_IP));
        else if (clave == "TOKEN") strlcpy(replayOS_Token,  valor.c_str(), sizeof(replayOS_Token));

    }

    configFile.close();


    // VALIDACIÓN DE SEGURIDAD POST-LECTURA
    if (colorOrder[0] == '\0') strlcpy(colorOrder, "RGB", sizeof(colorOrder));
    if (weatherCustomMsg[0]== '\0') strlcpy(weatherCustomMsg,"Game Room", sizeof(weatherCustomMsg));
    if (idiomaActivo[0] == '\0') strlcpy(idiomaActivo, "ES", sizeof(idiomaActivo));

    if (doubleBuff && i2sSpeed == 3) {
        i2sSpeed = 2; // Forzamos 16MHz si el Double Buffer está activo
        Serial.println(F("[SEGURIDAD] Configuración incompatible detectada en SD: Bajando I2S a 16MHz."));
    }

    bool sdSpeedValida = false;
    for (int k = 0; k < SD_SPEED_NUM; k++) if (sdSpeedOpciones[k] == sdSpeed) sdSpeedValida = true;
    if (!sdSpeedValida) sdSpeed = 10;
    
    Serial.println(F("[INI] Carga completada."));
}

void guardarConfigIni() {
    File configFile = SD.open(CONFIG_FILE, FILE_WRITE);
    if (!configFile) {
        Serial.println(F("[ERROR] No se pudo abrir config.ini para escribir"));
        return;
    }

    Serial.println(F("[INI] Guardando nuevos ajustes en SD..."));

    // Cabecera Principal
    configFile.println(F("# ============================================================"));
    configFile.printf(F("# 🕹️ RETRO PIXEL LED LITE - CONFIGURACION v%s\n"), FIRMWARE_VERSION);
    configFile.println(F("# ============================================================"));
    configFile.println(F("# Nota: No dejes espacios alrededor del símbolo '='."));
    configFile.println(F("# Ejemplo correcto: BRIGHTNESS=40\n"));

    configFile.println(F("[WIFI_NTP]"));
    configFile.println(F("# Configura tu red WiFi"));
    configFile.printf("WIFI_ENABLE=%d\n", wifiEnable);
    configFile.printf("SSID=%s\n", wifi_ssid);
    configFile.printf("PASS=%s\n", wifi_pass);
    configFile.println(F("# Mostrar IP al iniciar"));
    configFile.printf("MOSTRAR_IP=%d\n", mostrarIP ? 1 : 0);
    configFile.println(F("# Configura tu zona horaria"));
    configFile.printf("TZ=%s\n\n", time_zone);

    configFile.println(F("[HARDWARE]"));
    configFile.println(F("# Numero de paneles"));
    configFile.printf("PANEL_CHAIN=%d\n", panelChain);
    configFile.println(F("# Orden de colores del Panel: RGB, RBG o GBR"));
    configFile.printf("COLOR_ORDER=%s\n", colorOrder);
    configFile.println(F("# Brillo (0 a 255)"));
    configFile.printf("BRIGHTNESS=%d\n", brightness);
    configFile.println(F("# Velocidad I2S: 0=8MHz, 1=10MHz, 2=16MHz, 3=20MHz (Turbo)"));
    configFile.printf("I2S_SPEED=%d\n", i2sSpeed);
    configFile.println(F("# Refresco Minimo (Hz): 30 a 120"));
    configFile.printf("REFRESH_MIN=%d\n", refreshMin);
    configFile.println(F("# Retardo entre fotogramas de los GIFs en %: 100 = velocidad real, mayor = más lento (25-400)"));
    configFile.printf("GIF_DELAY_PCT=%d\n", gifDelayPct);
    configFile.println(F("# Doble Buffer: 0=OFF, 1=ON (Elimina parpadeos)"));
    configFile.printf("DOUBLE_BUFF=%d\n", doubleBuff);
    configFile.println(F("# Anti-Ghosting: 1 a 4 (Sube si ves brillo fantasma)"));
    configFile.printf("LATCH_BLANK=%d\n", latchBlank);
    configFile.println(F("# Velocidad SD (MHz): 4, 10, 20 o 25. Baja si hay cortes o errores de lectura"));
    configFile.printf("SD_SPEED=%d\n", sdSpeed);
    configFile.println(F("# Fase del reloj del panel: 0=normal, 1=invertida. Prueba a cambiarla si la imagen sale desplazada o con ruido"));
    configFile.printf("CLKPHASE=%d\n", clkPhase);
    configFile.println(F("# Chip del panel: SHIFTREG (por defecto), FM6124, FM6126A, ICN2038S, MBI5124, SM5266P, DP3246"));
    configFile.printf("DRIVER=%s\n", driverNombres[driverIdx]);
    configFile.println(F("# Potencia de transmision WiFi en dBm: 8 (8.5), 11, 13, 15, 17 o 19 (19.5, maximo). Baja el valor si el panel se reinicia al usar WiFi"));
    configFile.printf("WIFI_TX_POWER=%d\n\n", wifiTxPower);
    


    configFile.println(F("[LOGIC]"));
    configFile.println(F("# Modo de visualizacion: 0=GIFs, 1=Solo Reloj"));
    configFile.printf("PLAY_MODE=%d\n", modoVisual);
    configFile.println(F("# Activa o desactiva la configuracion mediante la APP: 0=OFF, 1=ON (Requiere WiFi)"));
    configFile.printf("CONFI_APP_ENABLE=%d\n", confiAppEnable ? 1 : 0);
    configFile.println(F("# Explorador de archivos de la PWA: 0=desactivado, 1=activado (cualquiera en tu red podra ver, subir y borrar archivos de la SD)"));
    configFile.printf("EXPLORADOR_ENABLE=%d\n", explEnable ? 1 : 0);
    configFile.println(F("# Selecciona tu sistema Arcade: 0=OFF, 1=Batocera, 2=Recalbox, 3=ReplayOS, 4=RetroBat"));
    configFile.printf("ARCADE_ENABLE=%d\n", arcadeEnable);
    configFile.println(F("# Activa o desactiva el texto en scroll: 0=OFF, 1=ON (Requiere WiFi)"));
    configFile.printf("TEXT_ENABLE=%d\n", textEnable ? 1 : 0);
    configFile.println(F("# Intervalo: Cada cuantos GIFs aparece el texto"));
    configFile.printf("AUTO_TEXT_INT=%d\n", autoTextInt);
    configFile.println(F("# Duracion: Cuantos segundos se muestra el texto"));
    configFile.printf("TEXT_DURATION=%d\n", textDuration);
    configFile.println(F("# Activa o desactiva el reloj: 0=OFF, 1=ON (Requiere WiFi)"));
    configFile.printf("CLOCK_ENABLE=%d\n", clockEnable);
    configFile.println(F("# Modo de reproduccion: 0=Secuencial, 1=Aleatorio"));
    configFile.printf("RANDOM_MODE=%d\n", randomMode);
    configFile.println(F("# Intervalo: Cada cuantos GIFs aparece el reloj"));
    configFile.printf("AUTO_CLOCK_INT=%d\n", autoClockInt);
    configFile.println(F("# Duracion: Cuantos segundos se muestra el reloj"));
    configFile.printf("CLOCK_DURATION=%d\n", clockDuration);
    configFile.println(F("# Reloj dinamico: 0=OFF (reloj Lite), 1..N=numero del tema (1=Mario)"));
    configFile.printf("DYN_CLOCK=%d\n", relojTipo ? dynTema : 0);
    configFile.println(F("# Modo del reloj dinamico: 0=Fija (siempre el tema de DYN_CLOCK), 1=Aleatoria, 2=Rotar"));
    configFile.printf("DYN_MODE=%d\n", dynModo);
    configFile.println(F("# Minutos entre cambios de temas en modo Rotar (DYN_MODE=2): 1-240"));
    configFile.printf("DYN_ROT=%d\n", dynRotMin);
    configFile.println(F("# Temas que participan en Aleatoria y Rotar: mascara de bits (bit 0 = Mario). 0 = todas"));
    configFile.printf("DYN_MASK=%lu\n", (unsigned long)dynMask);
    configFile.println(F("# Estilos: 0=Solid, 1=Aurora, 2=Rainbow, 3=Gradient, 4= Fuego, 5=Glitch"));
    configFile.printf("CLOCK_STYLE=%d\n", clockStyle);
    configFile.println(F("# Nombre del fondo que quieres aplicar al reloj ejemplo Mario.bmp"));
    configFile.printf("CLOCK_BG=%s\n", clockBg);
    configFile.println(F("# Posición del reloj 0=Izquierda, 1=Centro, 2=Derecha"));
    configFile.printf("CLOCK_POS=%d\n", clockPos);
    configFile.println(F("# Activa la transicion del reloj a GIFs con una explosion de particulas : 0=OFF, 1=ON"));
    configFile.printf("TRANSITION_ENABLE=%d\n", transitionEnable);
    configFile.println(F("# Color del reloj (-1=CLOCK_COLOR_RGB 0= Blanco, 1=Rojo, 2=Verde, 3=Azul, 4=Amarillo, 5=Cian, 6=Magenta, 7=Naranja, 8=Rosa)"));
    configFile.printf("CLOCK_COLOR=%d\n", clockColorIndex);
    configFile.printf("CLOCK_COLOR_RGB=%06X\n\n", (unsigned)(clockColor & 0xFFFFFF));

    configFile.println(F("[WEATHER]"));
    configFile.println(F("# Activa el clima: 0=OFF, 1=ON (Requiere WiFi)"));
    configFile.printf("WEATHER_ENABLE=%d\n", weatherEnable);
    configFile.println(F("# Tu ciudad (Sin espacios, usa '+' si es necesario: Madrid,ES o Buenos+Aires,AR)"));
    configFile.printf("CITY=%s\n", weatherCity);
    configFile.println(F("# Tu API Key gratuita de OpenWeatherMap"));
    configFile.printf("API_KEY=%s\n", weatherKey);
    configFile.println(F("# Intervalo de actualizacion del clima en MINUTOS"));
    configFile.printf("WEATHER_INT=%d\n", weatherInterval);
    configFile.println(F("# Texto que se muestra encima del reloj"));
    configFile.printf("WEATHER_MSG=%s\n\n", weatherCustomMsg);

    configFile.println(F("[LANGUAGE]"));
    configFile.println(F("# Indica el Idioma (Nombre del archivo sin .json: ES, EN, FR...)"));
    configFile.printf("LANGUAGE=%s\n\n", idiomaActivo);

    configFile.println(F("[IR_REMOTE]"));
    configFile.println(F("# Códigos HEX del mando IR (NO hay que indicar nada los guardará automaticamente Retro Pixel LED)"));
    configFile.printf("BTN_ON=%08X\n", ir_btn_on);
    configFile.printf("BTN_OFF=%08X\n", ir_btn_off);
    configFile.printf("BTN_BRILLO_UP=%08X\n", ir_btn_up);
    configFile.printf("BTN_BRILLO_DOWN=%08X\n", ir_btn_down);
    configFile.printf("BTN_MENU=%08X\n", ir_btn_menu);
    configFile.printf("BTN_OK=%08X\n", ir_btn_ok);
    configFile.printf("BTN_SUBIR=%08X\n", ir_btn_subir);
    configFile.printf("BTN_BAJAR=%08X\n\n", ir_btn_bajar);

    configFile.println(F("[REPLAY_OS]"));
    configFile.println(F("# IP que tiene asignada ReplayOS"));
    configFile.printf("IP=%s\n", replayOS_IP);
    configFile.println(F("# Token ReplayOS: SYSTEM > INFORMATION > NET CONTROL CODE"));
    configFile.printf("TOKEN=%s\n\n", replayOS_Token);

    configFile.println(F("[END]"));
    configFile.close();
    
    Serial.println(F("[INI] Guardado exitoso."));
}

void mostrarPantallaConfigApp() {
    display->fillScreen(0);
    display->setTextSize(1);
    printMenuCentrado("CONFIGURACION APP", 12, display->color565(0, 255, 255), offset);
    display->flipDMABuffer();
}

// ====================================================================
//                        GESTIÓN DE IDIOMAS
// ====================================================================

// Función para centrar texto automáticamente en paneles de 64px
void printMenuCentrado(const char* texto, int y, uint16_t color, int xOffset) {
    int numLetras = strlen(texto);
    // Cada letra mide 6px de ancho
    int xCalculada = (PANEL_RES_X - (numLetras * 6/2));
    if (xCalculada < 0) xCalculada = 0; // Evitar salirse por la izquierda
    display->setCursor(xOffset + xCalculada, y);
    display->setTextColor(color);
    display->print(texto);
}

const char* msg(const char* seccion, const char* clave) { 
    if (!idiomaCargado) return "---";
    
    const char* valor = idiomaDoc[seccion][clave];
    
    if (valor != nullptr) {
        return valor;
    }
    
    Serial.printf("[IDIOMA] No encontrada: %s -> %s\n", seccion, clave);
    return "ErrorText"; 
}

// Como msg(), pero con texto de respaldo si el idioma cargado aún no tiene esa clave
const char* msgOr(const char* seccion, const char* clave, const char* respaldo) {
    if (!idiomaCargado) return respaldo;
    const char* v = idiomaDoc[seccion][clave];
    return v ? v : respaldo;
}

void cargarIdiomaMenu() {
    if (!idiomaCargado) {
        char ruta[40];
        snprintf(ruta, sizeof(ruta), "/idioma/%s.json", idiomaActivo);
        File file = SD.open(ruta);
        
        if (!file) {
            Serial.print(F("[IDIOMA] Error: No existe ")); 
            Serial.println(ruta);
            return;
        }

        DeserializationError error = deserializeJson(idiomaDoc, file);
        file.close();

        if (error) {
            Serial.print(F("[IDIOMA] Error deserializando: "));
            Serial.println(error.c_str());
            
        } else {
            idiomaDoc.shrinkToFit(); // Libera lo que no se usa del buffer reservado
            idiomaCargado = true;
            Serial.println(F("[IDIOMA] Cargado exitosamente"));
        }
    }
}

void liberarIdiomaMenu() {
    if (idiomaCargado) {
        idiomaDoc.clear(); // Libera la memoria interna
        idiomaCargado = false;
        Serial.println(F("[IDIOMA] RAM liberada."));
    }
}

// ====================================================================
//                      FUNCIONES PARA MANDO IR
// ====================================================================

void chequearTimeoutMapeo() {
    // Si estamos esperando un código IR (pasoMapeo != -1)
    if (pasoMapeo != -1) {
        if (millis() - tiempoInicioMapeo >= TIMEOUT_MAPEO) {
            // El dibujo en el panel (OSD) solo aplica si el mapeo se inició desde el menú físico.
            // Si se inició desde la PWA, estadoActual no cambia y no tocamos la pantalla.
            if (estadoActual == ESTADO_SUBMENU_MAPEADO_IR) {
                display->fillScreen(0);
                printMenuCentrado("FAIL", 12, display->color565(255, 0, 0), offset);
                display->flipDMABuffer();
                delay(1000);
            }

            Serial.println(F("[IR] Timeout: Cancelando mapeo por inactividad."));
            pasoMapeo = -1;   // Cancelamos el modo mapeo

            if (estadoActual == ESTADO_SUBMENU_MAPEADO_IR) {
                dibujarMenuOSD();
            }
            
        }
    }
} 

void gestionarMapeoIR(uint32_t codigoHex) {
    // Si no hay ningún botón seleccionado para mapear, ignoramos
    if (pasoMapeo < 0 || pasoMapeo > 7) return;

    // Asignamos el código recibido a la variable global correspondiente
    switch (pasoMapeo) {
        case 0: ir_btn_on    = codigoHex; break;
        case 1: ir_btn_off   = codigoHex; break;
        case 2: ir_btn_up    = codigoHex; break;
        case 3: ir_btn_down  = codigoHex; break;
        case 4: ir_btn_menu  = codigoHex; break;
        case 5: ir_btn_ok    = codigoHex; break;
        case 6: ir_btn_subir = codigoHex; break;
        case 7: ir_btn_bajar = codigoHex; break;
    }

    // Feedback visual: mostramos un mensaje de confirmación
    display->fillScreen(0);
    printMenuCentrado("OK", 12, display->color565(0, 255, 0), offset);
    display->flipDMABuffer();
    
    Serial.printf("[IR] Mapeado botón %d con código: %08X\n", pasoMapeo, codigoHex);
    
    delay(1000); // Pausa para que el usuario vea la confirmación
    pasoMapeo = -1; // Volvemos al modo navegación
    
    if (estadoActual == ESTADO_CONFIG_APP) {
        mostrarPantallaConfigApp();
    }else {
        dibujarMenuOSD();
    }
}

void procesarComandoIR(uint32_t codigoHex) {
    // Capturamos siempre que haya un botón seleccionado para mapear (pasoMapeo != -1),
    // venga del submenú OSD o de una petición /ir/learn desde la PWA.
    if (pasoMapeo != -1) {
        gestionarMapeoIR(codigoHex);
        return;
    }

    if (codigoHex == ir_btn_on) { 
        if (isSleeping) {
            toggleEnergia(false);
        }else {
            toggleEnergia(true);
        }
        manualOverride = true;
        }
    else if (codigoHex == ir_btn_off) { 
        if (!isSleeping) {
            toggleEnergia(true);
        }else {
            toggleEnergia(false);
        }
        manualOverride = true;
        }
    else if (codigoHex == ir_btn_up) { ajustarBrillo(1); }
    else if (codigoHex == ir_btn_down) { ajustarBrillo(-1); }
    else if (codigoHex == ir_btn_menu) {
        interrumpirReproduccion = true;
        cargarNombresPlaylists();
        cargarNombresIdiomas();
        cargarIdiomaMenu();
        estadoActual = ESTADO_MENU_PRINCIPAL;
        cursorPrincipal = 0;
    }
    else if (codigoHex == ir_btn_subir) { ejecutarAccionNavegar(-1); }
    else if (codigoHex == ir_btn_bajar) { ejecutarAccionNavegar(1); }
    else if (codigoHex == ir_btn_ok) { ejecutarAccionConfirmar(); }
}

void leerControlRemoto() {
    if (IrReceiver.decode()) {
        uint32_t codigoRecibido = IrReceiver.decodedIRData.decodedRawData;
        
        // Evitar procesar códigos vacíos o errores de lectura (0x0)
        if (codigoRecibido != 0) {
            procesarComandoIR(codigoRecibido);
        }
        
        IrReceiver.resume(); // Preparar el receptor para el siguiente código
    }
}

void ajustarBrillo(int direccion) {
    // 1. Convertimos el valor actual (0-255) a porcentaje (0-100)
    int br = (brightness * 100) / 255;
    
    // 2. Aplicamos el paso de 5 en 5
    br += (direccion * 5); 
    
    // 3. Comportamiento cíclico, da la vuelta completa
    if (br > 100) br = 5; // Si pasa de 100, salta al mínimo (5%)
    if (br < 5) br = 100; // Si baja de 5, salta al máximo (100%)
    
    // 4. Convertimos de vuelta a escala 0-255
    brightness = (br * 255) / 100;
    
    // 5. Aplicamos al panel
    display->setBrightness8(brightness);

    // 6. Recargamos el menú
    menuNeedsRedraw = true;
    
    Serial.printf("[BRILLO] Ajustado a: %d%% (%d/255)\n", br, brightness);
}

// ====================================================================
//              FUNCIONES PARA EL MENÚ CONFIGURACIÓN
// ====================================================================
void cargarNombresIdiomas() {
    listaIdiomas.clear();
    
    File root = SD.open("/idioma");
    if (!root || !root.isDirectory()) {
        SD.mkdir("/idioma"); // Si no existe, la creamos
        return;
    }

    File file = root.openNextFile();
    while (file) {
        if (!file.isDirectory()) {
            String nombre = file.name();
            if (nombre.endsWith(".json")) {
                String limpio = nombre;
                limpio.replace("/idioma/", "");
                limpio.replace(".json", "");
                listaIdiomas.push_back(limpio);
            }
        }
        file = root.openNextFile();
    }
    root.close();
    listaIdiomas.shrink_to_fit();
}

void cargarNombresPlaylists() {
    listaPlaylists.clear();
    
    File root = SD.open("/playlists");
    if (!root || !root.isDirectory()) {
        SD.mkdir("/playlists"); // Si no existe, la creamos
        SD.mkdir("/relojes/imagenes");
        return;
    }

    File file = root.openNextFile();
    while (file) {
        if (!file.isDirectory()) {
            String nombre = file.name();
            if (nombre.endsWith(".txt")) {
                String limpio = nombre;
                limpio.replace("/playlists/", "");
                limpio.replace(".txt", "");
                listaPlaylists.push_back(limpio);
            }
        }
        file = root.openNextFile();
    }
    root.close();
    listaPlaylists.shrink_to_fit();
}

void gestionarBotonMenu() {
    bool lectura = (digitalRead(PIN_BOTON_MENU) == LOW);
    unsigned long ahora = millis();

    // 1. SI EL BOTÓN SE SUELTA
    if (!lectura) {
        if (botonPresionado) {
            unsigned long duracionFinal = ahora - tiempoPresionado;
            
            // Si NO hemos llegado a activar el modo sueño (confirmadoExtraLargo)
            if (!confirmadoExtraLargo && !bloqueoPostSalida) {

                // PULSACIÓN CORTA (< 1 segundo)
                if (duracionFinal > 50 && duracionFinal < 1000) {
                    
                     // A. Si estamos en sueño despertamos
                    if (isSleeping) {
                        toggleEnergia(false); // Despertar
                        manualOverride = true;
                    }
                    // B. Si estamos en GIF o Arcade -> Entrar al Menú Principal
                    else if (estadoActual == ESTADO_GIFS || estadoActual == ESTADO_ARCADE) {
                        ejecutarAccionConfirmar(); 
                    } 
                    else {
                        // C. Si estamos DENTRO de un menú -> Navegar por las opciones
                        ejecutarAccionNavegar(1);
                    }
                }
            }
            botonPresionado = false;
        }
        bloqueoPostSalida = false; 
        return;
    }

    // 2. INICIO DE PULSACIÓN
    if (bloqueoPostSalida) return; 

    if (!botonPresionado) {
        tiempoPresionado = ahora;
        botonPresionado = true;
        confirmadoLargo = false;
        confirmadoExtraLargo = false;
        return;
    }

    // 3. MIENTRAS ESTÁ PULSADO (ACCIONES POR TIEMPO)
    unsigned long duracionActual = ahora - tiempoPresionado;

    // --- MODO SUEÑO (2 SEGUNDOS) ---
    // Solo desde la pantalla de GIFs/Arcade
    if ((estadoActual == ESTADO_GIFS || estadoActual == ESTADO_ARCADE) && duracionActual >= 2000 && !confirmadoExtraLargo) {
        confirmadoExtraLargo = true;
        confirmadoLargo = true; 
        toggleEnergia(!isSleeping);
        manualOverride = true;
        return;
    }

    // --- CONFIRMAR DENTRO DE MENÚS (1 SEGUNDO) ---
    // Mantenemos pulsado 1 segundo para entrar a submenús, guardar o salir.
    if (estadoActual != ESTADO_GIFS && estadoActual != ESTADO_ARCADE && duracionActual >= 1000 && !confirmadoLargo) {
        bool esCampoHora = (estadoActual == ESTADO_SUBMENU_TEMPORIZADOR && (cursorSubmenu == 1 || cursorSubmenu == 2));
        
        if (esCampoHora) {
            ejecutarAccionConfirmar(); // Resta 5 min
            confirmadoLargo = true;
        } else {
            confirmadoLargo = true;
            ejecutarAccionConfirmar();
            return;
        }
    }

    // --- AUTO-INCREMENTO (SUMAR 5 MINUTOS) ---
    // Se activa después de 2 segundos para no chocar con la confirmación de restar
    if (estadoActual == ESTADO_SUBMENU_TEMPORIZADOR && (cursorSubmenu == 1 || cursorSubmenu == 2) && duracionActual > 2000) {
        if (ahora - ultimoIncremento > 200) { 
            if (cursorSubmenu == 1) { // Incrementar ON
                mOn += 5;
                if (mOn >= 60) { mOn = 0; hOn++; }
                if (hOn >= 24) hOn = 0;
            } 
            else if (cursorSubmenu == 2) { // Incrementar OFF
                mOff += 5;
                if (mOff >= 60) { mOff = 0; hOff++; }
                if (hOff >= 24) hOff = 0;
            }
            ultimoIncremento = ahora;
            dibujarMenuOSD(); 
        }
    }
}

void ejecutarAccionConfirmar() {

    switch (estadoActual) {
        case ESTADO_GIFS:
        case ESTADO_ARCADE:
            interrumpirReproduccion = true;
            cargarNombresPlaylists();
            cargarNombresIdiomas();
            cargarIdiomaMenu();
            estadoActual = ESTADO_MENU_PRINCIPAL;
            cursorPrincipal = 0;
            break;

        case ESTADO_MENU_PRINCIPAL:
            // Según donde esté el cursor, entramos a un submenú o salimos
            if (cursorPrincipal == 0) { estadoActual = ESTADO_SUBMENU_PLAYLIST; cursorSubmenu = 0; }
            else if (cursorPrincipal == 1) { estadoActual = ESTADO_SUBMENU_REPRODUCCION; cursorSubmenu = 0; }
            else if (cursorPrincipal == 2) { estadoActual = ESTADO_SUBMENU_BRILLO; }
            else if (cursorPrincipal == 3) { estadoActual = ESTADO_SUBMENU_WIFI; cursorSubmenu = 0; }
            else if (cursorPrincipal == 4) { estadoActual = ESTADO_SUBMENU_RELOJ; cursorSubmenu = 0;}
            else if (cursorPrincipal == 5) { estadoActual = ESTADO_SUBMENU_TEXTO; cursorSubmenu = 0;}
            else if (cursorPrincipal == 6) { estadoActual = ESTADO_SUBMENU_TIEMPO; cursorSubmenu = 0;}
            else if (cursorPrincipal == 7) { estadoActual = ESTADO_SUBMENU_TEMPORIZADOR; cursorSubmenu = 0;}
            else if (cursorPrincipal == 8) { estadoActual = ESTADO_SUBMENU_AVANZADO; cursorSubmenu = 0;}
            else if (cursorPrincipal == 9) { estadoActual = ESTADO_SUBMENU_ACTUALIZACION; cursorSubmenu = 0;}
            else if (cursorPrincipal == 10) { estadoActual = ESTADO_SUBMENU_FTP; cursorSubmenu = 0;}
            else if (cursorPrincipal == 11) { estadoActual = ESTADO_SUBMENU_IDIOMA; cursorSubmenu = 0;}
            else if (cursorPrincipal == 12) { // GUARDAR Y SALIR
                Serial.println(F("[MENU] Guardando ajustes..."));
                guardarConfigIni(); 
                guardarAjustesTimer();
                guardarTextoGuardado();
        
                if (requiereReinicio) {
                    display->fillScreen(0);
                    printMenuCentrado(msgOr("ESTADOS", "reinicio", "Reiniciando..."), 12, display->color565(255, 255, 255), offset);
                    display->flipDMABuffer();
                    delay(1000);
                    ESP.restart();
                } else {
                    // Feedback visual: Parpadeo de confirmación
                    for(int i = 0; i < 3; i++) { 
                        display->fillScreen(0); 
                        display->flipDMABuffer(); 
                        delay(80); 
                        dibujarMenuOSD(); 
                        delay(80); 
                    }

                    while(digitalRead(PIN_BOTON_MENU) == LOW) { delay(10); }
                    liberarIdiomaMenu();
                    estadoActual = ESTADO_GIFS;
                    saliendoAGifs = true;
                }

            }else if (cursorPrincipal ==13) { // SALIR SIN GUARDAR
                // Feedback visual: Parpadeo de confirmación
                for(int i = 0; i < 3; i++) { 
                    display->fillScreen(0); 
                    display->flipDMABuffer(); 
                    delay(80); 
                    dibujarMenuOSD(); 
                    delay(80); 
                }

                Serial.println(F("[MENU] Saliendo sin guardar..."));

                while(digitalRead(PIN_BOTON_MENU) == LOW) { delay(10); }
                // Recargamos el archivo original de la SD para descartar cambios en memoria
                leerConfigIni();
                aplicarWifiTxPower();
                cargarTextoGuardado();
                liberarIdiomaMenu();
                estadoActual = ESTADO_GIFS; 
                saliendoAGifs = true;       
            }

        break;

        case ESTADO_SUBMENU_PLAYLIST:
            // Comprobamos si el cursor está sobre una Playlist real
            if (cursorSubmenu < listaPlaylists.size()) {       
                // 1. Construir la ruta
                snprintf(playlistActiva, sizeof(playlistActiva),
                        "/playlists/%s.txt", listaPlaylists[cursorSubmenu].c_str());
        
                // 2. Guardar en memoria permanente (Preferences)
                Preferences prefs;
                prefs.begin("retro-lite", false);
                prefs.putString("lastList", playlistActiva);
                prefs.end();
        
                // 3. Feedback visual: Parpadeo de confirmación
                for(int i = 0; i < 3; i++) { 
                    display->fillScreen(0); 
                    display->flipDMABuffer(); 
                    delay(80); 
                    dibujarMenuOSD(); 
                    delay(80); 
                }
        
                // 4. Resetear índices y salir a reproducir
                while(digitalRead(PIN_BOTON_MENU) == LOW) { delay(10); }
                liberarIdiomaMenu();
                estadoActual = ESTADO_GIFS;
                saliendoAGifs = true;
                Serial.print(F("[PLAYLIST] Seleccionada: ")); 
                Serial.println(playlistActiva);
            }else {
                
                estadoActual = ESTADO_MENU_PRINCIPAL;
                Serial.println(F("[PLAYLIST] Volviendo al menú principal sin cambios."));
            }
        break;

        case ESTADO_SUBMENU_REPRODUCCION:
            if (cursorSubmenu == 0) {
                modoVisual = !modoVisual; // Cambia entre 0 (GIFs) y 1 (Reloj)
            } else if (cursorSubmenu == 1) {
                randomMode = !randomMode; // Cambia entre 0 y 1
            } else if (cursorSubmenu == 2) {
                arcadeEnable++;
                if (arcadeEnable > 4) arcadeEnable = 0; // 0=OFF, 1=Batocera, 2=Recalbox, 3=ReplayOS, 4=RetroBat
                requiereReinicio = true;
            } else {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }
            break;

        case ESTADO_SUBMENU_TEXTO:
            if (cursorSubmenu == 0) {
                textEnable = !textEnable;
                requiereReinicio = true;
            } else if (cursorSubmenu == 1) {
                autoTextInt += 2;                       // 0 (off) -> 2 -> 4 ... -> 10 -> 0
                if (autoTextInt > 10) autoTextInt = 0;
            } else if (cursorSubmenu == 2) {
                textDuration += 5;
                if (textDuration > 30) textDuration = 5;
            } else if (cursorSubmenu == 3) {            // color
                int idx = -1;
                for (int k = 0; k < TOTAL_COLORES; k++) if (listaColores[k].colorRGB == textoScrollColor) { idx = k; break; }
                textoScrollColor = listaColores[(idx + 1) % TOTAL_COLORES].colorRGB;
            } else if (cursorSubmenu == 4) {            // paso del scroll (ms)
                static const int pasos[] = {10, 20, 30, 50, 80, 120};
                int sig = pasos[0];
                for (int k = 0; k < 6; k++) if (pasos[k] > textoScrollVelocidad) { sig = pasos[k]; break; }
                textoScrollVelocidad = sig;
            } else if (cursorSubmenu == 5) {            // fuente
                textoFuenteIdx = (textoFuenteIdx + 1) % 4;
                textoScrollFuente = textoFuentePorIdx(textoFuenteIdx);
            } else if (cursorSubmenu == 6) {            // efecto de entrada
                textoEfecto = (textoEfecto + 1) % 5;
            } else if (cursorSubmenu == 7) {            // pausa de los efectos
                static const int pausas[] = {1000, 2000, 3000, 5000};
                int sig = pausas[0];
                for (int k = 0; k < 4; k++) if (pausas[k] > textoPausaMs) { sig = pausas[k]; break; }
                textoPausaMs = sig;
            } else {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }
            break;

        case ESTADO_SUBMENU_WIFI:
            if (cursorSubmenu == 0) {
                // Si estaba en 0 y lo pasamos a 1, activamos el reinicio
                if (!wifiEnable) { 
                    requiereReinicio = true; 
                }
                wifiEnable = !wifiEnable;
            } else if (cursorSubmenu == 1) {
                abrirPortalWiFiDesdeMenu();
            } else if (cursorSubmenu == 2) {
                confiAppEnable = !confiAppEnable;
                requiereReinicio = true;
            } else if (cursorSubmenu == 3) {
                if (!mostrarIP) { 
                    requiereReinicio = true; 
                }
                mostrarIP = !mostrarIP;
            } else if (cursorSubmenu == 4) {
                
            } else {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }
            break;     

        case ESTADO_SUBMENU_RELOJ:
            if (cursorSubmenu == 0) {
                clockEnable = !clockEnable;
            } else if (cursorSubmenu == 1) {
                autoClockInt += 2;
                if (autoClockInt > 10) autoClockInt = 2;
            } else if (cursorSubmenu == 2) {
                clockDuration += 5;
                if (clockDuration > 30) clockDuration = 5;
            } else if (cursorSubmenu == 3) {
                relojTipo = !relojTipo;
                sincronizarRelojDinamico();
            } else if (cursorSubmenu == 4) {
                estadoActual = ESTADO_SUBMENU_RELOJ_LITE;
                cursorSubmenu = 0;
            } else if (cursorSubmenu == 5) {
                estadoActual = ESTADO_SUBMENU_RELOJ_DIN;
                cursorSubmenu = 0;
            } else {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }
            break;
 
        case ESTADO_SUBMENU_RELOJ_LITE:
            if (cursorSubmenu == 0) {
                clockStyle++;
                if (clockStyle > 5) clockStyle = 0;
            } else if (cursorSubmenu == 1) {
                clockColorIndex = (clockColorIndex + 1) % TOTAL_COLORES;
                clockColor = listaColores[clockColorIndex].colorRGB;
            } else if (cursorSubmenu == 2) {
                cargarNombresFondos();
                int idx = -1;
                for (size_t i = 0; i < listaFondos.size(); i++) {
                    if (listaFondos[i] == clockBg) { idx = (int)i; break; }
                }
                idx++;
                if (idx >= (int)listaFondos.size()) idx = -1;
                if (idx < 0) clockBg[0] = '\0';
                else strlcpy(clockBg, listaFondos[idx].c_str(), sizeof(clockBg));
            } else if (cursorSubmenu == 3) {
                clockPos = (clockPos + 1) % 3;
            } else if (cursorSubmenu == 4) {
                transitionEnable = !transitionEnable;
                requiereReinicio = true;
            } else {
                estadoActual = ESTADO_SUBMENU_RELOJ;
                cursorSubmenu = 4;
            }
            break;
 
        case ESTADO_SUBMENU_RELOJ_DIN:
            if (cursorSubmenu == 0) {
                dynTema++;
                if (dynTema > RD_NUM_CARAS) dynTema = 1;
                sincronizarRelojDinamico();
            } else if (cursorSubmenu == 1) {
                dynModo = (dynModo + 1) % 3;
            } else if (cursorSubmenu == 2) {
                dynRotMin = siguienteDynRot(dynRotMin);
            } else {
                estadoActual = ESTADO_SUBMENU_RELOJ;
                cursorSubmenu = 5;
            }
            break;

        case ESTADO_SUBMENU_TIEMPO:
            if (cursorSubmenu == 0) {
                // Si estaba en 0 y lo pasamos a 1, activamos el reinicio
                if (!weatherEnable) { 
                    requiereReinicio = true; 
                }
                weatherEnable = !weatherEnable;
            } else {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }
            break;

        case ESTADO_SUBMENU_TEMPORIZADOR:
            if (cursorSubmenu == 0) {
                timerEnable = !timerEnable;
            }else if (cursorSubmenu == 1) { // --- RESTAR 5 min a ON ---
                if (mOn == 0) {
                    mOn = 55; // Salta al último tramo de la hora anterior
                    if (hOn == 0) hOn = 23;
                    else hOn--;
                } else {
                    mOn -= 5;
                }
            }else if (cursorSubmenu == 2) { // --- RESTAR 5 min a OFF ---
                if (mOff == 0) {
                    mOff = 55; // Salta al último tramo de la hora anterior
                    if (hOff == 0) hOff = 23;
                    else hOff--;
                } else {
                    mOff -= 5;
                }
            }else if (cursorSubmenu == 3) {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }
            break;

        case ESTADO_SUBMENU_AVANZADO:
            if (cursorSubmenu == 0) {
                i2sSpeed++; 
                // Si llegamos a 20MHz (3) con Double Buffer, saltamos directamente a 8MHz (0)
                if (i2sSpeed > 3 || (i2sSpeed == 3 && doubleBuff == true)) {
                i2sSpeed = 0; 
                if (doubleBuff) Serial.println(F("[SEGURIDAD] Saltando 20MHz por Double Buffer activo."));
            }
            requiereReinicio = true;
            }else if (cursorSubmenu == 1) {
                refreshMin += 30; if (refreshMin > 120) refreshMin = 30;
                requiereReinicio = true;
            } else if (cursorSubmenu == 2) {
                static const int pasos[] = {75, 100, 125, 150, 200};
                int sig = pasos[0];
                for (int k = 0; k < 5; k++) if (pasos[k] > gifDelayPct) { sig = pasos[k]; break; }
                gifDelayPct = sig;
            }else if (cursorSubmenu == 3) {
                doubleBuff = !doubleBuff;
                // REGLA DE SEGURIDAD: Si activamos Double Buffer pero la velocidad es 20MHz (3)
                if (doubleBuff == true && i2sSpeed == 3) {
                    i2sSpeed = 2; // Bajamos automáticamente a 16MHz
                    Serial.println(F("[SEGURIDAD] Doble Buffer activado. Bajando I2S a 16MHz para evitar reinicios."));
                }
                requiereReinicio = true;
            }else if (cursorSubmenu == 4) {
                latchBlank++; if (latchBlank > 4) latchBlank = 1;
                requiereReinicio = true;
            }else if (cursorSubmenu == 5) { // velocidad SD
                int idx = 0;
                for (int k = 0; k < SD_SPEED_NUM; k++) if (sdSpeedOpciones[k] == sdSpeed) idx = k;
                sdSpeed = sdSpeedOpciones[(idx + 1) % SD_SPEED_NUM];
                requiereReinicio = true;
            }else if (cursorSubmenu == 6) { // CLKPHASE
                clkPhase = !clkPhase;
                requiereReinicio = true;
            }else if (cursorSubmenu == 7) { // DRIVER
                driverIdx = (driverIdx + 1) % DRIVER_NUM;
                requiereReinicio = true;
            }else if (cursorSubmenu == 8) { // WIFI TX
                wifiTxPower = wifiTxOpciones[(wifiTxIndice(wifiTxPower) + 1) % WIFI_TX_NUM];
                aplicarWifiTxPower();
            }else if (cursorSubmenu == 9) {
                estadoActual = ESTADO_SUBMENU_MAPEADO_IR;
                cursorSubmenu = 0;
            }else if (cursorSubmenu == 10) {
                Preferences prefs;
                prefs.begin("retro-lite", false);
                prefs.remove("lastList"); 
                prefs.end();
                ESP.restart();
            }else if (cursorSubmenu == 11) {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }             
            break;
        
        case ESTADO_SUBMENU_MAPEADO_IR:
            if (cursorSubmenu == 0) {
                pasoMapeo = cursorSubmenu;
                tiempoInicioMapeo = millis();
                dibujarMenuOSD();
            } else if (cursorSubmenu == 1) {
                pasoMapeo = cursorSubmenu;
                tiempoInicioMapeo = millis();
                dibujarMenuOSD();
            } else if (cursorSubmenu == 2) {
                pasoMapeo = cursorSubmenu;
                tiempoInicioMapeo = millis();
                dibujarMenuOSD();
            } else if (cursorSubmenu == 3) {
                pasoMapeo = cursorSubmenu;
                tiempoInicioMapeo = millis();
                dibujarMenuOSD();
            } else if (cursorSubmenu == 4) {
                pasoMapeo = cursorSubmenu;
                tiempoInicioMapeo = millis();
                dibujarMenuOSD();
            } else if (cursorSubmenu == 5) {
                pasoMapeo = cursorSubmenu;
                tiempoInicioMapeo = millis();
                dibujarMenuOSD();
            } else if (cursorSubmenu == 6) {
                pasoMapeo = cursorSubmenu;
                tiempoInicioMapeo = millis();
                dibujarMenuOSD();
            } else if (cursorSubmenu == 7) {
                pasoMapeo = cursorSubmenu;
                tiempoInicioMapeo = millis();
                dibujarMenuOSD();                      
            } else if (cursorSubmenu == 8) {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }
            break;

        case ESTADO_SUBMENU_ACTUALIZACION:
            if (cursorSubmenu == 0) {
                display->fillScreen(0);
                printMenuCentrado(msgOr("OTA", "reset", "Reiniciando para"), 8, display->color565(255, 255, 255), offset);
                printMenuCentrado(msgOr("OTA", "buscar", "Buscar Update"), 18, display->color565(255, 255, 255), offset);
                display->flipDMABuffer();
        
                delay(3000);
                triggerActualizacionOTA();
            } else if (cursorSubmenu == 1) {
                display->fillScreen(0);
                printMenuCentrado(msgOr("OTA", "reset", "Reiniciando para"), 8, display->color565(255, 255, 255), offset);
                printMenuCentrado(msgOr("OTA", "buscar", "Buscar Update"), 18, display->color565(255, 255, 255), offset);
                display->flipDMABuffer();
        
                delay(3000);
                Preferences prefs;
                prefs.begin("sistema", false);
                prefs.remove("idiomas_res"); // limpiamos resultado anterior
                prefs.remove("idiomas_ok");
                prefs.putBool("idiomas_pending", true);
                prefs.end();

                delay(300);
                ESP.restart();
            } else {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }
            break;
        
        case ESTADO_SUBMENU_FTP:
            if (cursorSubmenu == 0) {
                display->fillScreen(0);
                printMenuCentrado(msgOr("FTP", "reset", "Reiniciando para"), 8, display->color565(255, 255, 255), offset);
                printMenuCentrado(msgOr("FTP", "iniciar", "Iniciar FTP"), 18, display->color565(255, 255, 255), offset);
                display->flipDMABuffer();

                Serial.println(F("[MENU] Activando Modo FTP y reiniciando..."));

                Preferences prefs;
                prefs.begin("sistema", false);
                prefs.putBool("ftp_mode", true);
                prefs.end();

                delay(3000);
                ESP.restart();
            } else if (cursorSubmenu == 1) {
                estadoActual = ESTADO_MENU_PRINCIPAL;
            }
            break;

        case ESTADO_SUBMENU_IDIOMA:
            if (cursorSubmenu < listaIdiomas.size()) {
                strlcpy(idiomaActivo, listaIdiomas[cursorSubmenu].c_str(), sizeof(idiomaActivo));
        
                // Liberamos el JSON actual y cargamos el nuevo para que el menú cambie al instante
                liberarIdiomaMenu();
                cargarIdiomaMenu();
        
                // Guardar en Preferences para que persista al reiniciar
                Preferences prefs;
                prefs.begin("retro-lite", false);
                prefs.putString("lang", idiomaActivo);
                prefs.end();
        
                // Feedback visual
                for(int i = 0; i < 3; i++) { 
                    display->fillScreen(0); display->flipDMABuffer(); delay(80); 
                    dibujarMenuOSD(); delay(80); 
                }
        
                estadoActual = ESTADO_MENU_PRINCIPAL;
            } else {
                estadoActual = ESTADO_MENU_PRINCIPAL;   
            }
            break;
        default:
            // En los demás submenús, una pulsación larga vuelve al menú principal
            estadoActual = ESTADO_MENU_PRINCIPAL;
            break;
    }

    if (estadoActual != ESTADO_GIFS && estadoActual != ESTADO_ARCADE) {
        menuNeedsRedraw = true;
    }

}

void  ejecutarAccionNavegar(int paso) {

    switch (estadoActual) {
        case ESTADO_GIFS:
            // Un toque corto mientras hay GIFs también abre el menú
            interrumpirReproduccion = true;
            cargarNombresPlaylists();
            cargarNombresIdiomas();
            cargarIdiomaMenu();
            estadoActual = ESTADO_MENU_PRINCIPAL;
            cursorPrincipal = 0;
            break;

        case ESTADO_MENU_PRINCIPAL:
            cursorPrincipal += paso;
            if (cursorPrincipal > 13) cursorPrincipal = 0;
            if (cursorPrincipal < 0) cursorPrincipal = 13;
            break;

        case ESTADO_SUBMENU_PLAYLIST:
            cursorSubmenu += paso;
            if (cursorSubmenu > listaPlaylists.size()) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = (int)listaPlaylists.size();
            break;

        case ESTADO_SUBMENU_REPRODUCCION:
            cursorSubmenu += paso;
            if (cursorSubmenu > 3) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = 3;
            break;

        case ESTADO_SUBMENU_TEXTO:
            cursorSubmenu += paso;
            if (cursorSubmenu > 8) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = 8;
            break;    

        case ESTADO_SUBMENU_BRILLO:
        {
            int br = (brightness * 100) / 255;
            // Aquí el brillo sube o baja de 5 en 5 según el botón pulsado
            br += (paso * 5); 
            // Comportamiento ciclico, da la vuelta completa
            if (br > 100) br = 5; // Si pasa de 100, vuelve al mínimo
            if (br < 5) br = 100; // Si baja de 5, salta al máximo
            brightness = (br * 255) / 100;
            display->setBrightness8(brightness);
        }    
            break;

        case ESTADO_SUBMENU_WIFI:
            cursorSubmenu += paso;
            if (cursorSubmenu > 5) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = 5;
            break;
                
        case ESTADO_SUBMENU_RELOJ:
            cursorSubmenu += paso;
            if (cursorSubmenu > 6) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = 6;
            break;
 
        case ESTADO_SUBMENU_RELOJ_LITE:
            cursorSubmenu += paso;
            if (cursorSubmenu > 5) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = 5;
            break;
 
        case ESTADO_SUBMENU_RELOJ_DIN:
            cursorSubmenu += paso;
            if (cursorSubmenu > 3) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = 3;
            break;

        case ESTADO_SUBMENU_TIEMPO:
            cursorSubmenu += paso;
            if (cursorSubmenu > 1) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = 1;
            break;

        case ESTADO_SUBMENU_TEMPORIZADOR:
            // Si intentamos "Subir" (paso -1) estando en las filas de tiempo (1 o 2)
            if (paso == -1 && (cursorSubmenu == 1 || cursorSubmenu == 2)) {
                if (cursorSubmenu == 1) { // Fila ON
                    mOn += 5;
                    if (mOn >= 60) { mOn = 0; hOn++; }
                    if (hOn >= 24) hOn = 0;
                } else { // Fila OFF
                    mOff += 5;
                    if (mOff >= 60) { mOff = 0; hOff++; }
                    if (hOff >= 24) hOff = 0;
                }
                // No movemos el cursor, solo actualizamos el valor
            } else {
                // En cualquier otro caso
                cursorSubmenu += paso;
            if (cursorSubmenu > 3) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = 3;
            }
            break;

        case ESTADO_SUBMENU_AVANZADO:
            cursorSubmenu += paso;
            if (cursorSubmenu > 11) cursorSubmenu = 0; 
            if (cursorSubmenu < 0) cursorSubmenu = 11;
            break;

        case ESTADO_SUBMENU_MAPEADO_IR:
            cursorSubmenu += paso;
            if (cursorSubmenu > 8) cursorSubmenu = 0; 
            if (cursorSubmenu < 0) cursorSubmenu = 8;
            break;

        case ESTADO_SUBMENU_ACTUALIZACION:
            cursorSubmenu += paso;
            if (cursorSubmenu > 2) cursorSubmenu = 0; 
            if (cursorSubmenu < 0) cursorSubmenu = 2; 
            break;

        case ESTADO_SUBMENU_FTP:
            cursorSubmenu += paso;
            if (cursorSubmenu > 1) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = 1;
            break;

        case ESTADO_SUBMENU_IDIOMA:
            cursorSubmenu += paso;
            if (cursorSubmenu > (int)listaIdiomas.size()) cursorSubmenu = 0;
            if (cursorSubmenu < 0) cursorSubmenu = (int)listaIdiomas.size();
            break;
    }

    dibujarMenuOSD();
    
}

// ====================================================================
//                       MOTOR DE DIBUJO OSD 
// ====================================================================
void dibujarMenuOSD() {

    // Si estamos esperando una pulsación del mando, mostramos pantalla de espera
    if (pasoMapeo != -1) {
        display->fillScreen(0);
        printMenuCentrado(msgOr("SUBMENU_MAPEADO_IR", "pulsar", "Pulsar Boton IR"), 12, display->color565(255, 255, 0), offset);
        display->flipDMABuffer();
        return; 
    }

    display->fillScreen(0); // Fondo negro limpio
    display->setTextSize(1); // forzamos tamaño del texto a 1 por si venimos del modo Texto

    // Buffer para construir títulos dinámicos con paginación
    char titleBuf[32]; 

    // ----------------------------------------------------------------
    // 1. DIBUJO DEL MENÚ PRINCIPAL
    // ----------------------------------------------------------------
    if (estadoActual == ESTADO_MENU_PRINCIPAL) {
        
        // Lógica de Paginación (3 ítems por página)
        int pagina = cursorPrincipal / 3; 
        int primerItem = pagina * 3;

        // Título con centrado automático. Usa el espacio del JSON (ej: "MENU PRINCIPAL ") y añade la página
        snprintf(titleBuf, sizeof(titleBuf), "%s%d/5", msgOr("MENU", "titulo", "MENU PRINCIPAL"), pagina + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100)); // Separador

        // Dibujar los 3 ítems de la página actual
        for (int i = 0; i < 3; i++) {
            int itemIndex = primerItem + i;
            if (itemIndex > 13) break; // Tenemos 14 opciones (0 a 13)

            int yPos = 9 + (i * 8);

            // Dibujar el Cursor '>'
            if (cursorPrincipal == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0)); // Amarillo para la selección
                display->setCursor(offset + 2, yPos);
                display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Blanco para el texto seleccionado
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Gris para los no seleccionados
            }

            display->setCursor(offset + 10, yPos);

            // Nombres e Indicadores Rápidos
            switch (itemIndex) {
                case 0: display->print(msgOr("MENU", "playlists", "Playlists")); break;
                case 1: display->print(msgOr("MENU", "reproduccion", "Reproduccion")); break;
                case 2: 
                    // El JSON ya incluye "Brillo: "
                    display->printf("%s%d%%", msgOr("MENU", "brillo", "Brillo: "), (brightness * 100) / 255); 
                    break;
                case 3: display->printf("%s[%s]", msgOr("MENU", "wifi", "WiFi: "), wifiEnable ? msgOr("ESTADOS", "on", "ON") : msgOr("ESTADOS", "off", "OFF")); break;
                case 4: display->printf("%s[%s]", msgOr("MENU", "reloj", "Reloj: "), clockEnable ? msgOr("ESTADOS", "on", "ON") : msgOr("ESTADOS", "off", "OFF")); break;
                case 5: display->printf("%s[%s]", msgOr("MENU", "texto", "Texto: "), textEnable ? msgOr("ESTADOS", "on", "ON") : msgOr("ESTADOS", "off", "OFF")); break;
                case 6: display->printf("%s[%s]", msgOr("MENU", "clima", "Clima: "), weatherEnable ? msgOr("ESTADOS", "on", "ON") : msgOr("ESTADOS", "off", "OFF")); break;
                case 7: display->printf("%s[%s]", msgOr("MENU", "timer", "Temporizador: "), timerEnable ? msgOr("ESTADOS", "on", "ON") : msgOr("ESTADOS", "off", "OFF")); break;
                case 8: display->print(msgOr("MENU", "avanzado", "Avanzado")); break;
                case 9: display->print(msgOr("MENU", "actualizacion", "Actualizacion")); break;
                case 10: display->print(msgOr("MENU", "ftp", "Explorador SD")); break;
                case 11: display->print(msgOr("MENU", "idioma", "Idioma")); break;
                case 12: display->print(msgOr("ESTADOS", "guardar", "Guardar")); break;
                case 13: display->print(msgOr("ESTADOS", "salir", "Salir")); break;
            }
        }
    }
    // ----------------------------------------------------------------
    // 2. DIBUJO SUBMENÚ: PLAYLISTS 
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_PLAYLIST) {
        // Título con centrado automático
        printMenuCentrado(msgOr("SUBMENU_PLAYLIST", "titulo", "PLAYLISTS"), 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int totalOpciones = listaPlaylists.size() + 1; 
        int pag = cursorSubmenu / 3;
        int inicio = pag * 3;

        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex >= totalOpciones) break;

            int yPos = 9 + (i * 8);
            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0));
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255));
            } else {
                display->setTextColor(display->color565(150, 150, 150));
                display->setCursor(offset + 2, yPos); display->print(" ");
            }

            display->setCursor(offset + 10, yPos);
            if (itemIndex < listaPlaylists.size()) {
                display->print(listaPlaylists[itemIndex]);
            } else {
                display->print(msgOr("ESTADOS", "volver", "Volver"));
            }
        }
    }
    // ----------------------------------------------------------------
    // 3. DIBUJO SUBMENÚ: REPRODUCCIÓN
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_REPRODUCCION) {
         int pagReproduccion = cursorSubmenu / 3; 

         // Título con centrado automático y paginado
        snprintf(titleBuf, sizeof(titleBuf), "%s%d/2", msgOr("SUBMENU_REPRODUCCION", "titulo", "REPRODUCCION"), pagReproduccion + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int inicio = pagReproduccion * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 3) break; 

            int yPos = 9 + (i * 8);

            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0)); // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }

            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0: display->printf("%s%s", msgOr("SUBMENU_REPRODUCCION", "modo", "Modo: "), (modoVisual == 0 ? msgOr("ESTADOS", "modo_gifs", "GIFs") : msgOr("ESTADOS", "modo_reloj","Reloj"))); break;
                case 1: display->printf("%s%s", msgOr("SUBMENU_REPRODUCCION", "aleatorio", "Aleatorio"), (randomMode ? msgOr("ESTADOS", "si", "SI") : msgOr("ESTADOS", "no", "NO"))); break;
                case 2: 
                    {
                        const char* nombresArcade[] = {"OFF", "Batocera", "Recalbox", "ReplayOS", "RetroBat"};
                        // Aseguramos que el índice no se salga del array por seguridad
                        int indexArcade = (arcadeEnable >= 0 && arcadeEnable <= 4) ? arcadeEnable : 0;
                        display->printf("%s%s", msgOr("SUBMENU_REPRODUCCION", "arcade", "Arcade: "), nombresArcade[indexArcade]);
                    }
                    break;
                case 3: display->print(msgOr("ESTADOS", "volver", "Volver")); break;
            }
        }
        
    }
    // ----------------------------------------------------------------
    // 4. DIBUJO SUBMENÚ: TEXTO
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_TEXTO) {
        int pagTexto = cursorSubmenu / 3;

        snprintf(titleBuf, sizeof(titleBuf), "%s%d/3", msgOr("SUBMENU_TEXTO", "titulo", "TEXTO "), pagTexto + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int inicio = pagTexto * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 8) break;                        // 9 opciones (0 a 8)
            int yPos = 9 + (i * 8);

            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0));  // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }

            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0: display->printf("%s: %s", msgOr("ESTADOS", "activar", "Activar"), (textEnable ? msgOr("ESTADOS", "si", "SI") : msgOr("ESTADOS", "no", "NO"))); break;
                case 1:
                    if (autoTextInt > 0) display->printf("%s%d GIF", msgOr("SUBMENU_TEXTO", "cada", "Cada: "), autoTextInt);
                    else                 display->printf("%sOFF", msgOr("SUBMENU_TEXTO", "cada", "Cada: "));
                    break;
                case 2: display->printf("%s%ds", msgOr("SUBMENU_TEXTO", "ver", "Ver: "), textDuration); break;
                case 3:
                    {
                        const char* llavesColores[] = {"blanco", "rojo", "verde", "azul", "amarillo", "cian", "magenta", "naranja", "rosa"};
                        int idx = -1;
                        for (int k = 0; k < TOTAL_COLORES; k++) if (listaColores[k].colorRGB == textoScrollColor) { idx = k; break; }
                        if (idx < 0) display->printf("%s#%06X", msgOr("SUBMENU_TEXTO", "color", "Color: "), (unsigned)(textoScrollColor & 0xFFFFFF));
                        else         display->printf("%s%s", msgOr("SUBMENU_TEXTO", "color", "Color: "), msg("COLORES", llavesColores[idx]));
                    }
                    break;
                case 4: display->printf("%s%dms", msgOr("SUBMENU_TEXTO", "paso", "Paso: "), textoScrollVelocidad); break;
                case 5:
                    {
                        const char* nombresFuente[] = {"Bold", "Light", "Regular", "SemiBold"};
                        display->printf("%s%s", msgOr("SUBMENU_TEXTO", "fuente", "Fuente: "), nombresFuente[constrain(textoFuenteIdx, 0, 3)]);
                    }
                    break;
                case 6:
                    {
                        const char* nombresFx[] = {"Scroll", "Subir", "Letras", "Fundido", "Lluvia"};
                        display->printf("%s%s", msgOr("SUBMENU_TEXTO", "efecto", "Efecto: "), nombresFx[constrain(textoEfecto, 0, 4)]);
                    }
                    break;
                case 7: display->printf("%s%.1fs", msgOr("SUBMENU_TEXTO", "pausa", "Pausa: "), textoPausaMs / 1000.0f); break;
                case 8: display->print(msg("ESTADOS", "volver")); break;
            }
        }
    }
    // ----------------------------------------------------------------
    // 5. DIBUJO SUBMENÚ: BRILLO
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_BRILLO) {
        // Título con centrado automático
        printMenuCentrado(msgOr("SUBMENU_BRILLO", "titulo", "BRILLO"), 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int porcentaje = (brightness * 100) / 255;
        display->setTextColor(display->color565(255, 255, 255));
        display->setCursor(offset + 55, 10);
        display->printf("%d%%", porcentaje);

        // Dibujo de la Barra de Progreso
        int anchoBarra = 108; // Ancho total de la barra en píxeles
        int xBarra = offset + 10;
        int yBarra = 18;
        int hBarra = 4; // Alto de la barra

        // Borde de la barra (Gris oscuro)
        display->drawRect(xBarra, yBarra, anchoBarra, hBarra, display->color565(50, 50, 50));

        // Relleno de la barra según porcentaje
        int relleno = (porcentaje * (anchoBarra - 2)) / 100;
        display->fillRect(xBarra + 1, yBarra + 1, relleno, hBarra - 2, display->color565(0, 255, 0)); // Verde
        
        // Info en la parte inferior
        display->setCursor(offset + 10, 25); 
        display->setTextColor(display->color565(150, 150, 150));
        display->print(msgOr("SUBMENU_BRILLO", "click_ok", "Click:+5  Hold:OK"));
    }
    // ----------------------------------------------------------------
    // 6. DIBUJO SUBMENÚ: WIFI
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_WIFI) {
        int pagWifi = cursorSubmenu / 3;

        // Título con centrado automático
        snprintf(titleBuf, sizeof(titleBuf), "%s%d/2", msgOr("SUBMENU_WIFI", "titulo", "WIFI"), pagWifi + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int inicio = pagWifi * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 5) break;
            int yPos = 9 + (i * 8);

            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0));  // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }

            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0: display->printf("%s: %s", msgOr("ESTADOS", "activar", "Activar"), (wifiEnable ? msgOr("ESTADOS", "si", "SI") : msgOr("ESTADOS", "no", "NO"))); break;
                case 1: display->print(msgOr("SUBMENU_WIFI", "anadir_red", "Anadir red WiFi")); break;
                case 2: display->printf("%s%s", msgOr("SUBMENU_WIFI", "control_app","Control APP: "), (confiAppEnable ? msgOr("ESTADOS", "si", "SI") : msgOr("ESTADOS", "no", "NO"))); break;
                case 3: display->printf("%s%s", msgOr("SUBMENU_WIFI", "mostrar_ip", "Mostrar IP: "), (mostrarIP ? msgOr("ESTADOS", "si", "SI") : msgOr("ESTADOS", "no", "NO"))); break;
                case 4: display->printf("IP: %s", WiFi.localIP().toString().c_str()); break;
                case 5: display->print(msgOr("ESTADOS", "volver", "Volver")); break;
            } 
        }
     
    }
    // ----------------------------------------------------------------
    // 7. DIBUJO SUBMENÚ: RELOJ
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_RELOJ) {
        int pagReloj = cursorSubmenu / 3;
 
        snprintf(titleBuf, sizeof(titleBuf), "%s%d/3", msgOr("SUBMENU_RELOJ", "titulo", "RELOJ"), pagReloj + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));
 
        int inicio = pagReloj * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 6) break;                        // 7 opciones (0 a 6)
            int yPos = 9 + (i * 8);
 
            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0));  // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }
 
            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0: display->printf("%s: %s", msgOr("ESTADOS", "activar", "Activar"), (clockEnable ? msgOr("ESTADOS", "si", "SI") : msgOr("ESTADOS", "no", "NO"))); break;
                case 1: display->printf("%s%d GIF", msgOr("SUBMENU_RELOJ", "cada", "Cada: "), autoClockInt); break;
                case 2: display->printf("%s%ds", msgOr("SUBMENU_RELOJ", "ver", "Ver: "), clockDuration); break;
                case 3: display->printf("%s%s", msgOr("SUBMENU_RELOJ", "tipo", "Tipo: "),
                                        relojTipo ? msgOr("SUBMENU_RELOJ", "tipo_dinamico", "Dinamico")
                                                  : msgOr("SUBMENU_RELOJ", "tipo_lite", "Lite")); break;
                case 4: display->print(msgOr("SUBMENU_RELOJ", "menu_lite", "Opciones Lite")); break;
                case 5: display->print(msgOr("SUBMENU_RELOJ", "menu_dinamico", "Opciones Dinamico >>")); break;
                case 6: display->print(msgOr("ESTADOS", "volver", "Volver")); break;
            }
        }
    }
    // ----------------------------------------------------------------
    // 7.1 DIBUJO SUBMENÚ: RELOJ -> LITE
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_RELOJ_LITE) {
        int pagLite = cursorSubmenu / 3;
 
        snprintf(titleBuf, sizeof(titleBuf), "%s%d/2", msgOr("SUBMENU_RELOJ", "titulo_lite", "RELOJ LITE "), pagLite + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));
 
        int inicio = pagLite * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 5) break;                        // 6 opciones (0 a 5)
            int yPos = 9 + (i * 8);
 
            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0));  // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }
 
            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0:
                    {
                        const char* nombresEstilos[] = {"Solid", "Aurora", "Rainbow", "Gradient", "Fuego", "Glitch"};
                        display->printf("%s%s", msgOr("SUBMENU_RELOJ", "estilo", "Estilo: "), nombresEstilos[clockStyle]);
                    }
                    break;
                case 1:
                    {
                        const char* llavesColores[] = {"blanco", "rojo", "verde", "azul", "amarillo", "cian", "magenta", "naranja", "rosa"};
                        if (clockColorIndex < 0) display->printf("%s#%06X", msgOr("SUBMENU_RELOJ", "color", "Color: "), (unsigned)(clockColor & 0xFFFFFF));
                        else display->printf("%s%s", msgOr("SUBMENU_RELOJ", "color", "Color: "), msg("COLORES", llavesColores[clockColorIndex]));
                    }
                    break;
                case 2:
                    {
                        // Nombre sin extensión y recortado para que quepa en los 128 px
                        char nombre[13];
                        if (clockBg[0] == '\0') {
                            strlcpy(nombre, msgOr("SUBMENU_RELOJ", "fondo_ninguno", "Negro"), sizeof(nombre));
                        } else {
                            strlcpy(nombre, clockBg, sizeof(nombre));
                            char *punto = strrchr(nombre, '.');
                            if (punto) *punto = '\0';
                        }
                        display->printf("%s%s", msgOr("SUBMENU_RELOJ", "fondo", "Fondo: "), nombre);
                    }
                    break;
                case 3:
                    {
                        const char* posNombres[3] = {
                            msgOr("SUBMENU_RELOJ", "pos_izq", "Izquierda"),
                            msgOr("SUBMENU_RELOJ", "pos_centro", "Centro"),
                            msgOr("SUBMENU_RELOJ", "pos_der", "Derecha")
                        };
                        display->printf("%s%s", msgOr("SUBMENU_RELOJ", "posicion", "Posicion: "), posNombres[constrain(clockPos, 0, 2)]);
                    }
                    break;
                case 4: display->printf("%s%s", msgOr("SUBMENU_RELOJ", "transicion", "Transicion: "), (transitionEnable ? msgOr("ESTADOS", "si", "SI") : msgOr("ESTADOS", "no", "NO"))); break;
                case 5: display->print(msgOr("ESTADOS", "volver", "Volver")); break;
            }
        }
    }
    // ----------------------------------------------------------------
    // 7.2 DIBUJO SUBMENÚ: RELOJ -> DINAMICO
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_RELOJ_DIN) {
        int pagDin = cursorSubmenu / 3;
 
        snprintf(titleBuf, sizeof(titleBuf), "%s%d/2", msgOr("SUBMENU_RELOJ", "titulo_dinamico", "RELOJ DIN "), pagDin + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));
 
        int inicio = pagDin * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 3) break;                        // 4 opciones (0 a 3)
            int yPos = 9 + (i * 8);
 
            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0));  // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }
 
            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0:   // %.13s recorta el nombre del tema para que quepa en pantalla
                    display->printf("%s%.13s", msgOr("SUBMENU_RELOJ", "tema", "Tema: "), RD_CARAS[dynTema - 1].nombre);
                    break;
                case 1:
                    {
                        const char* modoNombres[3] = {
                            msgOr("SUBMENU_RELOJ", "modo_fijo", "Fijo"),
                            msgOr("SUBMENU_RELOJ", "modo_aleatorio", "Aleatorio"),
                            msgOr("SUBMENU_RELOJ", "modo_rotar", "Rotar")
                        };
                        display->printf("%s%s", msgOr("SUBMENU_RELOJ", "modo", "Modo: "), modoNombres[constrain(dynModo, 0, 2)]);
                    }
                    break;
                case 2: display->printf("%s%dmin", msgOr("SUBMENU_RELOJ", "rotar", "Rotar: "), dynRotMin); break;
                case 3: display->print(msgOr("ESTADOS", "volver", "Volver")); break;
            }
        }
    }
    // ----------------------------------------------------------------
    // 8. DIBUJO SUBMENÚ: TIEMPO
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_TIEMPO) {
        // Título con centrado automático
        printMenuCentrado(msgOr("SUBMENU_CLIMA", "titulo", "CLIMA"), 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        // Opción: Activar
        int y0 = 13;
        if (cursorSubmenu == 0) {
            display->setTextColor(display->color565(255, 255, 0)); // Cursor Amarillo
            display->setCursor(offset + 2, y0); display->print(">");
            display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
        } else {
            display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
            display->setCursor(offset + 2, y0); display->print(" ");
        }
        display->setCursor(offset + 10, y0);
        display->printf("%s: %s", msgOr("ESTADOS", "activar", "Activar"), (weatherEnable ? msgOr("ESTADOS", "si", "SI") : msgOr("ESTADOS", "no", "NO")));

        // Opción: Volver
        int y1 = 23;
        if (cursorSubmenu == 1) {
            display->setTextColor(display->color565(255, 255, 0)); // Cursor Amarillo
            display->setCursor(offset + 2, y1); display->print(">");
            display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
        } else {
            display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
            display->setCursor(offset + 2, y1); display->print(" ");
        }
        display->setCursor(offset + 10, y1);
        display->print(msgOr("ESTADOS", "volver", "Volver"));
    }
    // ----------------------------------------------------------------
    // 9. DIBUJO SUBMENÚ: TEMPORIZADOR
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_TEMPORIZADOR) {
        int pagTimer = cursorSubmenu / 3; 
        
        // Título con centrado automático y paginado
        snprintf(titleBuf, sizeof(titleBuf), "%s%d/2", msgOr("SUBMENU_TEMPORIZADOR", "titulo", "TEMPORIZADOR"), pagTimer + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int inicio = pagTimer * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 3) break; 

            int yPos = 9 + (i * 8);

            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0)); // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }

            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0: display->printf("%s: %s", msgOr("ESTADOS", "activar", "Activar"), (timerEnable ? msgOr("ESTADOS", "si", "SI") : msgOr("ESTADOS", "no", "NO"))); break;
                case 1: display->printf("ON:  %02d:%02d", hOn, mOn); break; // Texto fijo NO esta en JSON
                case 2: display->printf("OFF: %02d:%02d", hOff, mOff); break; // Texto fijo NO esta en JSON
                case 3: display->print(msgOr("ESTADOS", "volver", "Volver")); break;
            }
        }
    }
    // ----------------------------------------------------------------
    // 10. DIBUJO SUBMENÚ: AVANZADO
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_AVANZADO) {
        int pagAv = cursorSubmenu / 3; 
        
        // Título con centrado automático y paginado
        snprintf(titleBuf, sizeof(titleBuf), "%s%d/4", msgOr("SUBMENU_AVANZADO", "titulo", "AVANZADO"), pagAv + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int inicio = pagAv * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 11) break; 

            int yPos = 9 + (i * 8);
            
            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0)); // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }

            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0: {
                    const char* speeds[] = {"8MHz", "10MHz", "16MHz", "20MHz"};
                    display->printf("%s%s", msgOr("SUBMENU_AVANZADO", "Speed", "I2sSpeed: "), speeds[i2sSpeed]); 
                } break;
                case 1: display->printf("%s%dHz", msgOr("SUBMENU_AVANZADO", "refresco", "Refresco: "), refreshMin); break;
                case 2: display->printf("%s%d%%", msgOr("SUBMENU_REPRODUCCION", "gifdelay", "Delay GIF:"), gifDelayPct); break;
                case 3: display->printf("%s%s", msgOr("SUBMENU_AVANZADO", "buffer", "Buffer: "), doubleBuff ? msgOr("ESTADOS", "on", "ON") : msgOr("ESTADOS", "off", "OFF")); break;
                case 4: display->printf("%s%d", msgOr("SUBMENU_AVANZADO", "antighos", "AntiGhos: "), latchBlank); break;
                case 5: display->printf("%s%dMHz", msgOr("SUBMENU_AVANZADO", "sdspeed", "Lectura SD: "), sdSpeed); break;
                case 6: display->printf("%s%s", msgOr("SUBMENU_AVANZADO", "clkphase", "ClkPhase: "), clkPhase ? msgOr("ESTADOS", "on", "ON") : msgOr("ESTADOS", "off", "OFF")); break;
                case 7: display->printf("%s%s", msgOr("SUBMENU_AVANZADO", "driver", "Driver: "), driverNombres[driverIdx]); break;
                case 8: display->printf("%s%sdBm", msgOr("SUBMENU_AVANZADO", "wifitx", "WiFi TX: "), wifiTxEtiquetas[wifiTxIndice(wifiTxPower)]); break;
                case 9: display->print(msgOr("SUBMENU_AVANZADO", "mapear", "Mapear Mando IR")); break;
                case 10: display->print(msgOr("SUBMENU_AVANZADO", "reset", "Reset")); break;
                case 11: display->print(msgOr("ESTADOS", "volver", "Volver")); break;
            }
        }
    }
    // ----------------------------------------------------------------
    // 10.1.  DIBUJO SUBMENÚ: AVANZADO -> MAPEADO IR
    // ----------------------------------------------------------------
    if (estadoActual == ESTADO_SUBMENU_MAPEADO_IR) {
        
        int pagAv = cursorSubmenu / 3; 
        
        // Título con centrado automático y paginado
        snprintf(titleBuf, sizeof(titleBuf), "%s%d/3", msgOr("SUBMENU_MAPEADO_IR", "titulo", "MAPEAR MANDO"), pagAv + 1);
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int inicio = pagAv * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 8) break; 

            int yPos = 9 + (i * 8);
            
            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0)); // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }

            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0: display->printf("%s%d", msgOr("SUBMENU_MAPEADO_IR", "btn_on", "Encender: "), ir_btn_on); break;
                case 1: display->printf("%s%d", msgOr("SUBMENU_MAPEADO_IR", "btn_off", "Apagar: "), ir_btn_off); break;
                case 2: display->printf("%s%d", msgOr("SUBMENU_MAPEADO_IR", "btn_brillo_up", "Brillo +: "), ir_btn_up); break;
                case 3: display->printf("%s%d", msgOr("SUBMENU_MAPEADO_IR", "btn_brillo_down", "Brillo -: "), ir_btn_down); break;
                case 4: display->printf("%s%d", msgOr("SUBMENU_MAPEADO_IR", "btn_menu", "Menu: "), ir_btn_menu); break;
                case 5: display->printf("%s%d", msgOr("SUBMENU_MAPEADO_IR", "btn_ok", "Validar: "), ir_btn_ok); break;
                case 6: display->printf("%s%d", msgOr("SUBMENU_MAPEADO_IR", "btn_subir", "Subir: "), ir_btn_subir); break;
                case 7: display->printf("%s%d", msgOr("SUBMENU_MAPEADO_IR", "btn_bajar", "Bajar: "), ir_btn_bajar); break;
                case 8: display->print(msgOr("ESTADOS", "volver", "Volver")); break;
            }
        }
    }
    // ----------------------------------------------------------------
    // 11. DIBUJO SUBMENÚ: ACTUALIZACIÓN
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_ACTUALIZACION) {
        int pagOTA = cursorSubmenu / 3;

        // Título con centrado automático
        snprintf(titleBuf, sizeof(titleBuf), msgOr("SUBMENU_ACTUALIZACION", "titulo", "ACTUALIZACION"));
        printMenuCentrado(titleBuf, 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int inicio = pagOTA * 3;
        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex > 2) break;
            int yPos = 9 + (i * 8);

            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0));  // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }

            display->setCursor(offset + 10, yPos);
            switch (itemIndex) {
                case 0: display->print(msgOr("SUBMENU_ACTUALIZACION", "buscar_ota", "Buscar Update")); break;
                case 1: display->print(msgOr("SUBMENU_ACTUALIZACION", "buscar_idioma", "Descargar Idiomas")); break;
                case 2: display->print(msgOr("ESTADOS", "volver", "Volver")); break;
            } 
        }
    }
    // ----------------------------------------------------------------
    // 12. DIBUJO SUBMENÚ: FTP
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_FTP) {
        // Título con centrado automático
        printMenuCentrado(msgOr("SUBMENU_FTP", "titulo", "ARCHIVOS SD"), 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        // Opción: Estado
        int y0 = 13;
        if (cursorSubmenu == 0) {
            display->setTextColor(display->color565(255, 255, 0)); // Cursor Amarillo
            display->setCursor(offset + 2, y0); display->print(">");
            display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
        } else {
            display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
            display->setCursor(offset + 2, y0); display->print(" "); 
        }
        display->setCursor(offset + 10, y0);
        display->printf(msgOr("SUBMENU_FTP", "activar", "Iniciar FTP"));

        // Opción: Volver
        int y1 = 23;
        if (cursorSubmenu == 1) {
            display->setTextColor(display->color565(255, 255, 0)); // Cursor Amarillo
            display->setCursor(offset + 2, y1); display->print(">"); // Texto Blanco
            display->setTextColor(display->color565(255, 255, 255)); // Texto Gris
        } else {
            display->setTextColor(display->color565(150, 150, 150)); 
            display->setCursor(offset + 2, y1); display->print(" ");
        }
        display->setCursor(offset + 10, y1);
        display->print(msgOr("ESTADOS", "volver", "Volver"));
    }
    // ----------------------------------------------------------------
    // 13. DIBUJO SUBMENÚ: IDIOMA
    // ----------------------------------------------------------------
    else if (estadoActual == ESTADO_SUBMENU_IDIOMA) {
        // Título con centrado automático
        printMenuCentrado(msgOr("SUBMENU_IDIOMA", "titulo", "IDIOMA"), 0, display->color565(0, 255, 255), offset);
        display->drawLine(offset, 7, offset + panelW, 7, display->color565(100, 100, 100));

        int totalOpciones = listaIdiomas.size() + 1; 
        int pag = cursorSubmenu / 3;
        int inicio = pag * 3;

        for (int i = 0; i < 3; i++) {
            int itemIndex = inicio + i;
            if (itemIndex >= totalOpciones) break;

            int yPos = 9 + (i * 8);
            if (cursorSubmenu == itemIndex) {
                display->setTextColor(display->color565(255, 255, 0)); // Cursor Amarillo
                display->setCursor(offset + 2, yPos); display->print(">");
                display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
            } else {
                display->setTextColor(display->color565(150, 150, 150)); // Texto Gris
                display->setCursor(offset + 2, yPos); display->print(" ");
            }

            display->setCursor(offset + 10, yPos);
            if (itemIndex < listaIdiomas.size()) {
                display->print(listaIdiomas[itemIndex]);
            } else {
                display->print(msgOr("ESTADOS", "volver", "Volver"));
            }
        }
    }

    display->flipDMABuffer(); // Volcamos a los LEDs
}

// ====================================================================
//                     FUNCIONES CORE ANIMATED GIF
// ====================================================================
void GIFDraw(GIFDRAW *pDraw) {
    uint8_t *s;
    uint16_t *usPalette;
    static uint16_t usTemp[320];
    int x, y, iWidth, iCount;
    if (!display) return;
    int baseX = pDraw->iX + x_offset;
    iWidth = pDraw->iWidth;
    if (iWidth > panelW) iWidth = panelW; 
    usPalette = pDraw->pPalette;
    y = pDraw->iY + pDraw->y + y_offset;
    s = pDraw->pPixels;

    if (pDraw->ucHasTransparency) { 
        iCount = 0;
        for (x = 0; x < iWidth; x++) {
            if (s[x] == pDraw->ucTransparent) {
                if (iCount) { 
                    for(int xOffset_ = 0; xOffset_ < iCount; xOffset_++ ){
                        display->drawPixel(baseX + x - iCount + xOffset_ + offset, y, usTemp[xOffset_]);
                    }
                    iCount = 0;
                }
            } else { usTemp[iCount++] = usPalette[s[x]]; }
        }
        if (iCount) {
            for(int xOffset_ = 0; xOffset_ < iCount; xOffset_++ ){
                display->drawPixel(baseX + x - iCount + xOffset_ + offset, y, usTemp[xOffset_]);
            }
        }
    } else { 
        s = pDraw->pPixels;
        for (x=0; x<iWidth; x++) display->drawPixel(baseX + x + offset, y, usPalette[*s++]);
    }
}

static void * GIFOpenFile(const char *fname, int32_t *pSize) {
    FSGifFile = SD.open(fname);
    if (FSGifFile) { *pSize = FSGifFile.size(); return (void *)&FSGifFile; }
    return NULL;
}

static void GIFCloseFile(void *pHandle) {
    File *f = static_cast<File *>(pHandle);
    if (f != NULL) f->close();
}

static int32_t GIFReadFile(GIFFILE *pFile, uint8_t *pBuf, int32_t iLen) {
    int32_t iBytesRead = iLen;
    File *f = static_cast<File *>(pFile->fHandle);
    if ((pFile->iSize - pFile->iPos) < iLen) iBytesRead = pFile->iSize - pFile->iPos - 1;
    if (iBytesRead <= 0) return 0;
    iBytesRead = (int32_t)f->read(pBuf, iBytesRead);
    pFile->iPos = f->position();
    return iBytesRead;
}

static int32_t GIFSeekFile(GIFFILE *pFile, int32_t iPosition) {
    File *f = static_cast<File *>(pFile->fHandle);
    f->seek(iPosition);
    pFile->iPos = (int32_t)f->position();
    return pFile->iPos;
}

// ====================================================================
//                     FUNCIONES RELOJ LITE
// ====================================================================
uint16_t hsvTo565(uint16_t h, uint8_t s, uint8_t v) {
    float fH = h / 60.0; float fS = s / 255.0; float fV = v / 255.0;
    float c = fV * fS; float x = c * (1 - fabs(fmod(fH, 2.0) - 1));
    float m = fV - c; float r, g, b;
    if (fH < 1) { r = c; g = x; b = 0; }
    else if (fH < 2) { r = x; g = c; b = 0; }
    else if (fH < 3) { r = 0; g = c; b = x; }
    else if (fH < 4) { r = 0; g = x; b = c; }
    else if (fH < 5) { r = x; g = 0; b = c; }
    else { r = c; g = 0; b = x; }
    return ((uint16_t)((r + m) * 31) << 11) | ((uint16_t)((g + m) * 63) << 5) | (uint16_t)((b + m) * 31);
}

void drawCustomChar(int x, int y, int index, uint16_t color, int scale) {
    for (int i = 0; i < 5; i++) {
        uint8_t line = font5x8[index][i];
        for (int j = 0; j < 8; j++) {
            if (line & (1 << j)) display->fillRect(x + (i * scale), y + (j * scale), scale, scale, color);
        }
    }
}

static bool leerCabeceraFondo(File &f, uint32_t &dataOffset, int &bpx, bool &topDown) {
    uint8_t cab[54];
    if (f.read(cab, 54) != 54 || cab[0] != 'B' || cab[1] != 'M') return false;

    // memcpy: el ESP32 no admite lecturas de 32 bits desalineadas
    int32_t  w, h;
    uint16_t bpp;
    uint32_t comp;
    memcpy(&dataOffset, cab + 10, 4);
    memcpy(&w,          cab + 18, 4);
    memcpy(&h,          cab + 22, 4);
    memcpy(&bpp,        cab + 28, 2);
    memcpy(&comp,       cab + 30, 4);

    topDown = (h < 0);
    if (topDown) h = -h;
    bpx = bpp / 8;

    // 128x32, 24 o 32 bits, sin compresión (3 = BITFIELDS, habitual en 32 bits)
    if (w != 128 || h != 32) return false;
    if (bpx != 3 && bpx != 4) return false;
    if (comp != 0 && comp != 3) return false;
    return true;
}

bool fondoRelojValido() {
    if (clockBg[0] == '\0') return false;
    char path[64];
    snprintf(path, sizeof(path), "/relojes/imagenes/%s", clockBg);
    File f = SD.open(path);
    if (!f) return false;
    uint32_t off; int bpx; bool td;
    bool ok = leerCabeceraFondo(f, off, bpx, td);
    f.close();
    if (!ok) Serial.printf(PSTR("[RELOJ] Fondo no valido: %s (debe ser BMP 128x32, 24/32 bits)\n"), path);
    return ok;
}

void dibujarFondoReloj(int ex = 0, int ey = 0, int ew = 0, int eh = 0) {
    char path[64];
    snprintf(path, sizeof(path), "/relojes/imagenes/%s", clockBg);
    File f = SD.open(path);
    if (!f) { display->fillScreen(0); return; }

    uint32_t dataOffset; int bpx; bool topDown;
    if (!leerCabeceraFondo(f, dataOffset, bpx, topDown)) {
        f.close(); display->fillScreen(0); return;
    }

    f.seek(dataOffset);
    uint8_t fila[128 * 4];
    const int rowBytes = 128 * bpx;

    // Lectura secuencial: un BMP normal guarda primero la fila de abajo
    for (int i = 0; i < 32; i++) {
        if (f.read(fila, rowBytes) < rowBytes) break;
        int y = topDown ? i : (31 - i);
        const bool filaExcl = (eh > 0 && y >= ey && y < ey + eh);
        for (int x = 0; x < 128; x++) {
            if (filaExcl && (offset + x) >= ex && (offset + x) < ex + ew) continue;   // zona del reloj
            const uint8_t *p = fila + x * bpx;           // orden BGR
            display->drawPixel(offset + x, y, display->color565(p[2], p[1], p[0]));
        }
    }
    f.close();
}

bool cargarFondoEnLienzo(GFXcanvas16 *c, int rx, int ry, int rw, int rh) {
    char path[64];
    snprintf(path, sizeof(path), "/relojes/imagenes/%s", clockBg);
    File f = SD.open(path);
    if (!f) return false;

    uint32_t dataOffset; int bpx; bool topDown;
    if (!leerCabeceraFondo(f, dataOffset, bpx, topDown)) { f.close(); return false; }

    const uint32_t rowBytes = 128 * bpx;
    const int xRel = rx - offset;                 // columna dentro de la imagen (0..127)
    uint8_t fila[128 * 4];
    uint16_t *buf = c->getBuffer();

    for (int j = 0; j < rh; j++) {
        int y = ry + j;
        int filaBMP = topDown ? y : (31 - y);
        f.seek(dataOffset + (uint32_t)filaBMP * rowBytes + (uint32_t)xRel * bpx);
        if (f.read(fila, rw * bpx) < rw * bpx) { f.close(); return false; }
        for (int i = 0; i < rw; i++) {
            const uint8_t *p = fila + i * bpx;     // BGR
            buf[j * rw + i] = display->color565(p[2], p[1], p[0]);
        }
    }
    f.close();
    return true;
}

int xInicioReloj(int anchoReloj) {
    switch (clockPos) {
        case 0:  return offset + CLOCK_MARGEN;
        case 2:  return offset + 128 - anchoReloj - CLOCK_MARGEN;
        default: return offset + (128 - anchoReloj) / 2;
    }
}

void drawCustomCharOn(Adafruit_GFX *g, int x, int y, int index, uint16_t color, int scale) {
    for (int i = 0; i < 5; i++) {
        uint8_t line = font5x8[index][i];
        for (int j = 0; j < 8; j++) {
            if (line & (1 << j)) g->fillRect(x + (i * scale), y + (j * scale), scale, scale, color);
        }
    }
}

void drawCustomCharSombraOn(Adafruit_GFX *g, int x, int y, int index, uint16_t color, int scale) {
    drawCustomCharOn(g, x + 1, y + 1, index, 0, scale);
    drawCustomCharOn(g, x, y, index, color, scale);
}

void cargarNombresFondos() {
    listaFondos.clear();
    File dir = SD.open("/relojes/imagenes");
    if (!dir) { Serial.println(F("[FONDOS] No se pudo abrir /relojes/imagenes")); return; }
    if (!dir.isDirectory()) { Serial.println(F("[FONDOS] /relojes/imagenes no es una carpeta")); dir.close(); return; }

    File f = dir.openNextFile();
    while (f && listaFondos.size() < MAX_FONDOS) {
        if (!f.isDirectory()) {
            String n = f.name();
            int p = n.lastIndexOf('/');
            if (p >= 0) n = n.substring(p + 1);
            String minus = n;
            minus.toLowerCase();
            if (n.length() >= 5 && n.length() <= 31 && n[0] != '.' && minus.endsWith(".bmp")) {
                listaFondos.push_back(n);
            }
        }
        f.close();
        f = dir.openNextFile();
    }
    if (f) f.close();
    dir.close();
    std::sort(listaFondos.begin(), listaFondos.end());
}

bool nombreFondoValido(const char* n) {
    if (!n) return false;
    if (n[0] == '\0') return true;
    size_t len = strlen(n);
    if (len < 5 || len > 31 || n[0] == '.') return false;
    if (strchr(n, '/') || strchr(n, '\\') || strstr(n, "..")) return false;
    if (strcasecmp(n + len - 4, ".bmp") != 0) return false;
    char path[64];
    snprintf(path, sizeof(path), "/relojes/imagenes/%s", n);
    return SD.exists(path);
}

void aplicarCambioFondoReloj() {
    salidaPorTiempoReloj = false;                      // la próxima entrada será "fresca": borra y repinta
    if (modoVisual == 1 && estadoActual == ESTADO_GIFS) relojReiniciar = true;
}

void mostrarRelojLite(bool conTransicion = false) {
    if(!display) return;

    if (relojDinamico > 0) { mostrarRelojDinamico(conTransicion); return; }

    if (arcadeEnable > 0 && estadoActual == ESTADO_ARCADE) return;

    // Memoria entre llamadas (variables globales, ver cabecera): en modo solo reloj esta función se vuelve
    // a llamar nada más terminar. Si la pantalla ya muestra el reloj no hay que limpiarla.
    bool continuacion = salidaPorTiempoReloj && (millis() - ultimaSalidaReloj < 1500);

    interrumpirReproduccion = false;
    relojReiniciar = false;
    bool reinicio = false;                                   // salida pedida para aplicar fondo/posición nuevos
    char lastTimeStr[9] = "";
    unsigned long lastColorMs = 0;

    // Solo los estilos animados necesitan actualizarse más de 1Hz
    // 1=Aurora 2=Rainbow, 4=Fuego, 5=Glitch
    const bool esAnimado = (clockStyle == 1 || clockStyle == 2 || clockStyle == 4 ||
                            clockStyle == 5);

    const bool conFondo   = fondoRelojValido();
    const int  nChars     = conFondo ? 5 : 8;               // "HH:MM" o "HH:MM:SS"
    const int  anchoReloj = (nChars - 1) * 16 + 15;         // 79 px con 5 caracteres

    // Geometría fija durante todo el reloj
    const int startY = (weatherEnable == 1 && weatherDataReady) ? 9 : 6;
    const int startX = conFondo ? xInicioReloj(anchoReloj) : offset;
    // Serial.printf(PSTR("[RELOJ] fondo=%d pos=%d nChars=%d ancho=%d startX=%d\n"),
    //               conFondo, clockPos, nChars, anchoReloj, startX);

    // Zona del lienzo: ancho del reloj + 1 px de sombra; 24 de alto + 1 de sombra, recortado al panel
    const int rx = startX, ry = startY;
    const int rw = anchoReloj + 1;
    const int rh = min(25, 32 - startY);

    // ¿Double buffer realmente activo?
    const bool dbActivo = doubleBuffActivo;

    // TRANSICIÓN DE ENTRADA (GIF → RELOJ)
    // Va ANTES de reservar el lienzo para no fragmentar la RAM (necesita ~26 KB contiguos).
    if (conTransicion) {
        if (!conFondo) transicionParticulasFormanRelojLite();
        else if (!dbActivo && transicionFormanRelojFondo(nChars, startX, startY)) continuacion = true;
    }

    // Lienzo para componer fondo + sombra + dígitos y volcarlo de una vez (evita el parpadeo)
    GFXcanvas16 *lienzo = nullptr;
    if (conFondo && !dbActivo) {
        lienzo = new (std::nothrow) GFXcanvas16(rw, rh);
        if (lienzo && !lienzo->getBuffer()) { delete lienzo; lienzo = nullptr; }
        if (!lienzo) Serial.println(F("[RELOJ] Sin RAM para el lienzo: se usa el repintado completo (puede parpadear)"));
    }
    Adafruit_GFX *dest = static_cast<Adafruit_GFX*>(display);
    if (lienzo) dest = lienzo;
    const int ox = lienzo ? rx : 0;
    const int oy = lienzo ? ry : 0;

    // Pintado inicial del fondo y de la barra de clima (una sola vez, solo con lienzo)
    if (lienzo) {
        if (continuacion) {
            // La pantalla ya tiene el reloj: se repinta el fondo SIN tocar la zona de los dígitos
            dibujarFondoReloj(rx, ry, rw, rh);
        } else {
            // Entrada desde otra pantalla (GIF, menú...): se borra y se pinta el fondo entero
            display->fillScreen(0);
            display->flipDMABuffer();
            dibujarFondoReloj();
        }
        if (weatherEnable == 1) dibujarBarraNotificacionesLite();
        display->flipDMABuffer();
    }

    unsigned long startTime = millis(); 
    while(millis() - startTime < (clockDuration * 1000UL) && !interrumpirReproduccion) {

        gestionarBotonMenu();
        leerControlRemoto();
        server.handleClient();
        verificarMarquesinaTCP();

        if (relojReiniciar) { relojReiniciar = false; reinicio = true; break; }   // lo pide la PWA al cambiar fondo/posición

        if (isSleeping || estadoActual != ESTADO_GIFS) {
            interrumpirReproduccion = true;
            break;
        }

        struct tm timeinfo;
        if (!getLocalTime(&timeinfo)) break;
        
        if (estadoActual == ESTADO_GIFS) {
            char fullTimeStr[9];
            strftime(fullTimeStr, sizeof(fullTimeStr), "%H:%M:%S", &timeinfo);

            const bool segundoCambio  = (strcmp(fullTimeStr, lastTimeStr) != 0);
            const bool colorCambio    = esAnimado && (millis() - lastColorMs >= 33); // ~30fps

            if (segundoCambio) {
                memcpy(lastTimeStr, fullTimeStr, sizeof(lastTimeStr));

                if (lienzo) {
                    // Solo se restaura el rectángulo del reloj, en el lienzo (no en el panel)
                    if (!cargarFondoEnLienzo(lienzo, rx, ry, rw, rh)) lienzo->fillScreen(0);
                } else if (conFondo) {
                    dibujarFondoReloj();                    // double buffer (o sin RAM para el lienzo)
                    if (weatherEnable == 1) dibujarBarraNotificacionesLite();
                } else {
                    display->fillScreen(0);
                    if (weatherEnable == 1) dibujarBarraNotificacionesLite();
                }

                uint32_t ms = millis();
                for (int i = 0; i < nChars; i++) {
                    int xPos = startX + (i * 16);
                    uint16_t color;
                    switch (clockStyle) {
                        case 0: color = display->color565((clockColor>>16)&0xFF,(clockColor>>8)&0xFF,clockColor&0xFF); break;
                        case 1: {
                            float onda = sinf((ms / 900.0f) + i * 0.6f);
                            int hue = ((int)(160 + onda * 50) + 360) % 360;
                            color = hsvTo565(hue, 200, 220);
                        } break;
                        case 2: color = hsvTo565((ms / 25 + xPos) % 360, 255, 255); break;
                        case 3: {
                            uint8_t r1=(clockColor>>16)&0xFF,g1=(clockColor>>8)&0xFF,b1=clockColor&0xFF;
                            float ratio = i / (nChars * 1.094f);
                            color = display->color565(r1+(255-r1)*ratio,g1+(255-g1)*ratio,b1+(255-b1)*ratio);
                        } break;
                        case 4: {
                            uint8_t r = 200 + random(0, 56);
                            uint8_t g = 40 + random(0, 90);
                            color = display->color565(r, g, 0);
                        } break;
                        case 5: {
                            bool fallo = (random(0, 100) < 5);
                            if (fallo) {
                                uint8_t variante = random(0, 3);
                                color = (variante == 0) ? display->color565(255,0,60)
                                       : (variante == 1) ? display->color565(255,0,255)
                                                          : display->color565(255,255,255);
                            } else {
                                uint8_t verde = 150 + random(0, 100);
                                color = display->color565(0, verde, 40);
                            }
                        } break;
                        default: color = 0xFFFF; break;
                    }
                    if (fullTimeStr[i] >= '0' && fullTimeStr[i] <= '9') {
                        const int d = fullTimeStr[i] - '0';
                        if (conFondo) drawCustomCharSombraOn(dest, xPos - ox, startY - oy, d, color, 3);
                        else          drawCustomChar(xPos, startY, d, color, 3);
                    } else if (fullTimeStr[i] == ':') {
                        if (timeinfo.tm_sec % 2 == 0) {
                            dest->fillRect(xPos + 6 - ox, startY + 6  - oy, 3, 3, color);
                            dest->fillRect(xPos + 6 - ox, startY + 15 - oy, 3, 3, color);
                        }
                    }
                }
                // Volcado único del lienzo: cada píxel se escribe una sola vez con su valor final
                if (lienzo) display->drawRGBBitmap(rx, ry, lienzo->getBuffer(), rw, rh);
                display->flipDMABuffer();
                lastColorMs = millis();

            } else if (colorCambio) {
                uint32_t ms = millis();
                for (int i = 0; i < nChars; i++) {
                    if (fullTimeStr[i] < '0' || fullTimeStr[i] > '9') continue; // el dos puntos no varía
                    int xPos = startX + (i * 16);
                    uint16_t color;
                    switch (clockStyle) {
                        case 1: {
                            float onda = sinf((ms / 900.0f) + i * 0.6f);
                            int hue = ((int)(160 + onda * 50) + 360) % 360;
                            color = hsvTo565(hue, 200, 220);
                        } break;
                        case 2: color = hsvTo565((ms / 25 + xPos) % 360, 255, 255); break;
                        case 4: {
                            uint8_t r = 200 + random(0, 56);
                            uint8_t g = 40 + random(0, 90);
                            color = display->color565(r, g, 0);
                        } break;
                        case 5: {
                            bool fallo = (random(0, 100) < 5);
                            if (fallo) {
                                uint8_t variante = random(0, 3);
                                color = (variante == 0) ? display->color565(255,0,60)
                                       : (variante == 1) ? display->color565(255,0,255)
                                                          : display->color565(255,255,255);
                            } else {
                                uint8_t verde = 150 + random(0, 100);
                                color = display->color565(0, verde, 40);
                            }
                        } break;
                        default: continue; // otros estilos no animan — no hace falta redibuja aquí
                    }
                    // SOLO el glifo, sin sombra: la sombra ya está en pantalla y no cambia.
                    // (pintar la sombra otra vez solaparía con el glifo y lo haría parpadear)
                    drawCustomChar(xPos, startY, fullTimeStr[i] - '0', color, 3);
                }
                display->flipDMABuffer();
                lastColorMs = millis();
            }
        }

        delay(esAnimado ? 16 : 50);
    }

    if (lienzo) { delete lienzo; lienzo = nullptr; }      // liberar antes de la transición de salida

    // TRANSICIÓN DE SALIDA (RELOJ → GIF)
    if (conTransicion && !interrumpirReproduccion) {
        if (!conFondo)        transicionRelojDispersaLite();
        else if (!dbActivo)   transicionDispersaRelojFondo(nChars, startX, startY, rx, ry, rw, rh);
    }

    ultimaSalidaReloj = millis();
    salidaPorTiempoReloj = !interrumpirReproduccion && !conTransicion && !reinicio;   // tras una transición sigue un GIF
}

void dibujarBarraNotificacionesLite() {
    if (weatherEnable == 0 || !weatherDataReady) return;

    // 1. Selección de Icono y Color según el código de OpenWeatherMap
    uint16_t colorClima;
    const unsigned char* iconToDraw;

    if (weatherConditionCode >= 200 && weatherConditionCode < 300) {
        iconToDraw = icon_storm; colorClima = display->color565(200, 0, 200); // Tormenta
    } else if (weatherConditionCode >= 300 && weatherConditionCode < 600) {
        iconToDraw = icon_rain;  colorClima = display->color565(0, 100, 255); // Lluvia
    } else if (weatherConditionCode >= 600 && weatherConditionCode < 700) {
        iconToDraw = icon_snow;  colorClima = display->color565(255, 255, 255); // Nieve
    } else if (weatherConditionCode >= 700 && weatherConditionCode < 800) {
        iconToDraw = icon_fog;   colorClima = display->color565(180, 180, 200); // Niebla
    } else if (weatherConditionCode == 800) {
        if (isNight) {
            iconToDraw = icon_moon;   colorClima = display->color565(200, 200, 255); // Luna;
        } else {
        iconToDraw = icon_sun;   colorClima = display->color565(255, 255, 0); // Sol
        }
    } else {
        iconToDraw = icon_cloud; colorClima = display->color565(180, 180, 180); // Nubes
    }
    

    // 2. Dibujar el Mensaje del .ini (Game Room) a la izquierda
    display->setFont(NULL); // Fuente estándar 5x7
    display->setTextSize(1);
    display->setCursor(offset + 2, 0);
    display->setTextColor(display->color565(200, 200, 200)); // Gris claro
    display->print(weatherCustomMsg); 

    // 3. Dibujar Icono Bitmap (en la posición 97 del panel)
    display->drawBitmap(offset + 97, 0, iconToDraw, 8, 8, colorClima);

    // 4. Dibujar Temperatura
    display->setTextColor(display->color565(200, 200, 200));
    display->setCursor(offset + 107, 0); 
    display->print((int)currentTemp); // (int) para quitar decimales y ahorrar espacio
    
    // Símbolo de grado (pequeño cuadrado 2x2) y la "C"
    display->drawRect(offset + 119, 0, 2, 2, display->color565(200, 200, 200));
    display->setCursor(offset + 122, 0);
    display->print("C");
}

void actualizarClimaLite() {
    if (WiFi.status() != WL_CONNECTED) return; 
    
    // 1. Codificación para URL
    String encodedCity = weatherCity;
    encodedCity.replace(" ", "%20");

    HTTPClient http;
    // 2. Timeout preventivo para el Core 3-X
    http.setTimeout(5000); 

    String url = "http://api.openweathermap.org/data/2.5/weather?q=" + encodedCity + "&appid=" + weatherKey + "&units=metric";
    
    Serial.println(F("[CLIMA] Conectando a OpenWeatherMap..."));
    Serial.print(F("[CLIMA] URL: ")); Serial.println(url);

    if (http.begin(url)) {
        int httpCode = http.GET();

        if (httpCode == HTTP_CODE_OK) {
            StaticJsonDocument<48> filter;
            filter["main"]["temp"] = true;
            filter["weather"][0]["id"] = true;
            filter["weather"][0]["icon"] = true;

            StaticJsonDocument<192> doc;

            DeserializationError error = deserializeJson(
                doc, *http.getStreamPtr(),
                DeserializationOption::Filter(filter)
            );

            if (!error) {
                currentTemp = doc["main"]["temp"];
                weatherConditionCode = doc["weather"][0]["id"];

                const char* iconCode = doc["weather"][0]["icon"];
                isNight = (iconCode != nullptr && iconCode[strlen(iconCode) - 1] == 'n');

                weatherDataReady = true;
                Serial.printf(PSTR("[OK] %.1f°C, ID: %d, Noche: %s\n"), currentTemp, weatherConditionCode, isNight ? "SI" : "NO");
            } else {
                Serial.print(F("[ERROR] JSON: "));
                Serial.println(error.c_str());
            }
        } else {
            Serial.printf("[ERROR] HTTP Code: %d\n", httpCode);
        }
        http.end();
    } else {
        Serial.println(F("[ERROR] No se pudo iniciar la conexión HTTP"));
    }
}

void gestionarActualizacionClima() {
    // 1. Si no toca actualizar por tiempo, salimos
    if (weatherEnable == 0 || (millis() - lastWeatherUpdate < (unsigned long)weatherInterval * 60000UL)) return;

    Serial.println(F("\n[SISTEMA] Ventana de actualización de clima alcanzada."));

    // 2. Estrategia según Double Buffer
    if (doubleBuff == 1) {
        Serial.println(F("[MEMORIA] Double Buffer detectado. Reiniciando para actualizar limpio..."));
        delay(1000);
        ESP.restart();
    } 
    else {
        // 3. Intento de conexión estándar (Solo si no hay Double Buffer)
        WiFi.mode(WIFI_STA);
        WiFi.begin(wifi_ssid, wifi_pass);

        int attempts = 0;
        while (WiFi.status() != WL_CONNECTED && attempts < 20) {
            delay(500);
            attempts++;
        }

        if (WiFi.status() == WL_CONNECTED) {
            aplicarWifiTxPower();
            actualizarClimaLite();
            configTzTime(time_zone, ntpServer);
            lastWeatherUpdate = millis();
            Serial.println(F("[CLIMA] Datos actualizados OK."));
        }

        WiFi.disconnect(true);
        WiFi.mode(WIFI_OFF);
    }
}

// ====================================================================
//               SISTEMA DE TRANSICIÓN DE PARTÍCULAS
// ====================================================================
#define TRANS_BUF_W  (PANEL_RES_X * panelChain)
#define TRANS_BUF_H  PANEL_RES_Y
#define MAX_PARTICULAS 800 
#define BG_W 128
#define BG_H 32              

struct ParticulaLite {
    float x, y;
    float vx, vy;
    uint16_t color;
    bool activa;
};

static void renderRelojABuffer(uint16_t* buf) {
    memset(buf, 0, TRANS_BUF_W * TRANS_BUF_H * sizeof(uint16_t));

    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) return;

    char fullTimeStr[9];
    strftime(fullTimeStr, sizeof(fullTimeStr), "%H:%M:%S", &timeinfo);

    int startY = (weatherEnable == 1 && weatherDataReady) ? 9 : 6;
    int startX = offset;
    uint32_t ms = millis();

    for (int i = 0; i < 8; i++) {
        int xPos = startX + (i * 16);
        uint16_t color;
        switch (clockStyle) {
            case 0: color = display->color565((clockColor>>16)&0xFF,(clockColor>>8)&0xFF,clockColor&0xFF); break;
            case 1: {
                float onda = sinf((ms / 900.0f) + i * 0.6f);
                int hue = ((int)(160 + onda * 50) + 360) % 360;
                color = hsvTo565(hue, 200, 220);
            } break;
            case 2: color = hsvTo565((ms / 25 + xPos) % 360, 255, 255); break;
            case 3: {
                uint8_t r1=(clockColor>>16)&0xFF,g1=(clockColor>>8)&0xFF,b1=clockColor&0xFF;
                float ratio = i / 8.75f;
                color = display->color565(r1+(255-r1)*ratio,g1+(255-g1)*ratio,b1+(255-b1)*ratio);
            } break;
            case 4: {
                uint8_t r = 200 + random(0, 56);
                uint8_t g = 40 + random(0, 90);
                color = display->color565(r, g, 0);
            } break;
            case 5: {
                bool fallo = (random(0, 100) < 5);
                if (fallo) {
                    uint8_t variante = random(0, 3);
                    color = (variante == 0) ? display->color565(255,0,60)
                            : (variante == 1) ? display->color565(255,0,255)
                                                : display->color565(255,255,255);
                } else {
                    uint8_t verde = 150 + random(0, 100);
                    color = display->color565(0, verde, 40);
                }
            } break;
            default: color = 0xFFFF; break;
        }

        int fontIdx = -1;
        if (fullTimeStr[i] >= '0' && fullTimeStr[i] <= '9') fontIdx = fullTimeStr[i] - '0';
        else if (fullTimeStr[i] == ':') fontIdx = 10;
        if (fontIdx < 0) continue;

        for (int col = 0; col < 5; col++) {
            uint8_t lineBits = font5x8[fontIdx][col];
            for (int row = 0; row < 8; row++) {
                if (!(lineBits & (1 << row))) continue;
                for (int sy = 0; sy < 3; sy++) {
                    for (int sx = 0; sx < 3; sx++) {
                        int px = xPos + col * 3 + sx;
                        int py = startY + row * 3 + sy;
                        int bx = px - offset;
                        if (bx >= 0 && bx < TRANS_BUF_W && py >= 0 && py < TRANS_BUF_H)
                            buf[py * TRANS_BUF_W + bx] = color;
                    }
                }
            }
        }
    }
}

static void transicionParticulasFormanRelojLite() {
    size_t needed = TRANS_BUF_W * TRANS_BUF_H * sizeof(uint16_t)
                  + MAX_PARTICULAS * sizeof(ParticulaLite) + 2048;
    if (ESP.getMaxAllocHeap() < needed) {
        Serial.printf(PSTR("[TRANS] Sin bloque contiguo: %u/%u\n"), ESP.getMaxAllocHeap(), needed);
        return;
    }

    uint16_t* frameBuf = (uint16_t*)ps_malloc(TRANS_BUF_W * TRANS_BUF_H * sizeof(uint16_t));
    if (!frameBuf) frameBuf = (uint16_t*)malloc(TRANS_BUF_W * TRANS_BUF_H * sizeof(uint16_t));
    ParticulaLite* parts = (ParticulaLite*)malloc(MAX_PARTICULAS * sizeof(ParticulaLite));

    if (!frameBuf || !parts) {
        if (frameBuf) free(frameBuf);
        if (parts)    free(parts);
        Serial.println(F("[TRANS] Fallo malloc entrada"));
        return;
    }

    renderRelojABuffer(frameBuf);

    int nParts = 0;
    float cx = offset + TRANS_BUF_W / 2.0f;
    float cy = TRANS_BUF_H / 2.0f;

    for (int by = 0; by < TRANS_BUF_H && nParts < MAX_PARTICULAS; by++) {
        for (int bx = 0; bx < TRANS_BUF_W && nParts < MAX_PARTICULAS; bx++) {
            uint16_t col = frameBuf[by * TRANS_BUF_W + bx];
            if (col == 0) continue;

            float tx = bx + offset;
            float ty = (float)by;

            float dx = tx - cx, dy = ty - cy;
            float dist = sqrtf(dx*dx + dy*dy);
            if (dist < 1.0f) {
                float ang = random(0, 628) / 100.0f;
                dx = cosf(ang); dy = sinf(ang); dist = 1.0f;
            }

            float startDist = 70.0f + random(30);
            parts[nParts].x     = cx + (dx / dist) * startDist;
            parts[nParts].y     = cy + (dy / dist) * startDist;
            parts[nParts].vx    = tx;
            parts[nParts].vy    = ty;
            parts[nParts].color = col;
            parts[nParts].activa = true;
            nParts++;
        }
    }

    const int FRAMES = 55;
    for (int frame = 0; frame < FRAMES; frame++) {
        float t    = (float)(frame + 1) / (float)FRAMES;
        float ease = t * t * (3.0f - 2.0f * t);

        display->fillScreen(0);
        for (int i = 0; i < nParts; i++) {
            float curX = parts[i].x + (parts[i].vx - parts[i].x) * ease;
            float curY = parts[i].y + (parts[i].vy - parts[i].y) * ease;
            int ix = (int)(curX + 0.5f), iy = (int)(curY + 0.5f);
            if (ix >= 0 && ix < (offset + TRANS_BUF_W) && iy >= 0 && iy < TRANS_BUF_H)
                display->drawPixel(ix, iy, parts[i].color);
        }
        display->flipDMABuffer();
        delay(14);
    }

    for (int b = 0; b < 2; b++) {
        display->fillScreen(0);
        for (int by = 0; by < TRANS_BUF_H; by++)
            for (int bx = 0; bx < TRANS_BUF_W; bx++) {
                uint16_t col = frameBuf[by * TRANS_BUF_W + bx];
                if (col) display->drawPixel(bx + offset, by, col); 
            }
        display->flipDMABuffer();
    }

    free(frameBuf);
    free(parts);
}

static void transicionRelojDispersaLite() {
    size_t needed = TRANS_BUF_W * TRANS_BUF_H * sizeof(uint16_t)
                  + MAX_PARTICULAS * sizeof(ParticulaLite) + 2048;
    if (ESP.getMaxAllocHeap() < needed) {
        Serial.printf("[TRANS] Sin bloque contiguo: %u/%u\n", ESP.getMaxAllocHeap(), needed);
        return;
    }

    uint16_t* frameBuf = (uint16_t*)ps_malloc(TRANS_BUF_W * TRANS_BUF_H * sizeof(uint16_t));
    if (!frameBuf) frameBuf = (uint16_t*)malloc(TRANS_BUF_W * TRANS_BUF_H * sizeof(uint16_t));
    ParticulaLite* parts = (ParticulaLite*)malloc(MAX_PARTICULAS * sizeof(ParticulaLite));

    if (!frameBuf || !parts) {
        if (frameBuf) free(frameBuf);
        if (parts)    free(parts);
        Serial.println(F("[TRANS] Fallo malloc salida"));
        return;
    }

    renderRelojABuffer(frameBuf);

    int nParts = 0;
    float cx = offset + TRANS_BUF_W / 2.0f;
    float cy = TRANS_BUF_H / 2.0f;

    for (int by = 0; by < TRANS_BUF_H && nParts < MAX_PARTICULAS; by++) {
        for (int bx = 0; bx < TRANS_BUF_W && nParts < MAX_PARTICULAS; bx++) {
            uint16_t col = frameBuf[by * TRANS_BUF_W + bx];
            if (col == 0) continue;

            float tx = bx + offset;
            float ty = (float)by;
            float dx = tx - cx, dy = ty - cy;
            float dist = sqrtf(dx*dx + dy*dy);
            if (dist < 1.0f) {
                float ang = random(0, 628) / 100.0f;
                dx = cosf(ang); dy = sinf(ang); dist = 1.0f;
            }

            float speed = 0.4f + random(100) / 160.0f;
            parts[nParts].x     = tx;
            parts[nParts].y     = ty;
            parts[nParts].vx    = (dx / dist) * speed + (random(-40, 41) / 100.0f);
            parts[nParts].vy    = (dy / dist) * speed + (random(-40, 41) / 100.0f);
            parts[nParts].color = col;
            parts[nParts].activa = true;
            nParts++;
        }
    }

    free(frameBuf);
    frameBuf = nullptr;

    const int FRAMES = 60;
    for (int frame = 0; frame < FRAMES; frame++) {
        display->fillScreen(0);
        int activos = 0;

        for (int i = 0; i < nParts; i++) {
            if (!parts[i].activa) continue;
            parts[i].x  += parts[i].vx;
            parts[i].y  += parts[i].vy;
            parts[i].vx *= 1.03f;
            parts[i].vy *= 1.03f;
            parts[i].vy += 0.01f;

            int ix = (int)parts[i].x, iy = (int)parts[i].y;
            if (ix < 0 || ix >= (offset + TRANS_BUF_W) || iy < 0 || iy >= TRANS_BUF_H) {
                parts[i].activa = false; continue;
            }
            display->drawPixel(ix, iy, parts[i].color);
            activos++;
        }

        display->flipDMABuffer();
        delay(16);
        if (activos == 0 && frame > 15) break;
    }

    free(parts);

    for (int b = 0; b < 2; b++) {
        display->fillScreen(0);
        display->flipDMABuffer();
    }
}

static uint16_t colorCaracterReloj(int i, int xPos, uint32_t ms, int nChars) {
    switch (clockStyle) {
        case 0: return display->color565((clockColor>>16)&0xFF, (clockColor>>8)&0xFF, clockColor&0xFF);
        case 1: {
            float onda = sinf((ms / 900.0f) + i * 0.6f);
            int hue = ((int)(160 + onda * 50) + 360) % 360;
            return hsvTo565(hue, 200, 220);
        }
        case 2: return hsvTo565((ms / 25 + xPos) % 360, 255, 255);
        case 3: {
            uint8_t r1=(clockColor>>16)&0xFF, g1=(clockColor>>8)&0xFF, b1=clockColor&0xFF;
            float ratio = i / (nChars * 1.094f);
            return display->color565(r1+(255-r1)*ratio, g1+(255-g1)*ratio, b1+(255-b1)*ratio);
        }
        case 4: {
            uint8_t r = 200 + random(0, 56);
            uint8_t g = 40 + random(0, 90);
            return display->color565(r, g, 0);
        }
        case 5: {
            bool fallo = (random(0, 100) < 5);
            if (fallo) {
                uint8_t variante = random(0, 3);
                return (variante == 0) ? display->color565(255,0,60)
                     : (variante == 1) ? display->color565(255,0,255)
                                       : display->color565(255,255,255);
            }
            uint8_t verde = 150 + random(0, 100);
            return display->color565(0, verde, 40);
        }
        default: return 0xFFFF;
    }
}

static void renderRelojFondoABuffer(uint16_t *buf, int nChars, int startX, int startY) {
    memset(buf, 0, BG_W * BG_H * sizeof(uint16_t));

    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) return;

    char fullTimeStr[9];
    strftime(fullTimeStr, sizeof(fullTimeStr), "%H:%M:%S", &timeinfo);
    uint32_t ms = millis();

    for (int i = 0; i < nChars; i++) {
        int xPos = startX + (i * 16);
        uint16_t color = colorCaracterReloj(i, xPos, ms, nChars);

        int fontIdx = -1;
        if (fullTimeStr[i] >= '0' && fullTimeStr[i] <= '9') fontIdx = fullTimeStr[i] - '0';
        else if (fullTimeStr[i] == ':') fontIdx = 10;
        if (fontIdx < 0) continue;

        for (int col = 0; col < 5; col++) {
            uint8_t lineBits = font5x8[fontIdx][col];
            for (int row = 0; row < 8; row++) {
                if (!(lineBits & (1 << row))) continue;
                for (int sy = 0; sy < 3; sy++) {
                    for (int sx = 0; sx < 3; sx++) {
                        int bx = xPos + col * 3 + sx - offset;
                        int py = startY + row * 3 + sy;
                        if (bx >= 0 && bx < BG_W && py >= 0 && py < BG_H) buf[py * BG_W + bx] = color;
                    }
                }
            }
        }
    }
}

static bool cargarFondoCompletoEnBuffer(uint16_t *buf) {
    char path[64];
    snprintf(path, sizeof(path), "/relojes/imagenes/%s", clockBg);
    File f = SD.open(path);
    if (!f) return false;

    uint32_t dataOffset; int bpx; bool topDown;
    if (!leerCabeceraFondo(f, dataOffset, bpx, topDown)) { f.close(); return false; }

    f.seek(dataOffset);
    uint8_t fila[BG_W * 4];
    const int rowBytes = BG_W * bpx;

    for (int i = 0; i < BG_H; i++) {
        if (f.read(fila, rowBytes) < rowBytes) { f.close(); return false; }
        int y = topDown ? i : (BG_H - 1 - i);
        for (int x = 0; x < BG_W; x++) {
            const uint8_t *p = fila + x * bpx;           // BGR
            buf[y * BG_W + x] = display->color565(p[2], p[1], p[0]);
        }
    }
    f.close();
    return true;
}

static void restaurarRegionDesdeBuffer(const uint16_t *bg, int rx, int ry, int rw, int rh) {
    for (int y = ry; y < ry + rh; y++) {
        if (y < 0 || y >= BG_H) continue;
        for (int x = rx; x < rx + rw; x++) {
            int bx = x - offset;
            if (bx < 0 || bx >= BG_W) continue;
            display->drawPixel(x, y, bg[y * BG_W + bx]);
        }
    }
}

static bool transicionFormanRelojFondo(int nChars, int startX, int startY) {
    const size_t bufBytes = BG_W * BG_H * sizeof(uint16_t);
    size_t needed = bufBytes + MAX_PARTICULAS * sizeof(ParticulaLite) + 2048;
    if (ESP.getMaxAllocHeap() < needed) {
        Serial.printf(PSTR("[TRANS] Sin bloque contiguo: %u/%u\n"), ESP.getMaxAllocHeap(), needed);
        return false;
    }

    uint16_t* frameBuf = (uint16_t*)ps_malloc(bufBytes);
    if (!frameBuf) frameBuf = (uint16_t*)malloc(bufBytes);
    ParticulaLite* parts = (ParticulaLite*)malloc(MAX_PARTICULAS * sizeof(ParticulaLite));
    if (!frameBuf || !parts) {
        if (frameBuf) free(frameBuf);
        if (parts)    free(parts);
        Serial.println(F("[TRANS] Fallo malloc entrada (fondo)"));
        return false;
    }

    renderRelojFondoABuffer(frameBuf, nChars, startX, startY);

    int nParts = 0;
    float cx = offset + BG_W / 2.0f;
    float cy = BG_H / 2.0f;

    for (int by = 0; by < BG_H && nParts < MAX_PARTICULAS; by++) {
        for (int bx = 0; bx < BG_W && nParts < MAX_PARTICULAS; bx++) {
            uint16_t col = frameBuf[by * BG_W + bx];
            if (col == 0) continue;

            float tx = bx + offset;
            float ty = (float)by;
            float dx = tx - cx, dy = ty - cy;
            float dist = sqrtf(dx*dx + dy*dy);
            if (dist < 1.0f) {
                float ang = random(0, 628) / 100.0f;
                dx = cosf(ang); dy = sinf(ang); dist = 1.0f;
            }

            float startDist = 70.0f + random(30);
            parts[nParts].x     = cx + (dx / dist) * startDist;
            parts[nParts].y     = cy + (dy / dist) * startDist;
            parts[nParts].vx    = tx;                      // destino
            parts[nParts].vy    = ty;
            parts[nParts].color = col;
            parts[nParts].activa = true;
            nParts++;
        }
    }

    // Se reutiliza el mismo buffer para el fondo (las partículas ya tienen sus colores)
    if (!cargarFondoCompletoEnBuffer(frameBuf)) {
        free(frameBuf); free(parts);
        Serial.println(F("[TRANS] No se pudo leer el fondo"));
        return false;
    }

    // Pantalla limpia y fondo de una sola pasada (sin que se vea pintar por partes)
    display->fillScreen(0);
    display->drawRGBBitmap(offset, 0, frameBuf, BG_W, BG_H);
    if (weatherEnable == 1) dibujarBarraNotificacionesLite();
    display->flipDMABuffer();

    const int FRAMES = 55;
    float easePrev = 0.0f;
    for (int frame = 0; frame < FRAMES; frame++) {
        float t    = (float)(frame + 1) / (float)FRAMES;
        float ease = t * t * (3.0f - 2.0f * t);

        // 1) Borrar las posiciones anteriores restaurando el fondo
        for (int i = 0; i < nParts; i++) {
            int ix = (int)(parts[i].x + (parts[i].vx - parts[i].x) * easePrev + 0.5f);
            int iy = (int)(parts[i].y + (parts[i].vy - parts[i].y) * easePrev + 0.5f);
            int bx = ix - offset;
            if (bx >= 0 && bx < BG_W && iy >= 0 && iy < BG_H)
                display->drawPixel(ix, iy, frameBuf[iy * BG_W + bx]);
        }
        // 2) Dibujar las nuevas (todas: si dos partículas coincidían, no se pierde ninguna)
        for (int i = 0; i < nParts; i++) {
            int ix = (int)(parts[i].x + (parts[i].vx - parts[i].x) * ease + 0.5f);
            int iy = (int)(parts[i].y + (parts[i].vy - parts[i].y) * ease + 0.5f);
            int bx = ix - offset;
            if (bx >= 0 && bx < BG_W && iy >= 0 && iy < BG_H)
                display->drawPixel(ix, iy, parts[i].color);
        }
        easePrev = ease;
        display->flipDMABuffer();
        delay(14);
    }

    free(frameBuf);
    free(parts);
    return true;
}

static bool transicionDispersaRelojFondo(int nChars, int startX, int startY,
                                         int rx, int ry, int rw, int rh) {
    const size_t bufBytes = BG_W * BG_H * sizeof(uint16_t);
    size_t needed = bufBytes + MAX_PARTICULAS * sizeof(ParticulaLite) + 2048;
    if (ESP.getMaxAllocHeap() < needed) {
        Serial.printf(PSTR("[TRANS] Sin bloque contiguo: %u/%u\n"), ESP.getMaxAllocHeap(), needed);
        return false;
    }

    uint16_t* frameBuf = (uint16_t*)ps_malloc(bufBytes);
    if (!frameBuf) frameBuf = (uint16_t*)malloc(bufBytes);
    ParticulaLite* parts = (ParticulaLite*)malloc(MAX_PARTICULAS * sizeof(ParticulaLite));
    if (!frameBuf || !parts) {
        if (frameBuf) free(frameBuf);
        if (parts)    free(parts);
        Serial.println(F("[TRANS] Fallo malloc salida (fondo)"));
        return false;
    }

    renderRelojFondoABuffer(frameBuf, nChars, startX, startY);

    int nParts = 0;
    float cx = offset + BG_W / 2.0f;
    float cy = BG_H / 2.0f;

    for (int by = 0; by < BG_H && nParts < MAX_PARTICULAS; by++) {
        for (int bx = 0; bx < BG_W && nParts < MAX_PARTICULAS; bx++) {
            uint16_t col = frameBuf[by * BG_W + bx];
            if (col == 0) continue;

            float tx = bx + offset;
            float ty = (float)by;
            float dx = tx - cx, dy = ty - cy;
            float dist = sqrtf(dx*dx + dy*dy);
            if (dist < 1.0f) {
                float ang = random(0, 628) / 100.0f;
                dx = cosf(ang); dy = sinf(ang); dist = 1.0f;
            }

            float speed = 0.4f + random(100) / 160.0f;
            parts[nParts].x     = tx;
            parts[nParts].y     = ty;
            parts[nParts].vx    = (dx / dist) * speed + (random(-40, 41) / 100.0f);
            parts[nParts].vy    = (dy / dist) * speed + (random(-40, 41) / 100.0f);
            parts[nParts].color = col;
            parts[nParts].activa = true;
            nParts++;
        }
    }

    // Se reutiliza el buffer para el fondo
    if (!cargarFondoCompletoEnBuffer(frameBuf)) {
        free(frameBuf); free(parts);
        Serial.println(F("[TRANS] No se pudo leer el fondo"));
        return false;
    }

    // Quitar de golpe dígitos y sombra restaurando el fondo de la zona del reloj,
    // y dejar las partículas en su posición de partida para que no haya hueco visible
    restaurarRegionDesdeBuffer(frameBuf, rx, ry, rw, rh);
    for (int i = 0; i < nParts; i++) display->drawPixel((int)parts[i].x, (int)parts[i].y, parts[i].color);
    display->flipDMABuffer();

    const int FRAMES = 60;
    for (int frame = 0; frame < FRAMES; frame++) {
        // 1) Borrar las posiciones actuales restaurando el fondo
        for (int i = 0; i < nParts; i++) {
            if (!parts[i].activa) continue;
            int ix = (int)parts[i].x, iy = (int)parts[i].y;
            int bx = ix - offset;
            if (bx >= 0 && bx < BG_W && iy >= 0 && iy < BG_H)
                display->drawPixel(ix, iy, frameBuf[iy * BG_W + bx]);
        }
        // 2) Mover y dibujar
        int activos = 0;
        for (int i = 0; i < nParts; i++) {
            if (!parts[i].activa) continue;
            parts[i].x  += parts[i].vx;
            parts[i].y  += parts[i].vy;
            parts[i].vx *= 1.03f;
            parts[i].vy *= 1.03f;
            parts[i].vy += 0.01f;

            int ix = (int)parts[i].x, iy = (int)parts[i].y;
            int bx = ix - offset;
            if (bx < 0 || bx >= BG_W || iy < 0 || iy >= BG_H) { parts[i].activa = false; continue; }
            display->drawPixel(ix, iy, parts[i].color);
            activos++;
        }
        display->flipDMABuffer();
        delay(16);
        if (activos == 0 && frame > 15) break;
    }

    free(frameBuf);
    free(parts);

    // Pantalla limpia para el siguiente GIF (igual que la transición sin fondo)
    for (int b = 0; b < 2; b++) {
        display->fillScreen(0);
        display->flipDMABuffer();
    }
    return true;
}

// ====================================================================
//                     FUNCIONES TEXTO LITE
// ====================================================================
String utf8ToExtended(const String& in) {
    String out;
    out.reserve(in.length());
    for (size_t i = 0; i < in.length();) {
        uint8_t c = (uint8_t)in[i];
        if (c < 0x80) {
            out += (char)c;
            i += 1;
        } else if ((c & 0xE0) == 0xC0 && i + 1 < in.length()) {
            uint8_t c2 = (uint8_t)in[i + 1];
            uint16_t codepoint = ((c & 0x1F) << 6) | (c2 & 0x3F);

            // Re-mapeo especial de caracteres polacos al rango 0x80 - 0x8F
            switch (codepoint) {
                case 0x0104: out += (char)0x80; break; // Ą
                case 0x0105: out += (char)0x81; break; // ą
                case 0x0106: out += (char)0x82; break; // Ć
                case 0x0107: out += (char)0x83; break; // ć
                case 0x0118: out += (char)0x84; break; // Ę
                case 0x0119: out += (char)0x85; break; // ę
                case 0x0141: out += (char)0x86; break; // Ł
                case 0x0142: out += (char)0x87; break; // ł
                case 0x0143: out += (char)0x88; break; // Ń
                case 0x0144: out += (char)0x89; break; // ń
                case 0x015A: out += (char)0x8A; break; // Ś
                case 0x015B: out += (char)0x8B; break; // ś
                case 0x0179: out += (char)0x8C; break; // Ź
                case 0x017A: out += (char)0x8D; break; // ź
                case 0x017B: out += (char)0x8E; break; // Ż
                case 0x017C: out += (char)0x8F; break; // ż
                default:
                    // Si es un carácter dentro de Latin-1 (ej. tildes o ñ), lo mantenemos
                    if (codepoint <= 0xFF) {
                        out += (char)codepoint;
                    } else {
                        out += '?';
                    }
                    break;
            }
            i += 2;
        } else {
            // Fallback para emojis o UTF-8 de 3-4 bytes
            out += '?';
            i += 1;
            while (i < in.length() && (((uint8_t)in[i]) & 0xC0) == 0x80) i++;
        }
    }
    return out;
}

#define TXT_FX_MAX_CHARS 32   // máx. letras por página
#define TXT_FX_MAX_PAGES 24   // máx. páginas por texto
#define TXT_FX_BASE_Y    22   // misma línea base que el scroll

static bool          textoFxViable = false;
static int16_t       textoFxY1 = 0;
static uint16_t      textoFxH  = 0;
static uint16_t      textoFxPgIni[TXT_FX_MAX_PAGES];
static uint8_t       textoFxPgLen[TXT_FX_MAX_PAGES];
static uint8_t       textoFxNPag = 0;
static uint8_t       textoFxPagIdx = 0;
static bool          textoFxCargar = true;
static String        textoFxPag;                 // texto de la página actual
static uint8_t       textoFxN = 0;
static int16_t       textoFxX0 = 0;
static int16_t       textoFxCx[TXT_FX_MAX_CHARS];
static uint8_t       textoFxFase = 0;            // 0=entrada 1=pausa 2=salida 3=hueco
static int16_t       textoFxPaso = 0;
static unsigned long textoFxT = 0;

// Desde la ruta y al cambiar el texto: vuelve a la primera página
void textoFxReiniciar() {
    textoFxPagIdx = 0;
    textoFxCargar = true;
    textoFxFase = 0;
    textoFxPaso = 0;
    textoFxT = millis();
}

// Se llama cuando cambia el mensaje o la fuente: reparte el texto en páginas por palabras
void textoFxPreparar() {
    const String& msg = textoScrollMsgProcesado;
    const uint16_t len = msg.length();
    int16_t x1, y1; uint16_t w, h;
    display->setFont(textoScrollFuente);
    display->setTextSize(1);

    display->getTextBounds(msg, 0, 0, &x1, &y1, &w, &h);   // alto común a todas las páginas
    textoFxY1 = y1;
    textoFxH  = h;

    textoFxNPag   = 0;
    textoFxViable = (len > 0);
    uint16_t i = 0;
    while (textoFxViable && i < len) {
        while (i < len && msg[i] == ' ') i++;               // salta espacios iniciales
        if (i >= len) break;
        uint16_t best = 0, e = i;
        while (e < len) {                                   // añade palabras mientras quepa
            uint16_t n = e;
            while (n < len && msg[n] == ' ') n++;
            while (n < len && msg[n] != ' ') n++;
            if (n - i > TXT_FX_MAX_CHARS) break;
            display->getTextBounds(msg.substring(i, n), 0, 0, &x1, &y1, &w, &h);
            if (w > (uint16_t)panelW) break;
            best = n;
            e = n;
        }
        // Palabra más ancha que el panel o demasiadas páginas: scroll de siempre
        if (best == 0 || textoFxNPag >= TXT_FX_MAX_PAGES) { textoFxViable = false; break; }
        textoFxPgIni[textoFxNPag] = i;
        textoFxPgLen[textoFxNPag] = best - i;
        textoFxNPag++;
        i = best;
    }
    if (textoFxNPag == 0) textoFxViable = false;
    textoFxReiniciar();
}

// Prepara la página actual: texto, centrado y x de cada letra
static void textoFxCargarPagina() {
    const GFXfont* f = textoScrollFuente;
    const uint16_t ini = textoFxPgIni[textoFxPagIdx];
    textoFxPag = textoScrollMsgProcesado.substring(ini, ini + textoFxPgLen[textoFxPagIdx]);
    textoFxN = textoFxPag.length();

    int16_t x1, y1; uint16_t w, h;
    display->getTextBounds(textoFxPag, 0, 0, &x1, &y1, &w, &h);
    textoFxX0 = offset + (panelW - (int)w) / 2 - x1;        // centrada en el panel

    int16_t x = textoFxX0;
    for (uint8_t i = 0; i < textoFxN; i++) {
        uint8_t c = (uint8_t)textoFxPag[i];
        textoFxCx[i] = x;
        if (c >= f->first && c <= f->last) x += f->glyph[c - f->first].xAdvance;
    }
    textoFxCargar = false;
}

static uint16_t fxColor(uint8_t k, uint8_t kMax) {
    return display->color565(((textoScrollColor >> 16) & 0xFF) * k / kMax,
                             ((textoScrollColor >> 8)  & 0xFF) * k / kMax,
                             ( textoScrollColor        & 0xFF) * k / kMax);
}
static void fxTexto(int16_t y, uint16_t col) {
    display->setTextColor(col);
    display->setCursor(textoFxX0, y);
    display->print(textoFxPag);
}
static void fxLetra(uint8_t i, int16_t y, uint16_t col) {
    display->setTextColor(col);
    display->setCursor(textoFxCx[i], y);
    display->write((uint8_t)textoFxPag[i]);
}

void mostrarTextoEfecto(unsigned long ahora) {
    display->setFont(textoScrollFuente);
    display->setTextSize(1);
    if (textoFxCargar) textoFxCargarPagina();

    if (textoFxFase == 1) {            // pausa: no se repinta nada
        if (ahora - textoFxT >= textoPausaMs) { textoFxFase = 2; textoFxPaso = 0; }
        return;
    }
    if (textoFxFase == 3) {            // hueco en blanco y siguiente página
        if (ahora - textoFxT >= 250) {
            textoFxPagIdx = (textoFxPagIdx + 1) % textoFxNPag;
            textoFxCargar = true;
            textoFxFase = 0;
            textoFxPaso = 0;
            textoFxT = ahora;
        }
        return;
    }

    const bool     entra = (textoFxFase == 0);
    const int16_t  p     = textoFxPaso;
    const int16_t  yIn   = PANEL_RES_Y - textoFxY1;
    const int16_t  yOut  = -(textoFxY1 + (int16_t)textoFxH) - 1;
    const uint16_t col   = fxColor(1, 1);
    bool fin = false;

    display->fillScreen(0);

    switch (textoEfecto) {
        case TXT_FX_FUNDIDO: {
            const int16_t N = 16;
            int16_t k = entra ? (p + 1) : (N - 1 - p);
            if (k > 0) fxTexto(TXT_FX_BASE_Y, fxColor(k, N));
            fin = entra ? (k >= N) : (k <= 0);
            break;
        }
        case TXT_FX_LETRAS: {
            if (entra) {
                int16_t n = p / 4 + 1;
                if (n > textoFxN) n = textoFxN;
                for (int16_t i = 0; i < n; i++) fxLetra(i, TXT_FX_BASE_Y, col);
                fin = (n >= textoFxN);
            } else fin = true;
            break;
        }
        case TXT_FX_SUBIR: {
            int16_t y = entra ? (yIn - p) : (TXT_FX_BASE_Y - (p + 1));
            if (entra) {
                if (y <= TXT_FX_BASE_Y) { y = TXT_FX_BASE_Y; fin = true; }
                fxTexto(y, col);
            } else {
                if (y <= yOut) fin = true; else fxTexto(y, col);
            }
            break;
        }
        case TXT_FX_LLUVIA: {
            if (entra) {
                for (int16_t i = 0; i < textoFxN; i++) {
                    if (p < i * 3) continue;
                    int16_t y = yOut + (p - i * 3) * 2;
                    if (y > TXT_FX_BASE_Y) y = TXT_FX_BASE_Y;
                    fxLetra(i, y, col);
                }
                fin = (yOut + (p - (textoFxN - 1) * 3) * 2 >= TXT_FX_BASE_Y);
            } else fin = true;
            break;
        }
        default: fin = true; break;
    }

    display->flipDMABuffer();
    textoFxPaso++;
    if (fin) { textoFxFase = entra ? 1 : 3; textoFxPaso = 0; textoFxT = ahora; }
}

void mostrarTextoScroll() {
    if (textoScrollMsg.length() == 0) return;

    unsigned long ahora = millis();
    if (ahora - textoScrollUltimoPaso < (unsigned long)textoScrollVelocidad) return;
    textoScrollUltimoPaso = ahora;

    // Solo reconvertimos y remedimos el texto cuando cambia el mensaje o la fuente
    static String ultimoMensajeCacheado = "";
    static const GFXfont* ultimaFuenteCacheada = NULL;

    if (textoScrollMsg != ultimoMensajeCacheado || textoScrollFuente != ultimaFuenteCacheada) {
        textoScrollMsgProcesado = utf8ToExtended(textoScrollMsg);

        // Aplicamos la fuente ANTES de medir para que el cálculo sea exacto
        display->setFont(textoScrollFuente);
        display->setTextSize(1);

        int16_t x1, y1;
        uint16_t altoTexto;
        display->getTextBounds(textoScrollMsgProcesado, 0, 0, &x1, &y1, &textoScrollAnchoCache, &altoTexto);

        ultimoMensajeCacheado = textoScrollMsg;
        ultimaFuenteCacheada = textoScrollFuente; // Actualizamos la caché
        textoFxPreparar();
    }

    // Efectos de entrada: solo si el texto cabe; si no, scroll
    if (textoEfecto != TXT_FX_SCROLL && textoFxViable) {
        mostrarTextoEfecto(ahora);
        display->setFont(NULL);
        return;
    }

    display->fillScreen(0);
    display->setTextColor(display->color565(
        (textoScrollColor >> 16) & 0xFF,
        (textoScrollColor >> 8) & 0xFF,
        textoScrollColor & 0xFF));
        
    // Aplicamos la fuente almacenada para pintar
    display->setFont(textoScrollFuente);
    display->setTextSize(1);
    
    display->setCursor(textoScrollX, 22);
    display->print(textoScrollMsgProcesado);
    display->flipDMABuffer();

    textoScrollX--;
    if (textoScrollX < offset - (int)textoScrollAnchoCache) {
        textoScrollX = offset + panelW;
    }

    display->setFont(NULL);
}

void mostrarTextoTemporal() {
    if (!display || textoScrollMsg.length() == 0) return;

    interrumpirReproduccion = false;
    textoScrollX = offset + panelW;       // el scroll empieza desde la derecha
    textoScrollUltimoPaso = millis();
    textoFxReiniciar();

    const unsigned long inicio = millis();
    while (millis() - inicio < (unsigned long)textDuration * 1000UL && !interrumpirReproduccion) {
        gestionarBotonMenu();
        leerControlRemoto();
        server.handleClient();
        verificarMarquesinaTCP();

        if (isSleeping || estadoActual != ESTADO_GIFS) {   // menú, texto nuevo desde la PWA, apagado...
            interrumpirReproduccion = true;
            break;
        }

        mostrarTextoScroll();
        delay(5);
    }

    display->setFont(NULL);
    display->fillScreen(0);
    display->flipDMABuffer();
}

const GFXfont* textoFuentePorIdx(uint8_t i) {
    switch (i) {
        case 1:  return &fuente8pt7b_Light;
        case 2:  return &fuente8pt7b_Regular;
        case 3:  return &fuente8pt7b_SemiBold;
        default: return &fuente8pt7b_Bold;
    }
}

void guardarTextoGuardado() {
    Preferences prefs;
    if (!prefs.begin("texto-lite", false)) return;
    if (prefs.getString("msg", "") != textoScrollMsg)         prefs.putString("msg", textoScrollMsg);
    if (prefs.getUInt("color", 0xFFFFFF) != textoScrollColor) prefs.putUInt("color", textoScrollColor);
    if (prefs.getInt("vel", 30) != textoScrollVelocidad)      prefs.putInt("vel", textoScrollVelocidad);
    if (prefs.getUChar("fuente", 0) != textoFuenteIdx)        prefs.putUChar("fuente", textoFuenteIdx);
    if (prefs.getUChar("efecto", 0) != textoEfecto)           prefs.putUChar("efecto", textoEfecto);
    if (prefs.getUShort("pausa", 3000) != textoPausaMs)       prefs.putUShort("pausa", textoPausaMs);
    prefs.end();
}

void cargarTextoGuardado() {
    Preferences prefs;
    if (!prefs.begin("texto-lite", true)) return;   // primera vez: aún no hay nada guardado
    textoScrollMsg       = prefs.getString("msg", "");
    textoScrollColor     = prefs.getUInt("color", 0xFFFFFF);
    textoScrollVelocidad = constrain(prefs.getInt("vel", 30), 5, 200);
    textoFuenteIdx       = prefs.getUChar("fuente", 0);
    textoScrollFuente    = textoFuentePorIdx(textoFuenteIdx);
    textoEfecto          = prefs.getUChar("efecto", TXT_FX_SCROLL);
    if (textoEfecto > TXT_FX_LLUVIA) textoEfecto = TXT_FX_SCROLL;
    textoPausaMs         = constrain((int)prefs.getUShort("pausa", 3000), 500, 30000);
    prefs.end();
}

// ====================================================================
//                 FUNCIONES DE ENERGÍA Y TEMPORIZADOR
// ====================================================================
void cargarAjustesTimer() {
    Preferences prefs;
    prefs.begin("timer-lite", true); 
    timerEnable = prefs.getBool("t_act", false);
    hOn = prefs.getInt("h_on", 9);
    mOn = prefs.getInt("m_on", 0);
    hOff = prefs.getInt("h_off", 23);
    mOff = prefs.getInt("m_off", 0);
    prefs.end();
}

void guardarAjustesTimer() {
    Preferences prefs;
    prefs.begin("timer-lite", false);
    prefs.putBool("t_act", timerEnable);
    prefs.putInt("h_on", hOn);
    prefs.putInt("m_on", mOn);
    prefs.putInt("h_off", hOff);
    prefs.putInt("m_off", mOff);
    prefs.end();
}

void toggleEnergia(bool dormir) {
    if (dormir) {
        if (isSleeping) return; // Ya está dormido
        Serial.println(F("[ENERGÍA] Entrando en Modo Sueño..."));
        
        mostrarAnimacionApagado();

        // Cierre de hardware
        gif.close(); // Libera la tarjeta SD
        display->fillScreen(0);
        display->flipDMABuffer();
        digitalWrite(OE_PIN, HIGH); // Apaga LEDs
        setCpuFrequencyMhz(80); // Baja CPU a 80MHz
        isSleeping = true;
    } else {
        if (!isSleeping) return;
        Serial.println(F("[ENERGÍA] Despertando sistema..."));
        setCpuFrequencyMhz(240);    // CPU a tope
        delay(150);
        digitalWrite(OE_PIN, LOW);  // Enciende LEDs
        display->fillScreen(0);
        display->flipDMABuffer();
        isSleeping = false;
        interrumpirReproduccion = true;
        estadoActual = ESTADO_GIFS;
        saliendoAGifs = true; 
    }
}

void verificarTemporizador() {
    if (!timerEnable) return;

    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) return; // Si no hay hora NTP, no hace nada

    int minutosAhora = timeinfo.tm_hour * 60 + timeinfo.tm_min;
    int minutosOn = hOn * 60 + mOn;
    int minutosOff = hOff * 60 + mOff;

    //1. GESTIÓN DEL OVERRIDE
    static int ultimoMinuto = -1;
    if (minutosAhora != ultimoMinuto) {
        // Cuando entramos exactamente en el minuto de encendido o de apagado programado,
        // el temporizador recupera el control automáticamente anulando el modo manual.
        if (minutosAhora == minutosOn || minutosAhora == minutosOff) {
            manualOverride = false; 
        }
        ultimoMinuto = minutosAhora;
    }

    // Si el usuario ha tocado un botón, bloqueamos los cambios de estado (hasta la próxima alarma)
    if (manualOverride) return;

    // 2. LÓGICA DE ESTADO
    bool deberiaEstarEncendido = false;
    if (minutosOn < minutosOff) {
        deberiaEstarEncendido = (minutosAhora >= minutosOn && minutosAhora < minutosOff);
    } else { // Caso cruce de medianoche
        deberiaEstarEncendido = (minutosAhora >= minutosOn || minutosAhora < minutosOff);
    }

    // 3. APLICAR CAMBIOS
    if (deberiaEstarEncendido && isSleeping) {
        toggleEnergia(false); // Es hora de despertar
    } else if (!deberiaEstarEncendido && !isSleeping) {
        toggleEnergia(true); // Es hora de dormir
    }
}

void mostrarAnimacionApagado() {
    int centroX = offset + PANEL_RES_X;
    int centroY = PANEL_RES_Y / 2;
    uint16_t colorAmbar = display->color565(255, 255, 255);

    // Icono de "en espera"
    display->fillScreen(0);

    // Símbolo de power: círculo con una muesca arriba + línea vertical
    display->drawCircle(centroX, centroY - 7, 7, colorAmbar);
    display->drawLine(centroX, centroY - 14, centroX, centroY - 7, colorAmbar);
    display->drawPixel(centroX - 1, centroY - 14, 0); // tapamos la muesca
    display->drawPixel(centroX,     centroY - 14, 0);
    display->drawPixel(centroX + 1, centroY - 14, 0);

    display->setTextColor(colorAmbar);
    display->setCursor(centroX - 9, centroY + 7);
    display->print("OFF");

    display->flipDMABuffer();
    delay(800);

    // Colapso estilo CRT (la barra se encoge y se apaga)
    int medioAncho = 128;
    for (int i = 0; i <= 10; i++) {
        int w = medioAncho - (medioAncho * i / 10);
        uint8_t brillo = 255 - (i * 22);
        //uint16_t colorLinea = display->color565(brillo, (uint8_t)(brillo * 0.65), 0);
        uint16_t colorLinea = display->color565(brillo, brillo, brillo);

        display->fillScreen(0);
        if (w > 0) {
            display->drawFastHLine(centroX - w, centroY, w * 2, colorLinea);
        } else {
            display->drawPixel(centroX, centroY, colorLinea);
        }
        display->flipDMABuffer();
        delay(30);
    }

    display->fillScreen(0);
    display->flipDMABuffer();
    delay(120);
}

// ====================================================================
//   MODIFICAR POTENCIA WIFI Y SISTEMA DE RECONEXION EN CASO DE FALLO
// ====================================================================
void gestionarReconexionWiFi() {
    static bool avisado = false;
    static unsigned long ultimoIntento = 0;

    if (!wifiDebeEstarActivo) return; // WiFi apagado a propósito: no insistimos

    if (WiFi.status() == WL_CONNECTED) {
        avisado = false;
        return;
    }

    if (!avisado) {
        Serial.println(F("[WIFI] Conexión perdida. Reintentando cada 10s..."));
        avisado = true;
    }

    // Reintento no bloqueante: WiFi.begin() es asíncrono, no se espera aquí
    if (millis() - ultimoIntento < 10000UL) return;
    ultimoIntento = millis();

    WiFi.disconnect();
    WiFi.begin(wifi_ssid, wifi_pass);
    aplicarWifiTxPower();
}

void aplicarWifiTxPower() {
    if (WiFi.getMode() == WIFI_OFF) return;
    const int k = wifiTxIndice(wifiTxPower);
    WiFi.setTxPower(wifiTxEnum[k]);
    Serial.printf(PSTR("[WIFI] Potencia TX: %s dBm\n"), wifiTxEtiquetas[k]);
}

// ====================================================================
//                     mDNS (retropixel.local)
// ====================================================================
#define MDNS_HOSTNAME "retropixel"

void gestionarMDNS() {
    static bool activo = false;
    static unsigned long ultimoIntento = 0;
    const bool conectado = (WiFi.status() == WL_CONNECTED);

    if (conectado && !activo) {
        if (millis() - ultimoIntento < 30000UL && ultimoIntento != 0) return;  // reintento cada 30 s si falla
        ultimoIntento = millis();
        if (MDNS.begin(MDNS_HOSTNAME)) {
            MDNS.addService("http", "tcp", 80);
            activo = true;
            Serial.println(F("[mDNS] http://" MDNS_HOSTNAME ".local"));
        } else {
            Serial.println(F("[mDNS] No se pudo iniciar"));
        }
    } else if (!conectado && activo) {
        MDNS.end();                 // se vuelve a anunciar solo cuando regrese el WiFi
        activo = false;
    }
}

// ====================================================================
//                     SISTEMA DE ACTUALIZACIÓN OTA
// ====================================================================
int resultadoOTA = -1; // -1: nada, 0: al día, 1: actualizado, 2: error

void triggerActualizacionOTA() {
    Preferences prefs;
    prefs.begin("sistema", false);
    prefs.putBool("ota_pending", true);
    prefs.end();
    
    Serial.println(F("[SISTEMA] Bandera OTA marcada. Reiniciando..."));
    delay(500);
    ESP.restart();
}

int buscarEInstalarOTA() {
    // 1. WiFi
    WiFi.mode(WIFI_STA);
    WiFi.begin(wifi_ssid, wifi_pass);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() != WL_CONNECTED) return 2;

    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

    // 2. Obtener versión
    int newVersion = 0;
    char binUrl[256] = "";
    if (http.begin(client, GITHUB_VERSION_URL)) {
        if (http.GET() == 200) {
            StaticJsonDocument<256> doc;
            deserializeJson(doc, http.getString());
            newVersion = doc["v"].as<int>();
            const char* binUrlTmp = doc["url"];
            if (binUrlTmp) strlcpy(binUrl, binUrlTmp, sizeof(binUrl));
        }
        http.end();
    }

    // 3. Instalación
    if (newVersion > CURRENT_VERSION_NUM && binUrl[0] != '\0') {
        if (http.begin(client, binUrl)) {
            if (http.GET() == 200) {
                int contentLength = http.getSize();
                
                Update.abort(); // Limpieza por si acaso
                
                if (Update.begin(contentLength, U_FLASH)) {
                    Serial.println(F("[OTA] Escribiendo binario..."));
                    WiFiClient* stream = http.getStreamPtr();
                    
                    // Usamos la escritura directa
                    size_t escrito = Update.writeStream(*stream);
                    
                    if (escrito == contentLength && Update.end(true)) {
                        Serial.println(F("[OTA] ¡Actualización Realizada con Éxito!"));
                        
                        Preferences prefs;
                        prefs.begin("sistema", false);
                        prefs.putBool("ota_done", true); 
                        prefs.end();

                        delay(1000);
                        ESP.restart();
                        return 1; // Realmente no llegará aquí por el restart
                    } else {
                        Serial.printf("[OTA] Error: %s\n", Update.errorString());
                        return 2; // Error al escribir
                    }
                }
            }
            http.end();
        }
        return 2; // Error al escribir
    } else {
        // No hay una nueva versión
        Serial.println(F("[OTA] El sistema ya está actualizado."));
        return 0; // Sistema al día
    }
}

// ====================================================================
//     INTERFAZ WEB (PWA) EN LA SD: descarga desde GitHub a /web
// ====================================================================
// Se llama desde setup() con WiFi y SIN panel (hay RAM de sobra para TLS).
// Descarga a un .tmp, comprueba tamano y cabecera gzip y solo entonces sustituye
// al fichero bueno: si algo falla, la interfaz anterior queda intacta.
bool descargarWebGitHub(char* resumen, size_t maxResumen) {
    Serial.printf("[Web] Inicio. Heap libre: %u | Bloque max: %u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());

    if (WiFi.status() != WL_CONNECTED) {
        snprintf(resumen, maxResumen, "Sin WiFi");
        return false;
    }

    if (!SD.exists(WEB_DIR)) SD.mkdir(WEB_DIR);
    SD.remove(WEB_FILE_TMP);                       // resto de una descarga anterior cortada

    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    if (!http.begin(client, GITHUB_WEB_URL)) {
        snprintf(resumen, maxResumen, "Error http.begin");
        return false;
    }
    http.setUserAgent("RetroPixelLED-Lite");
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.setTimeout(10000);

    int code = http.GET();
    if (code != 200) {
        snprintf(resumen, maxResumen, "GitHub respondio %d", code);
        http.end();
        return false;
    }

    int esperado = http.getSize();                 // -1 si el servidor no envia Content-Length
    File f = SD.open(WEB_FILE_TMP, FILE_WRITE);
    if (!f) {
        snprintf(resumen, maxResumen, "No se pudo escribir en la SD");
        http.end();
        return false;
    }
    int escritos = http.writeToStream(&f);         // <0 = error; con Content-Length exige que coincida
    f.close();
    http.end();

    bool valido = (escritos > 2048) && (esperado <= 0 || escritos == esperado);
    if (valido) {                                  // lo guardado debe medir lo mismo y empezar por 1F 8B (gzip)
        File v = SD.open(WEB_FILE_TMP, FILE_READ);
        valido = v && ((int)v.size() == escritos) && (v.read() == 0x1F) && (v.read() == 0x8B);
        if (v) v.close();
    }
    if (!valido) {
        SD.remove(WEB_FILE_TMP);
        if (escritos < 0) snprintf(resumen, maxResumen, "Descarga incompleta (error %d)", escritos);
        else              snprintf(resumen, maxResumen, "Archivo no valido (%d bytes)", escritos);
        return false;
    }

    // Sustitucion segura: la version anterior pasa a .bak y se restaura si algo falla
    if (SD.exists(WEB_FILE)) {
        SD.remove(WEB_FILE_BAK);
        SD.rename(WEB_FILE, WEB_FILE_BAK);
    }
    if (!SD.rename(WEB_FILE_TMP, WEB_FILE)) {
        if (SD.exists(WEB_FILE_BAK)) SD.rename(WEB_FILE_BAK, WEB_FILE);
        snprintf(resumen, maxResumen, "No se pudo guardar el archivo");
        return false;
    }
    SD.remove(WEB_FILE_BAK);

    snprintf(resumen, maxResumen, "Interfaz descargada (%d bytes)", escritos);
    Serial.printf("[Web] %s\n", resumen);
    return true;
}

void triggerDescargaIdiomas() {
    Preferences prefs;
    prefs.begin("sistema", false);
    prefs.putBool("idiomas_pending", true);
    prefs.end();

    Serial.println(F("[Idiomas] Bandera de descarga marcada. Reiniciando..."));
    delay(500);
    ESP.restart();
}

int descargarIdiomasGitHub(String &resumen) {
    Serial.printf("[Idiomas] Inicio. RAM Heap libre: %u bytes | Bloque max contiguo: %u bytes\n", 
                  ESP.getFreeHeap(), ESP.getMaxAllocHeap());

    if (WiFi.status() != WL_CONNECTED) { 
        resumen = "Sin WiFi"; 
        Serial.println("[Idiomas] Error: No hay conexion WiFi.");
        return 0; 
    }

    // 1. Verificación explícita de DNS
    IPAddress ipGitHub;
    if (!WiFi.hostByName("raw.githubusercontent.com", ipGitHub)) {
        resumen = "Fallo DNS (raw.githubusercontent.com)";
        Serial.println("[Idiomas] ERROR: No se pudo resolver la IP de GitHub via DNS.");
        return 0;
    }
    Serial.printf("[Idiomas] DNS resuelto correctamente -> IP: %s\n", ipGitHub.toString().c_str());

    const char* carpetaSD = "/idioma";
    if (!SD.exists(carpetaSD)) {
        SD.mkdir(carpetaSD);
        Serial.println("[Idiomas] Carpeta /idioma creada en la SD");
    }

    String contenidoLista = "";

    // 2. Descargar idiomas.txt con URL completa (configura SNI TLS automáticamente)
    {
        WiFiClientSecure client;
        client.setInsecure();

        HTTPClient http;
        String urlLista = String(GITHUB_RAW_BASE_URL) + "idiomas.txt";

        Serial.printf("[Idiomas] Conectando a: %s\n", urlLista.c_str());

        if (http.begin(client, urlLista)) {
            http.setUserAgent("RetroPixelLED-Lite");
            http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
            http.setTimeout(10000); // Timeout de 10s

            int code = http.GET();
            if (code == 200) {
                contenidoLista = http.getString();
                Serial.printf("[Idiomas] idiomas.txt obtenido correctamente (%d bytes)\n", contenidoLista.length());
            } else {
                resumen = "idiomas.txt dio error (" + String(code) + ")";
                Serial.printf("[Idiomas] Error HTTP al descargar idiomas.txt. Código: %d\n", code);
            }
            http.end();
        } else {
            resumen = "Error http.begin con URL";
            Serial.println("[Idiomas] Fallo http.begin() al procesar la URL");
        }
        client.stop();
    }

    if (contenidoLista.length() == 0) {
        if (resumen == "") resumen = "idiomas.txt esta vacio";
        return 0;
    }

    // 3. Recorrer la lista descargada y obtener cada archivo .json
    int descargados = 0, fallidos = 0;
    int posInicio = 0;

    while (posInicio < contenidoLista.length()) {
        int posFin = contenidoLista.indexOf('\n', posInicio);
        if (posFin == -1) posFin = contenidoLista.length();

        String linea = contenidoLista.substring(posInicio, posFin);
        linea.trim();
        posInicio = posFin + 1;

        if (linea.length() == 0 || !linea.endsWith(".json")) continue;

        Serial.printf("[Idiomas] Descargando '%s'... Heap libre: %u | Bloque max: %u\n", 
                      linea.c_str(), ESP.getFreeHeap(), ESP.getMaxAllocHeap());

        WiFiClientSecure fileClient;
        fileClient.setInsecure();

        HTTPClient httpFile;
        String urlArchivo = String(GITHUB_RAW_BASE_URL) + linea;

        if (httpFile.begin(fileClient, urlArchivo)) {
            httpFile.setUserAgent("RetroPixelLED-Lite");
            httpFile.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
            httpFile.setTimeout(10000);

            int codeArchivo = httpFile.GET();
            if (codeArchivo == 200) {
                String rutaSD = String(carpetaSD) + "/" + linea;
                File f = SD.open(rutaSD, FILE_WRITE);
                if (f) {
                    httpFile.writeToStream(&f);
                    f.close();
                    descargados++;
                    Serial.printf("[Idiomas] Guardado '%s' en SD correctamente\n", linea.c_str());
                } else {
                    fallidos++;
                    Serial.printf("[Idiomas] Error al abrir/escribir en SD la ruta '%s'\n", rutaSD.c_str());
                }
            } else {
                fallidos++;
                Serial.printf("[Idiomas] Error HTTP %d al descargar '%s'\n", codeArchivo, linea.c_str());
            }
            httpFile.end();
        } else {
            fallidos++;
            Serial.printf("[Idiomas] Fallo httpFile.begin() para '%s'\n", linea.c_str());
        }
        fileClient.stop();
    }

    resumen = String(descargados) + " archivo(s) descargado(s)";
    if (fallidos > 0) resumen += ", " + String(fallidos) + " fallo(s)";

    Serial.printf("[Idiomas] Proceso completado. Descargados: %d, Fallidos: %d. Heap final: %u\n", 
                  descargados, fallidos, ESP.getFreeHeap());

    return descargados;
}
// ====================================================================
//                        FUNCIONES DE FTP
// ====================================================================
void ejecutarModoFTP() {
    // 1. Forzar WiFi
    if (wifiEnable == 1 && wifi_ssid[0] != '\0') {
        if (WiFi.status() != WL_CONNECTED) {
            WiFi.mode(WIFI_STA);
            WiFi.begin(wifi_ssid, wifi_pass);
            int at = 0;
            while (WiFi.status() != WL_CONNECTED && at < 20) { delay(500); at++; }
        }
    }

    // 2. Iniciar FTP
    ftpSrv.begin("admin", "admin"); 

    // 3. Interfaz Visual Estática
    display->fillScreen(0);
    
    // 1. CARPETA (Cuerpo principal amarillo de la imagen)
    uint16_t colorCarpeta = display->color565(255, 230, 100); // Amarillo suave
    display->fillRoundRect(offset + 4, 11, 24, 16, 2, colorCarpeta); 
    // Pestaña superior de la carpeta
    display->fillRoundRect(offset + 4, 9, 10, 5, 1, colorCarpeta);

    // 2. FLECHAS (Verde subida, Azul bajada como en la imagen)
    uint16_t colorVerde = display->color565(50, 200, 50); // Verde brillante
    uint16_t colorAzul = display->color565(50, 150, 255);  // Azul claro

    // Flecha de Subida (Verde)
    // Triángulo (punta)
    display->fillTriangle(offset + 14, 1, offset + 18, 5, offset + 10, 5, colorVerde);
    // Rectángulo (cuerpo)
    display->fillRect(offset + 13, 5, 3, 4, colorVerde);

    // Flecha de Bajada (Azul)
    // Triángulo (punta)
    display->fillTriangle(offset + 24, 9, offset + 28, 5, offset + 20, 5, colorAzul);
    // Rectángulo (cuerpo)
    display->fillRect(offset + 23, 1, 3, 4, colorAzul);

    // 3. TEXTO "FTP" DENTRO DE LA CARPETA
    display->setTextSize(1);
    display->setTextColor(0); // Negro, para contrastar con el amarillo
    // Centramos "FTP" dentro del rectángulo de la carpeta
    // Coordenadas calculadas para que quede centrado en el RoundRect de 24x16
    display->setCursor(offset + 8, 16); 
    display->print("FTP");

    // Dirección IP (A la derecha de la carpeta)
    display->setTextColor(display->color565(255, 255, 255)); // Blanco
    display->setCursor(offset + 34, 16);
    display->print(WiFi.localIP().toString());

    display->flipDMABuffer();

    Serial.print(F("[FTP] Servidor listo en IP: "));
    Serial.println(WiFi.localIP().toString());

    // 4. Bucle infinito de mantenimiento
    while (true) {
        ftpSrv.handleFTP();

        // Si pulsas el botón (cualquier duración), salimos
        if (digitalRead(PIN_BOTON_MENU) == LOW) {
            Serial.println(F("[FTP] Cerrando FTP por Botón físico"));
            Preferences p;
            p.begin("sistema", false);
            p.putBool("ftp_mode", false);
            p.end();
            delay(1000);
            ESP.restart();
        }

        // Si pulsas cualquier botón IR, salimos
        if (IrReceiver.decode()) {
        //uint32_t codigoRecibido = IrReceiver.decodedIRData.command;
        uint32_t codigoRecibido = IrReceiver.decodedIRData.decodedRawData;
    
            // Solo salimos si el botón pulsado es exactamente el de OK/Validar
            if (codigoRecibido == ir_btn_ok) { 
                Serial.println(F("[FTP] Boton OK detectado. Cerrando servidor y reiniciando..."));
                Preferences p;
                p.begin("sistema", false);
                p.putBool("ftp_mode", false);
                p.end();
                delay(1000);
                ESP.restart();
            }

            //Limpiar el buffer para permitir la siguiente lectura
            IrReceiver.resume();
        }
        
        yield();
        delay(2);
    }
}

// ====================================================================
//                MOTOR DE REPRODUCCIÓN ARCADE REPLAYOS
// ====================================================================
bool marqueeEsGif = false;              // true si la marquesina actual es GIF, false si es BMP
std::vector<String> marqueeGifSecuencia; // rutas de los .gif a reproducir en bucle (base + _01, _02...)
int marqueeGifIndiceSecuencia = 0;       // qué elemento de la secuencia toca ahora

bool buscarSecuenciaGif(const char* rutaBase, std::vector<String>& out) {
    out.clear();
    char ruta[100];
    snprintf(ruta, sizeof(ruta), "%s.gif", rutaBase);
    if (!SD.exists(ruta)) return false;
    out.push_back(String(ruta));
    for (int i = 1; i < 100; i++) {
        snprintf(ruta, sizeof(ruta), "%s_%02d.gif", rutaBase, i);
        if (!SD.exists(ruta)) break;
        out.push_back(String(ruta));
    }
    return true;
}

bool buscarJuegoEnIndice_ReplayOS(const char* sistema, const char* juego) {
    char rutaIndice[80];
    snprintf(rutaIndice, sizeof(rutaIndice), "/Arcade/%s.txt", sistema);

    File archivo = SD.open(rutaIndice);
    if (!archivo) return false;

    long lo = 0;
    long hi = archivo.size();
    char linea[80];

    // Fase 1: saltos binarios hasta acotar una ventana pequeña (~512 bytes).
    // No exigimos alineación perfecta en cada salto (fuente de bugs con
    // líneas de longitud variable): solo nos acercamos, el ajuste fino
    // lo hace la Fase 2.
    while (hi - lo > 512) {
        long mid = lo + (hi - lo) / 2;
        archivo.seek(mid);
        while (archivo.position() < hi && archivo.read() != '\n') {} // alinear a inicio de línea

        long pos = archivo.position();
        if (pos >= hi) break; // sin más saltos de línea útiles: pasamos a la Fase 2

        int len = archivo.readBytesUntil('\n', linea, sizeof(linea) - 1);
        linea[len] = '\0';
        int l = strlen(linea);
        if (l > 0 && linea[l - 1] == '\r') linea[l - 1] = '\0';

        if (strcasecmp(linea, juego) < 0) lo = archivo.position();
        else hi = pos;
    }

    // Fase 2: barrido lineal de la ventana ya acotada (siempre pocas líneas)
    archivo.seek(lo);
    if (lo > 0) { while (archivo.position() < hi && archivo.read() != '\n') {} }

    bool encontrado = false;
    while (archivo.position() < hi && archivo.available()) {
        int len = archivo.readBytesUntil('\n', linea, sizeof(linea) - 1);
        linea[len] = '\0';
        int l = strlen(linea);
        if (l > 0 && linea[l - 1] == '\r') linea[l - 1] = '\0';
        if (strcasecmp(linea, juego) == 0) { encontrado = true; break; }
    }

    archivo.close();
    return encontrado;
}

void reproducirMarquesinaGIF_ReplayOS() {
    if (marqueeGifSecuencia.empty()) { marqueeEsGif = false; return; }
    interrumpirReproduccion = false; // limpiamos la señal que nos trajo aquí

    String gifPath = marqueeGifSecuencia[marqueeGifIndiceSecuencia];
    if (gif.open(gifPath.c_str(), GIFOpenFile, GIFCloseFile, GIFReadFile, GIFSeekFile, GIFDraw)) {
        x_offset = (panelW - gif.getCanvasWidth()) / 2;
        y_offset = (PANEL_RES_Y - gif.getCanvasHeight()) / 2;
        int delayMs;
        while (gif.playFrame(true, &delayMs)) {
            display->flipDMABuffer();
            verificarReplayOSLite(); // respeta su propio throttle (replayOSIntervaloActual)
            if (digitalRead(PIN_BOTON_MENU) == LOW || interrumpirReproduccion || estadoActual != ESTADO_ARCADE) {
                gif.close();
                return; // cambio de juego, fin de partida o menú
            }
            delay(delayMs > 0 ? delayMs : 10);
        }
        gif.close();
    } else {
        Serial.printf("[ReplayOS] Error abriendo GIF: %s\n", gifPath.c_str());
    }
    marqueeGifIndiceSecuencia = (marqueeGifIndiceSecuencia + 1) % marqueeGifSecuencia.size();
}

void mostrarMarquesinaBMP(const char* path) {
    File bmpFile = SD.open(path);
    if (!bmpFile) {
        Serial.print(F("Error: No se pudo abrir el BMP en "));
        Serial.println(path);
        return;
    }

    // Validamos que sea un BMP real antes de fiarnos de sus offsets
    char firma[2];
    bmpFile.read((uint8_t*)firma, 2);
    if (firma[0] != 'B' || firma[1] != 'M') {
        Serial.println(F("[BMP] Archivo no valido (falta cabecera BM)."));
        bmpFile.close();
        return;
    }

    // 1. Detectar profundidad de bits (está en el byte 28)
    bmpFile.seek(28);
    uint16_t bitsPerPixel = 0;
    bmpFile.read((uint8_t*)&bitsPerPixel, 2);

    // 2. Detectar dónde empiezan los píxeles (está en el byte 10)
    bmpFile.seek(10);
    uint32_t dataOffset = 0;
    bmpFile.read((uint8_t*)&dataOffset, 4);

    // Calculamos cuántos bytes ocupa cada píxel (3 o 4)
    int bytesPorPixel = bitsPerPixel / 8;
    if (bytesPorPixel != 3 && bytesPorPixel != 4) {
        Serial.printf(PSTR("[BMP] Profundidad no soportada: %d bits\n"), bitsPerPixel);
        bmpFile.close();
        return;
    }

    Serial.printf(PSTR("[BMP] Cargando %dbits (%d bytes/px) desde %s\n"), bitsPerPixel, bytesPorPixel, path);

    bmpFile.seek(dataOffset);

    // 3. Dibujamos BMP leyendo fila a fila (1 lectura SPI por fila, no por byte)
    const int ANCHO = 128;
    uint8_t filaBuffer[ANCHO * 4]; // suficiente para 24 o 32 bits

    for (int y = 31; y >= 0; y--) {
        int leidos = bmpFile.read(filaBuffer, ANCHO * bytesPorPixel);
        if (leidos < ANCHO * bytesPorPixel) break; // archivo truncado: cortamos limpio

        for (int x = 0; x < ANCHO; x++) {
            uint8_t* px = filaBuffer + (x * bytesPorPixel);
            // BMP guarda en orden BGR
            uint8_t b = px[0], g = px[1], r = px[2];
            display->drawPixel(x + offset, y, display->color565(r, g, b));
        }
    }

    bmpFile.close();
    Serial.println(F("Marquesina dibujada con éxito."));
}

void verificarReplayOSLite() {
    if (arcadeEnable != 3) return;

    static unsigned long ultimaConsulta = 0;
    if (millis() - ultimaConsulta < replayOSIntervaloActual) return;
    ultimaConsulta = millis();

    static WiFiClient client;
    static HTTPClient http;

    char url[80];
    snprintf(url, sizeof(url), "http://%s:55356/api/v1/get_status", replayOS_IP);

    http.setConnectTimeout(800);
    http.setTimeout(1200);
    http.setReuse(true); 

    if (!http.begin(client, url)) {
        Serial.println(F("[ReplayOS] No se pudo iniciar conexión"));
        return;
    }
    http.addHeader("X-RePlay-Token", replayOS_Token);

    int httpCode = http.GET();

    if (httpCode != HTTP_CODE_OK) {
        http.end();
        replayOSFallosConsecutivos++;
        if (replayOSFallosConsecutivos > 1) {
            replayOSIntervaloActual = min(3000UL * (1UL << min(replayOSFallosConsecutivos - 1, 3)), 30000UL);
        }
        if (httpCode > 0) {
            Serial.printf(PSTR("[ReplayOS] Fallo HTTP: %d (intento %d, próximo en %lums)\n"),
                          httpCode, replayOSFallosConsecutivos, replayOSIntervaloActual);
        } else {
            Serial.printf(PSTR("[ReplayOS] Sin respuesta (err %d, intento %d, próximo en %lums)\n"),
                          httpCode, replayOSFallosConsecutivos, replayOSIntervaloActual);
        }
        return;
    }

    replayOSFallosConsecutivos = 0;
    replayOSIntervaloActual = 3000;

    StaticJsonDocument<64> filter;
    filter["system"]    = true;
    filter["game_file"] = true;
    filter["view_id"]   = true;

    StaticJsonDocument<320> doc;
    DeserializationError err = deserializeJson(doc, http.getStream(),
                                                DeserializationOption::Filter(filter));
    http.end();

    if (err) {
        Serial.printf(PSTR("[ReplayOS] Error JSON: %s\n"), err.c_str());
        return;
    }

    int viewId = doc["view_id"] | 0;

    // CASO 1: NO ESTAMOS JUGANDO
    if (viewId != 2) {
        if (ultimoJuegoCargado.length() > 0) {
            Serial.println(F("[ReplayOS] Fuera de juego. Restableciendo a modo normal."));
            ultimoJuegoCargado = "";
            marqueeEsGif = false;
            marqueeGifSecuencia.clear();
            estadoActual = ESTADO_GIFS;
            saliendoAGifs = true;
            interrumpirReproduccion = true;
        }
        return;
    }

    // CASO 2: SI ESTAMOS JUGANDO 
    const char* rawSystem   = doc["system"];
    const char* rawGameFile = doc["game_file"];
    if (!rawSystem || !rawGameFile) return;

    char juegoLimpio[64] = "";
    {
        const char* barra = strrchr(rawGameFile, '/');
        const char* base  = barra ? barra + 1 : rawGameFile;
        const char* punto = strrchr(base, '.');
        size_t len = punto ? (size_t)(punto - base) : strlen(base);
        if (len >= sizeof(juegoLimpio)) len = sizeof(juegoLimpio) - 1;
        memcpy(juegoLimpio, base, len);
        juegoLimpio[len] = '\0';
    }

    if (ultimoJuegoCargado == juegoLimpio) return;

    ultimoJuegoCargado = juegoLimpio;
    interrumpirReproduccion = true;

    Serial.printf(PSTR("[ReplayOS] Nuevo juego detectado: %s [%s]\n"), juegoLimpio, rawSystem);

    // --- GIF: (juego -> sistema -> _default) ---
    char baseSubcarpeta[96], baseDirecta[80], baseSistema[80];
    snprintf(baseSubcarpeta, sizeof(baseSubcarpeta), "/arcade/%s/%s", rawSystem, juegoLimpio);
    snprintf(baseDirecta,    sizeof(baseDirecta),    "/arcade/%s", juegoLimpio);
    snprintf(baseSistema,    sizeof(baseSistema),    "/arcade/%s", rawSystem);
    const char* baseDefault = "/arcade/_default";

    std::vector<String> secuenciaGif;
    bool esGif = false;
    bool juegoIndexado = buscarJuegoEnIndice_ReplayOS(rawSystem, juegoLimpio);

    if (juegoIndexado) {
        esGif = buscarSecuenciaGif(baseSubcarpeta, secuenciaGif) ||
                buscarSecuenciaGif(baseDirecta, secuenciaGif);
    }
    if (!esGif) esGif = buscarSecuenciaGif(baseSistema, secuenciaGif);
    if (!esGif) esGif = buscarSecuenciaGif(baseDefault, secuenciaGif);

    if (esGif) {
        marqueeGifSecuencia = secuenciaGif;
        marqueeGifIndiceSecuencia = 0;
        marqueeEsGif = true;
        estadoActual = ESTADO_ARCADE;
        return;
    }
    marqueeEsGif = false;
    // --- FIN GIF ---

    // --- BMP: (juego -> sistema -> _default) ---
    char rutaSubcarpeta[96], rutaDirecta[80], rutaSistema[80];
    snprintf(rutaSubcarpeta, sizeof(rutaSubcarpeta), "/arcade/%s/%s.bmp", rawSystem, juegoLimpio);
    snprintf(rutaDirecta,    sizeof(rutaDirecta),    "/arcade/%s.bmp", juegoLimpio);
    snprintf(rutaSistema,    sizeof(rutaSistema),    "/arcade/%s.bmp", rawSystem);
    const char* rutaDefault = "/arcade/_default.bmp";

    bool cargadoConExito = false;
    const char* rutaFinalBMP = nullptr;

    if (juegoIndexado) {
        if (SD.exists(rutaSubcarpeta)) {
            rutaFinalBMP = rutaSubcarpeta;
            cargadoConExito = true;
        } else if (SD.exists(rutaDirecta)) {
            rutaFinalBMP = rutaDirecta;
            cargadoConExito = true;
        }
    }

    if (!cargadoConExito && SD.exists(rutaSistema)) {
        rutaFinalBMP = rutaSistema;
        cargadoConExito = true;
    }

    if (!cargadoConExito && SD.exists(rutaDefault)) {
        rutaFinalBMP = rutaDefault;
        cargadoConExito = true;
    }

    if (cargadoConExito) {
        estadoActual = ESTADO_ARCADE;
        display->fillScreen(0);
        mostrarMarquesinaBMP(rutaFinalBMP);
        display->flipDMABuffer();
    } else {
        Serial.println(F("[ReplayOS] Faltan logo y juego. Derivando al motor de GIFs"));
        estadoActual = ESTADO_GIFS;
        saliendoAGifs = true;
    }
}
// ====================================================================
//     MOTOR DE REPRODUCCIÓN ARCADE BATOCERA / RECALBOX / RETROBAT
// ====================================================================
// --- Estado persistente del streaming de marquesina/animación por TCP ---
static WiFiClient marqueeClient;
static uint8_t* marqueeBuffer = nullptr;
static int marqueeIndice = 0;
static unsigned long marqueeUltimoByte = 0;

// Solo libera recursos de red (buffer + socket). NUNCA toca estadoActual:
// la imagen o el último frame se quedan en pantalla hasta que llegue un STOP explícito.
void liberarRecursosMarquesina() {
    if (marqueeClient) marqueeClient.stop();
    if (marqueeBuffer) { free(marqueeBuffer); marqueeBuffer = nullptr; }
    marqueeIndice = 0;
}

void verificarMarquesinaTCP() {
    if (WiFi.status() != WL_CONNECTED || arcadeEnable == 0) return;

    // 1. ¿Hay un cliente nuevo? Si ya había uno activo, lo sustituimos
    //    (el último que se conecta manda: útil si cambias rápido de juego).
    WiFiClient nuevoClient = tcpServer.available();
    if (nuevoClient) {
        liberarRecursosMarquesina();
        marqueeClient = nuevoClient;
        marqueeBuffer = (uint8_t*)malloc(12288);
        if (marqueeBuffer == nullptr) {
            Serial.println(F("[ERROR] No hay memoria RAM suficiente para el buffer TCP"));
            marqueeClient.stop();
            return;
        }
        marqueeIndice = 0;
        marqueeUltimoByte = millis();
    }

    if (!marqueeClient || !marqueeClient.connected()) {
        if (marqueeBuffer) liberarRecursosMarquesina();
        return;
    }

    int disponibles = marqueeClient.available();
    if (disponibles == 0) {
        // 3s sin nada: puede ser un frame estático que ya se cerró por su cuenta,
        // o un streamer que murió/la red se cortó a media partida.
        // En AMBOS casos solo limpiamos el socket — jamás tocamos estadoActual aquí.
        // Solo el STOP explícito (más abajo) puede devolvernos a GIFs de playlist.
        if (millis() - marqueeUltimoByte > 3000) {
            liberarRecursosMarquesina();
        }
        return;
    }
    marqueeUltimoByte = millis();

    // 2. Detección de STOP: exigimos los 4 bytes exactos "STOP", no solo el primero,
    //    para no confundir un píxel con valor 0x53 (='S') con un comando real.
    if (marqueeIndice < 4) {
        int necesarios = 4 - marqueeIndice;
        int aLeerCabecera = min(disponibles, necesarios);
        int leidosCabecera = marqueeClient.read(marqueeBuffer + marqueeIndice, aLeerCabecera);
        if (leidosCabecera > 0) marqueeIndice += leidosCabecera;
        disponibles -= leidosCabecera;

        if (marqueeIndice < 4) return; // aún no hay suficientes bytes para decidir

        if (memcmp(marqueeBuffer, "STOP", 4) == 0) {
            liberarRecursosMarquesina();
            estadoActual = ESTADO_GIFS;
            saliendoAGifs = true;
            interrumpirReproduccion = true;
            return;
        }
        // No era STOP: esos 4 bytes ya acumulados son píxeles válidos del frame,
        // seguimos rellenando el resto con normalidad abajo.
    }

    // 3. Rellenamos el buffer con lo que haya disponible AHORA, sin esperar a nada más
    int espacio = 12288 - marqueeIndice;
    int aLeer = min(disponibles, espacio);
    if (aLeer > 0) {
        int leidos = marqueeClient.read(marqueeBuffer + marqueeIndice, aLeer);
        if (leidos > 0) marqueeIndice += leidos;
    }

    // 4. ¿Frame completo? Lo pintamos y seguimos escuchando el siguiente por el MISMO socket
    if (marqueeIndice >= 12288) {
        interrumpirReproduccion = true;
        estadoActual = ESTADO_ARCADE;
        display->fillScreen(0);

        int idx = 0;
        for (int y = 0; y < 32; y++) {
            for (int x = 0; x < 128; x++) {
                uint8_t r = marqueeBuffer[idx++];
                uint8_t g = marqueeBuffer[idx++];
                uint8_t b = marqueeBuffer[idx++];
                display->drawPixel(x + offset, y, display->color565(r, g, b));
            }
        }
        display->flipDMABuffer();

        marqueeIndice = 0; // no cerramos: listos para recibir el siguiente frame
    }
}

// ====================================================================
//                     MOTOR DE REPRODUCCIÓN GIFs
// ====================================================================
String obtenerSiguienteGifSD() {
    // Si no hay playlist seleccionada, no intentamos abrir nada
    if (playlistActiva[0] == '\0') return "";

    File cacheFile = SD.open(playlistActiva, FILE_READ);
    if (!cacheFile) {
        Serial.print(F("Error: No se pudo abrir "));
        Serial.println(playlistActiva);
        return "";
    }

    // Lógica de Random / Secuencial
    if (randomMode == 1) {
        uint32_t fileSize = cacheFile.size();
        if (fileSize > 15) { 
            uint32_t randomPos = esp_random() % (fileSize - 10);
            cacheFile.seek(randomPos);
            if (randomPos != 0) {
                while (cacheFile.available()) {
                    if (cacheFile.read() == '\n') break; 
                }
            }
        }
    } else {
        if (gifCachePosition > 0) cacheFile.seek(gifCachePosition);
    }

    if (!cacheFile.available()) {
        cacheFile.seek(0);
        if (randomMode == 0) gifCachePosition = 0;
    }

    String gifPath = cacheFile.readStringUntil('\n');
    gifPath.trim();

    // Guardamos posición para el modo secuencial
    if (randomMode == 0) gifCachePosition = cacheFile.position();
    
    cacheFile.close();
    return gifPath;
}

void ejecutarModoGifLite() {
    if (saliendoAGifs) {
        interrumpirReproduccion = false;
        saliendoAGifs = false;
    }

    if (interrumpirReproduccion) return; // Si algo lo bloqueó, no hacemos nada

    String gifPath = obtenerSiguienteGifSD();
    if (gifPath == "" || interrumpirReproduccion) return; // Si se activó la bandera buscando en la SD, salimos

    // Abrimos el archivo GIF
    if (gif.open(gifPath.c_str(), GIFOpenFile, GIFCloseFile, GIFReadFile, GIFSeekFile, GIFDraw)) {
        
        // Ajustamos el offset para centrar en el segundo panel
        x_offset = (panelW - gif.getCanvasWidth()) / 2; 
        y_offset = (PANEL_RES_Y - gif.getCanvasHeight()) / 2; 
        
        display->clearScreen(); 

        int delayMs;
        unsigned long t0 = millis();
        // Bucle de frames del GIF
        while (gif.playFrame(false, &delayMs)) {

            leerControlRemoto();

            // 1. Escuchamos siempre el servidor web (PWA, Ajustes, Temporizador...)
             server.handleClient();
            if (arcadeEnable > 0) {
                verificarMarquesinaTCP(); // Batocera, Recalbox y RetroBat
                if (arcadeEnable == 3) verificarReplayOSLite(); // ReplayOS
            }

            // 2. Salida inmediata si hay cambio de estado o botón
            if (digitalRead(PIN_BOTON_MENU) == LOW || interrumpirReproduccion || (arcadeEnable > 0 && estadoActual == ESTADO_ARCADE)) {
                interrumpirReproduccion = true;
                break;
            }
            
            display->flipDMABuffer();

            // 3. Espera solo lo que falta, contando desde t0
            unsigned long esperaMs = ((unsigned long)delayMs * gifDelayPct) / 100;
            while (millis() - t0 < esperaMs) {

                 leerControlRemoto();
                 server.handleClient();

                if (arcadeEnable > 0) { 
                    verificarMarquesinaTCP();
                    if (arcadeEnable == 3) verificarReplayOSLite();
                    if (estadoActual == ESTADO_ARCADE) {
                        interrumpirReproduccion = true;
                        break; 
                    }
                }
                if (digitalRead(PIN_BOTON_MENU) == LOW) break;
                if (interrumpirReproduccion) break;
                yield(); // Mantiene estable el WiFi
            }
            if (interrumpirReproduccion) break;
            
            t0 = millis();
        }
        
        gif.close();
        
        // Solo contamos el GIF si se reprodujo entero
        if (!interrumpirReproduccion) {
            gifsPlayed++;
            gifsDesdeTexto++;
        }
        
    } else {
        Serial.printf("Error abriendo GIF: %s\n", gifPath.c_str());
    }
}

// ====================================================================
//                     SISTEMA DE GESTION SD
// ====================================================================
bool iniciarSD(int mhzDeseado) {
    const int escalera[] = {25, 20, 10, 4};
    for (int i = 0; i < 4; i++) {
        if (escalera[i] > mhzDeseado) continue;
        SD.end();
        if (SD.begin(SD_CS_PIN, SPI, escalera[i] * 1000000UL)) {
            Serial.printf("[SD] OK a %d MHz\n", escalera[i]);
            return true;
        }
        Serial.printf("[SD] Fallo a %d MHz\n", escalera[i]);
    }
    return false;
}

// ====================================================================
//                     SETUP Y LOOP PRINCIPAL
// ====================================================================
void setup() {
    Serial.begin(115200);
    Serial.println(F("\n=== RETRO PIXEL LED LITE v" FIRMWARE_VERSION " ==="));

    pinMode(PIN_BOTON_MENU, INPUT_PULLUP);

    // 0. Inicializar el receptor IR
    IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK); 
    Serial.println(F("Receptor IR inicializado en GPIO 34"));
    
    // 1. Iniciar SD y Cargar Configuración
    bool sdOk = true;

    SPI.begin(VSPI_SCLK, VSPI_MISO, VSPI_MOSI, SD_CS_PIN);
    if (!SD.begin(SD_CS_PIN)) { // 4 MHz: solo para poder leer config.ini
        Serial.println(F("Error FATAL: No se detecta SD."));
        sdOk = false;
    } else {
        leerConfigIni();
        cargarAjustesTimer();
        cargarTextoGuardado();
        if (sdSpeed != 4) { // reinicia a la velocidad configurada
            if (!iniciarSD(sdSpeed)) {
                Serial.println(F("Error FATAL: la SD no responde tras cambiar la velocidad."));
                sdOk = false;
            }
        }
    }

    // 2. Comprobacion para entrar en Modo FTP
    Preferences pFTP;
    pFTP.begin("sistema", true);
    bool entrarFTP = pFTP.getBool("ftp_mode", false);
    pFTP.end();

    // A. Si la SD falló, ignoramos el modo FTP por seguridad
    if (!sdOk) entrarFTP = false;

    // B. ¿Hay que abrir el portal WiFi?
    int doubleBuffOriginal = doubleBuff;
    bool portalWiFi = portalWiFiNecesario(sdOk, entrarFTP);
    if (portalWiFi) doubleBuff = 0;    // el portal necesita RAM (se restaura al guardar)

    if (sdOk) {
        // 3. Comprobacion de Actualización
        Preferences prefsOTA;
        prefsOTA.begin("sistema", false);
    
        // A. ¿Hay actualización pendiente?
        bool otaPendiente = prefsOTA.getBool("ota_pending", false);
        // B. ¿Venimos de actualizar con éxito?
        bool otaRecienHecha = prefsOTA.getBool("ota_done", false);
        // C. ¿Descarda de Idiomas?
        bool idiomasPendiente = prefsOTA.getBool("idiomas_pending", false);
        bool webPendiente = prefsOTA.getBool("web_pending", false);

        if (otaPendiente) {
            prefsOTA.putBool("ota_pending", false);
            prefsOTA.end();
            resultadoOTA = buscarEInstalarOTA();

        } else if (otaRecienHecha) {
            prefsOTA.putBool("ota_done", false); // Limpiamos la bandera
            prefsOTA.end();
            resultadoOTA = 1; // Marcamos ÉXITO para el panel

                } else if (webPendiente) {
            prefsOTA.putBool("web_pending", false);
            prefsOTA.end();

            WiFi.mode(WIFI_STA);
            WiFi.begin(wifi_ssid, wifi_pass);
            int attempts = 0;
            while (WiFi.status() != WL_CONNECTED && attempts < 20) {
                delay(500);
                attempts++;
            }

            char resumenWeb[64];
            bool okWeb = false;
            if (WiFi.status() == WL_CONNECTED) {
                okWeb = descargarWebGitHub(resumenWeb, sizeof(resumenWeb));
            } else {
                snprintf(resumenWeb, sizeof(resumenWeb), "Sin WiFi tras reinicio");
            }

            Preferences prefsRes;
            prefsRes.begin("sistema", false);
            prefsRes.putString("web_res", resumenWeb);
            prefsRes.putBool("web_ok", okWeb);
            prefsRes.end();

        } else if (idiomasPendiente) {
            prefsOTA.putBool("idiomas_pending", false);
            prefsOTA.end();

            WiFi.mode(WIFI_STA);
            WiFi.begin(wifi_ssid, wifi_pass);
            int attempts = 0;
            while (WiFi.status() != WL_CONNECTED && attempts < 20) {
                delay(500);
                attempts++;
            }

            String resumenIdiomas;
            int n = 0;
            if (WiFi.status() == WL_CONNECTED) {
                n = descargarIdiomasGitHub(resumenIdiomas);
            } else {
                resumenIdiomas = "Sin WiFi tras reinicio";
            }

            Preferences prefsRes;
            prefsRes.begin("sistema", false);
            prefsRes.putString("idiomas_res", resumenIdiomas);
            prefsRes.putBool("idiomas_ok", n > 0);
            prefsRes.end();

        } else {
            prefsOTA.end();
        }

        // 4. Conexión WiFi
        // Comprobamos primero si el WiFi está activado por el usuario y si vamos a entrar en FTP
        if (wifiEnable == 1 && !entrarFTP && wifi_ssid[0] != '\0' && !portalWiFi) { 
            WiFi.mode(WIFI_STA);
            WiFi.setSleep(false);
            WiFi.begin(wifi_ssid, wifi_pass);
            aplicarWifiTxPower();
    
            Serial.print(F("Conectando para actualizar datos..."));
            int attempts = 0;
            while (WiFi.status() != WL_CONNECTED && attempts < 20) {
                delay(500);
                Serial.print(F("."));
                attempts++;
            }

            if(WiFi.status() == WL_CONNECTED) {
                Serial.println(F(" ¡Conectado!"));
                Serial.print(F("IP local: ")); Serial.println(WiFi.localIP());
        
                // A. Sincronizar Hora (Solo si el Reloj está ON)
                if (clockEnable == 1 || timerEnable == true) {
                    configTzTime(time_zone, ntpServer);
                    // Esperar sincronización de hora
                    time_t now = time(nullptr);
                    attempts = 0;
                    while (now < 10000 && attempts < 10) { 
                        delay(500); 
                        now = time(nullptr); 
                        attempts++; 
                    }
                }   
                // B. Sincronizar Clima (Solo si el Tiempo está ON)
                if (weatherEnable == 1) {
                    actualizarClimaLite();
                    lastWeatherUpdate = millis();
                }       
                // C. Si Arcade está habilitado, el Modo Texto está activo o configuración por APP mantenemos WiFi conectado
                if (arcadeEnable > 0 || textEnable || confiAppEnable) {
                    wifiDebeEstarActivo = true;
                    Serial.print(F("[WIFI] Manteniendo conexión activa por:"));
    
                    if (arcadeEnable > 0) {
                     const char* nombresArcade[] = {"OFF", "Batocera", "Recalbox", "ReplayOS", "RetroBat"};
                        // Aseguramos que el índice esté en rango (1 a 4)
                        int indexArcade = (arcadeEnable >= 1 && arcadeEnable <= 4) ? arcadeEnable : 0;
                        Serial.printf(PSTR(" Modo Arcade [%s]"), nombresArcade[indexArcade]);
                    }
    
                    if (textEnable) {
                        Serial.print(F(" Modo Texto"));
                    }

                    if (confiAppEnable) {
                        Serial.print(F(" Confi APP"));
                    }
    
                    Serial.println(); // Salto de línea final
                } else {
                    Serial.println(F("[WIFI] Modo Arcade, Texto y Confi APP OFF: Desconectando tras actualización."));
                    WiFi.disconnect(true);
                    WiFi.mode(WIFI_OFF);
                    delay(500);

                    Serial.printf(PSTR("[MEMORIA] RAM libre tras WiFi: %d bytes\n"), ESP.getFreeHeap());
                }

                } else {
                    Serial.println(F(" Falló la conexión."));

                    // Misma condición que en la rama conectada: si hay funciones que
                    // dependen de la red, gestionarReconexionWiFi() seguirá reintentando
                    if (arcadeEnable > 0 || textEnable || confiAppEnable) {
                        wifiDebeEstarActivo = true;
                        Serial.println(F("[WIFI] Sin red al arrancar: se reintentará en segundo plano."));
                }
            }
        
        } else {
            Serial.println(F("WiFi desactivado por el usuario, SSID vacío o Modo FTP Activo. Saltando red para solicitar datos..."));
        }

    }

    // 5. Inicializar PANEL

    // A. Variables de mapeo dinámico (Inicializadas por defecto en RGB)
    int8_t pR1 = R1_PIN;
    int8_t pG1 = G1_PIN;
    int8_t pB1 = B1_PIN;
    int8_t pR2 = R2_PIN;
    int8_t pG2 = G2_PIN;
    int8_t pB2 = B2_PIN;

    // B. Aplicar lógica de intercambio según el config.ini
    if (strcmp(colorOrder, "RBG") == 0) {
        pG1 = B1_PIN;
        pB1 = G1_PIN;
        pG2 = B2_PIN;
        pB2 = G2_PIN;
        Serial.println(F("[PANEL] Orden de colores ajustado a RBG."));
    } else if (strcmp(colorOrder, "GBR") == 0) {
        pR1 = G1_PIN;
        pG1 = B1_PIN;
        pB1 = R1_PIN;
        pR2 = G2_PIN;
        pG2 = B2_PIN;
        pB2 = R2_PIN;
        Serial.println(F("[PANEL] Orden de colores ajustado a GBR."));
    } else {
        Serial.println(F("[PANEL] Orden de colores por defecto: RGB."));
    }

    // C. Configuración de pines usando las variables dinámicas y Offset segun numero de paneles
    HUB75_I2S_CFG::i2s_pins pin_config = { pR1, pG1, pB1, pR2, pG2, pB2, A_PIN, B_PIN, C_PIN, D_PIN, E_PIN, LAT_PIN, OE_PIN, CLK_PIN };

    panelW = PANEL_RES_X * panelChain;
    offset = 0;

    // D. Inicialización de la configuración de la matriz
    HUB75_I2S_CFG matrix_config(PANEL_RES_X, MATRIX_HEIGHT, panelChain, pin_config);
    
    if (i2sSpeed == 0) matrix_config.i2sspeed = HUB75_I2S_CFG::HZ_8M;
    else if (i2sSpeed == 1) matrix_config.i2sspeed = HUB75_I2S_CFG::HZ_10M;
    else if (i2sSpeed == 2) matrix_config.i2sspeed = HUB75_I2S_CFG::HZ_16M;
    else if (i2sSpeed == 3) matrix_config.i2sspeed = HUB75_I2S_CFG::HZ_20M;

    matrix_config.latch_blanking = latchBlank;
    matrix_config.min_refresh_rate = refreshMin;
    matrix_config.clkphase = (clkPhase != 0);
    matrix_config.line_decoder = HUB75_I2S_CFG::TYPE138;   // por defecto de la librería
    switch (driverIdx) {
        case 1: matrix_config.driver = HUB75_I2S_CFG::FM6124; break;
        case 2: matrix_config.driver = HUB75_I2S_CFG::FM6126A; break;
        case 3: matrix_config.driver = HUB75_I2S_CFG::ICN2038S; break;
        case 4: matrix_config.driver = HUB75_I2S_CFG::MBI5124; break;
        case 5: // SM5266P es un decodificador de filas, no un driver de columnas
            matrix_config.driver = HUB75_I2S_CFG::SHIFTREG;
            matrix_config.line_decoder = HUB75_I2S_CFG::SM5266P;
            break;
        case 6: // DP3246 va con decodificadores de fila tipo 595 (SM5368 / DP32020A)
            matrix_config.driver = HUB75_I2S_CFG::DP3246;
            matrix_config.line_decoder = HUB75_I2S_CFG::TYPE595;
            break;
        default: matrix_config.driver = HUB75_I2S_CFG::SHIFTREG; break;
    }
    Serial.printf(PSTR("[PANEL] CLKPHASE=%d DRIVER=%s\n"), clkPhase, driverNombres[driverIdx]);
    
    // FTP con Doble Buff desactivado
    bool usarDoubleBuff = (doubleBuff == 1) && !entrarFTP;
        matrix_config.double_buff = usarDoubleBuff;

    Serial.printf(PSTR("[PANEL] Intentando arrancar — DoubleBuff: %s "),usarDoubleBuff ? "ON" : "OFF");    
   
    // Primer intento (con la configuración solicitada)
    display = new MatrixPanel_I2S_DMA(matrix_config);
    if (display) { 
        if (!display || !display->begin()) {
            // Fallback automático: si double_buff falló, reintenta con single
            if (usarDoubleBuff) {
                Serial.println(F("[PANEL] Double Buffer insuficiente — reintentando con Single Buffer..."));
                if (display) { delete display; display = nullptr; }
                matrix_config.double_buff = false;
                display = new MatrixPanel_I2S_DMA(matrix_config);

                if (!display || !display->begin()) {
                    Serial.println(F("[ERROR FATAL] El display no puede arrancar en Single Buff."));
                    delay(500);
                    ESP.restart();
                }
                Serial.println(F("[PANEL] Single Buffer activo (RAM insuficiente para Double Buffer)."));
            } else {
                Serial.println(F("[ERROR FATAL] El display no puede arrancar."));
                delay(500);
                ESP.restart();
            }
        } else {

            Serial.println(F("[PANEL] Display OK"));
            if (usarDoubleBuff) {
                size_t bloque = ESP.getMaxAllocHeap();
                Serial.printf(PSTR("[PANEL] Double Buffer: libre=%u maxBloque=%u (minimo %u)\n"),
                              ESP.getFreeHeap(), (unsigned)bloque, (unsigned)DB_MIN_BLOQUE);
                if (bloque < DB_MIN_BLOQUE) {
                    Serial.println(F("[PANEL] RAM insuficiente con Double Buffer - pasando a Single Buffer..."));
                    delete display; display = nullptr;
                    matrix_config.double_buff = false;
                    display = new MatrixPanel_I2S_DMA(matrix_config);
                    if (!display || !display->begin()) {
                        Serial.println(F("[ERROR FATAL] El display no puede arrancar en Single Buff."));
                        delay(500);
                        ESP.restart();
                    }
                    Serial.println(F("[PANEL] Single Buffer activo (RAM insuficiente para Double Buffer)."));
                }
            }
            Serial.printf("[RAM] libre=%u maxBloque=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
        }
        doubleBuffActivo = matrix_config.double_buff;
        display->setTextWrap(false);
        display->setBrightness8(brightness);
        display->fillScreen(0);

        // --- AVISO DE FALLO SD ---
        if (!sdOk) {
            display->setTextColor(display->color565(255, 0, 0));
            display->setCursor(offset + 31, 12);
            display->print("ERROR NO SD");
            display->flipDMABuffer();
            
            // Bloqueo total: el sistema se queda aquí hasta que se reinicie
            while(true) { delay(1000); } 
        }

        // Si entramos en FTP, saltamos a la función dedicada y el setup muere aquí
        if (entrarFTP) {
            ejecutarModoFTP(); 
        }

        // --- AVISO DE ESTADO DE ACTUALIZACIÓN ---
        if (resultadoOTA == 0) { // Sistema al día
            display->setTextColor(display->color565(255, 255, 255));
            display->setCursor(offset + 7, 8);
            display->print("Ya tienes la ultima");
            display->setCursor(offset + 1, 18);
            display->print("No hay que actualizar");
            display->flipDMABuffer();
            delay(3000);
            display->fillScreen(0);
        } 
        else if (resultadoOTA == 1) { // ¡ACTUALIZADO CON ÉXITO!
            display->setTextColor(display->color565(255, 255, 255));
            display->setCursor(offset + 25, 8);
            display->print("Actualizacion");
            display->setCursor(offset + 4, 18);
            display->print("Completada con Exito");
            display->flipDMABuffer();
            delay(3000);
            display->fillScreen(0);
        } 
        else if (resultadoOTA == 2) { // Error
            display->setTextColor(display->color565(255, 0, 0));
            display->setCursor(offset + 10, 12);
            display->print("ERROR ACTUALIZANDO");
            display->flipDMABuffer();
            delay(3000);
            display->fillScreen(0);
        }

        // --- DIBUJO DEL LOGO "RETRO PIXEL" ---
        display->setTextSize(1);
        display->setTextColor(display->color565(150, 150, 150)); 
        display->setCursor(offset + 30, 3);
        display->print("RETRO PIXEL");

        // --- DIBUJO DE "LED" (Coloreado) ---
        // L en Rojo
        display->setTextColor(display->color565(255, 0, 0));
        display->setCursor(offset + 40, 15);
        display->print("L");
        
        // E en Verde
        display->setTextColor(display->color565(0, 255, 0));
        display->setCursor(offset + 48, 15);
        display->print("E");
        
        // D en Azul
        display->setTextColor(display->color565(0, 0, 255));
        display->setCursor(offset + 56, 15);
        display->print("D");

        // --- DIBUJO DE "lite" ---
        display->setTextColor(display->color565(200, 200, 200));
        display->setCursor(offset + 65, 15);
        display->print("lite");

        // --- LÍNEAS DE CONTORNO ---
        uint16_t borderCol = display->color565(80, 80, 80);
        display->drawRect(offset + 28, 1, 72, 11, borderCol); 
        display->drawRect(offset + 33, 13, 62, 11, borderCol); 

        // --- MOSTRAR VERSIÓN DEL FIRMWARE ---
        display->setCursor(offset + 46, 25);
        display->setTextColor(display->color565(100, 100, 100)); // Gris suave
        display->print("v");
        display->print(FIRMWARE_VERSION);

        display->flipDMABuffer();
        delay(1500);
    }
    
    gif.begin(LITTLE_ENDIAN_PIXELS);

    if (portalWiFi) ejecutarPortalWiFi(doubleBuffOriginal);

    // 5. Arrancamos el servidor
    // Solo si el WiFi está conectado
    if (WiFi.status() == WL_CONNECTED) {
        registrarRutasWeb();
        rutasRegistradas = true;
    }

    if (mostrarIP) {
        // 1. DIBUJO DEL MÓVIL
    uint16_t colorMovil = display->color565(70, 70, 70);       // Gris oscuro para la carcasa externa
    uint16_t colorPantalla = display->color565(20, 180, 255);  // Azul celeste para la pantalla
    uint16_t colorDetalle = display->color565(255, 255, 255);  // Blanco para altavoz y botón

    display->fillScreen(0);

    // Carcasa del móvil (x, y, ancho, alto, radio, color)
    display->fillRoundRect(offset + 8, 4, 14, 24, 2, colorMovil); 

    // Pantalla interior
    display->fillRect(offset + 10, 7, 10, 16, colorPantalla);

    // Altavoz (Pequeña línea horizontal en el marco superior)
    display->drawLine(offset + 13, 5, offset + 16, 5, colorDetalle);

    // Botón de inicio (Dos píxeles en el marco inferior)
    display->drawPixel(offset + 14, 25, colorDetalle);
    display->drawPixel(offset + 15, 25, colorDetalle);

    // 2. TEXTO CON LA DIRECCIÓN IP
    display->setTextSize(1);
    display->setTextColor(display->color565(255, 255, 255)); // Texto Blanco
    
    // Alineamos el texto a la derecha del móvil y centrado en el eje Y
    display->setCursor(offset + 32, 13); 
    display->print(WiFi.localIP().toString());

    display->flipDMABuffer();

    delay(5000);
    display->fillScreen(0);
    }

    // Intentamos recuperar la última playlist guardada
    Preferences prefs;
    prefs.begin("retro-lite", true); // Modo lectura
    String tmp = prefs.getString("lastList", "");
    strlcpy(playlistActiva, tmp.c_str(), sizeof(playlistActiva));
    prefs.end();

    // --- LÓGICA DE FALLBACK (PLUG & PLAY) ---
    if (playlistActiva[0] == '\0' || !SD.exists(playlistActiva)) {
        Serial.println(F("[SISTEMA] Sin playlist activa o archivo no encontrado."));
        
        // 1. Escaneamos la carpeta /playlists para ver qué hay
        cargarNombresPlaylists(); 
        
        if (listaPlaylists.size() > 0) {
            // 2. ¡Hay listas! Cogemos la primera que exista en la SD alfabéticamente
            snprintf(playlistActiva, sizeof(playlistActiva),
             "/playlists/%s.txt", listaPlaylists[0].c_str());
            Serial.print(F("[INFO] Auto-asignando primera lista encontrada: "));
            Serial.println(playlistActiva);
            
            // Guardamos esta lista en memoria para que arranque más rápido la próxima vez
            prefs.begin("retro-lite", false);
            prefs.putString("lastList", playlistActiva);
            prefs.end();
            
            // Mandamos a reproducir directamente
            interrumpirReproduccion = false;
            estadoActual = ESTADO_GIFS;
        } else {
            // 3. Error Crítico: No hay ni un solo archivo .txt en la carpeta
            Serial.println(F("[CRÍTICO] La carpeta /playlists está vacía."));
            estadoActual = ESTADO_MENU_PRINCIPAL;
            interrumpirReproduccion = true;
        }
    } else {
        // La lista guardada existe y está bien
        Serial.print(F("[SISTEMA] Cargando playlist: "));
        Serial.println(playlistActiva);
        interrumpirReproduccion = false;
        estadoActual = ESTADO_GIFS;
    }
}

void loop() {
    verificarTemporizador();
    gestionarBotonMenu();
    leerControlRemoto();
    chequearTimeoutMapeo();

    gestionarMDNS();
    gestionarReconexionWiFi();

    // Red que llega después del arranque: se inician servidor web y TCP una sola vez
    if (!rutasRegistradas && wifiDebeEstarActivo && WiFi.status() == WL_CONNECTED) {
        registrarRutasWeb();
        rutasRegistradas = true;
    }

    if (WiFi.status() == WL_CONNECTED) {
        server.handleClient();
    }

    // Si está dormido, no procesamos GIFs ni menús
    if (isSleeping) {
        delay(100); 
        return;
    }

    if (WiFi.status() == WL_CONNECTED) {
        if (arcadeEnable > 0) 
        verificarMarquesinaTCP();
        if (arcadeEnable == 3) 
        verificarReplayOSLite(); 
    }

    if (estadoActual == ESTADO_ARCADE) {
        if (marqueeEsGif) reproducirMarquesinaGIF_ReplayOS();
        else delay(50);
        return;  
    }

    if (estadoActual == ESTADO_TEXTO) {
    mostrarTextoScroll();
    delay(5);
    return;
    }

    if (estadoActual == ESTADO_CONFIG_APP) {
    delay(50);
    return;   // solo servimos peticiones HTTP, no tocamos GIFs/reloj
    }

    // Cambio reloj <-> GIFs pedido desde la PWA: se limpia la bandera de corte y se arranca el modo nuevo.
    if (cambioModoPendiente) {
        gifsDesdeTexto = 0;
        cambioModoPendiente = false;
        interrumpirReproduccion = false;
        gifsPlayed = 0;
    }

    // Decidimos qué dibujar en el panel
    if (estadoActual == ESTADO_GIFS) {

        if (saliendoAGifs) {
            // Reseteo total al volver a los GIFs
            gifsDesdeTexto = 0;
            gifCachePosition = 0; 
            gifsPlayed = 0;
            interrumpirReproduccion = false;        
            botonPresionado = false;
            confirmadoLargo = false;      
            confirmadoExtraLargo = false; 

            if (digitalRead(PIN_BOTON_MENU) == LOW) {
                bloqueoPostSalida = true;        
            } else {
                bloqueoPostSalida = false;
            }
            
            tiempoPresionado = millis();
            saliendoAGifs = false; 
            Serial.println(F("[SISTEMA] Regreso a GIFs: Banderas de botón reseteadas."));
        }

        if (modoVisual == 1) { 
            // --- MODO: SOLO RELOJ ---
            mostrarRelojLite(false);
            gestionarActualizacionClima(); // Se encarga del tiempo
            
        } else {
            // --- MODO GIFS ---
            // ¿Toca mostrar el reloj?
            if (clockEnable == 1 && autoClockInt > 0 && gifsPlayed >= autoClockInt) {
        
                // A. Mostrar el reloj en pantalla
                if (transitionEnable == 1) {
                    mostrarRelojLite(true); // Con transición de particulas 
                }else
                    mostrarRelojLite(false);// Sin transición de particulas
        
                // B. Gestionar la actualización de datos (Solo si toca por tiempo)
                gestionarActualizacionClima(); 

                // C. Reiniciamos contador para volver a los GIFs
                gifsPlayed = 0;

            } else if (textEnable && autoTextInt > 0 && textoScrollMsg.length() > 0 && gifsDesdeTexto >= autoTextInt) {
                // Toca mostrar el texto durante textDuration segundos
                mostrarTextoTemporal();
                gifsDesdeTexto = 0;

            } else {
                ejecutarModoGifLite();
            }
        }

    }else {
    // --- MODO MENÚ ---
    static EstadoSistema prevEstado    = ESTADO_GIFS;
    static int           prevCursorP   = -1;
    static int           prevCursorS   = -1;
    static int           prevPasoMapeo = -2;

    bool hayCambio = menuNeedsRedraw                       ||
                     (estadoActual    != prevEstado)       ||
                     (cursorPrincipal != prevCursorP)      ||
                     (cursorSubmenu   != prevCursorS)      ||
                     (pasoMapeo       != prevPasoMapeo);

    if (hayCambio) {
        menuNeedsRedraw = false;
        prevEstado    = estadoActual;
        prevCursorP   = cursorPrincipal;
        prevCursorS   = cursorSubmenu;
        prevPasoMapeo = pasoMapeo;
        dibujarMenuOSD();
    }
    delay(30);

    }
}

