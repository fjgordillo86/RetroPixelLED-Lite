// ============================================================
// FileExplorer.ino
// Explorador de archivos de la SD para la PWA:
//   GET  /fs/list?path=/dir&offset=0   -> lista una carpeta (por paginas)
//   GET  /fs/get?path=/dir/archivo     -> descarga un archivo
//   POST /fs/put?path=/dir             -> sube uno o mas archivos (multipart)
//   POST /fs/del    {"path":"/x"}      -> borra un archivo o una carpeta vacia
//   POST /fs/mkdir  {"path":"/x"}      -> crea una carpeta
//
// ============================================================

#define EXPL_TMP          "/.subida.tmp"
#define EXPL_MAX_UPLOAD   (16UL * 1024UL * 1024UL)   // tope por archivo subido
#define EXPL_MAX_CONFIG   16384UL                    // tope para config.ini
#define EXPL_LISTA_MAX    50                         // elementos por pagina de listado

// ---------- Estado de la subida en curso ----------
static File          explUpFile;
static int           explUpCodigo  = 400;
static const char*   explUpMensaje = "Sin archivo";
static String        explUpDestino;
static size_t        explUpBytes   = 0;
static bool          explUpEsConfig = false;

// ---------- Validaciones ----------
// Ruta absoluta de la SD: empieza por "/", sin "..", sin "//", sin "\" ni caracteres de control
static bool explRutaValida(const String& p) {
    if (p.length() == 0 || p.length() > 120 || p[0] != '/') return false;
    if (p.indexOf("..") >= 0 || p.indexOf("//") >= 0 || p.indexOf('\\') >= 0) return false;
    for (size_t i = 0; i < p.length(); i++) if ((uint8_t)p[i] < 32) return false;
    return true;
}

// Nombre suelto de archivo (sin ruta)
static bool explNombreValido(const String& n) {
    if (n.length() == 0 || n.length() > 60 || n == "." || n == "..") return false;
    for (size_t i = 0; i < n.length(); i++) {
        char c = n[i];
        if ((uint8_t)c < 32 || c == '/' || c == '\\') return false;
    }
    return true;
}

static String explRutaLimpia(String p) {
    while (p.length() > 1 && p.endsWith("/")) p.remove(p.length() - 1);
    return p;
}

// Cabecera CORS + comprobacion de que el explorador esta activado
static bool explAutorizado() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    if (!explEnable) {
        server.send(403, "text/plain", "Explorador desactivado (EXPLORADOR_ENABLE=0)");
        return false;
    }
    return true;
}

static void explPreflight() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
    server.send(204);
}

// ---------- Subida ----------
static void explUpError(int codigo, const char* mensaje) {
    explUpCodigo  = codigo;
    explUpMensaje = mensaje;
    if (explUpFile) explUpFile.close();
    SD.remove(EXPL_TMP);
}

static void explManejarSubida() {
    HTTPUpload& up = server.upload();

    if (up.status == UPLOAD_FILE_START) {
        explUpCodigo = 0; explUpMensaje = ""; explUpBytes = 0; explUpEsConfig = false;
        if (explUpFile) explUpFile.close();

        if (!explEnable) { explUpError(403, "Explorador desactivado"); return; }

        // La carpeta destino viaja en la URL (?path=), que ya esta leida cuando empieza la subida
        String dir    = explRutaLimpia(server.hasArg("path") ? server.arg("path") : "/");
        String nombre = up.filename;
        if (!explRutaValida(dir) || !explNombreValido(nombre)) { explUpError(400, "Ruta o nombre no validos"); return; }

        File d = SD.open(dir);
        bool esDir = d && d.isDirectory();
        if (d) d.close();
        if (!esDir) { explUpError(404, "La carpeta no existe"); return; }

        explUpDestino = (dir == "/") ? ("/" + nombre) : (dir + "/" + nombre);
        if (explUpDestino.length() > 120) { explUpError(400, "Ruta demasiado larga"); return; }
        explUpEsConfig = explUpDestino.equalsIgnoreCase(CONFIG_FILE);

        SD.remove(EXPL_TMP);
        explUpFile = SD.open(EXPL_TMP, FILE_WRITE);
        if (!explUpFile) { explUpError(500, "No se pudo escribir en la SD"); return; }

    } else if (up.status == UPLOAD_FILE_WRITE) {
        if (explUpCodigo != 0 || !explUpFile) return;
        explUpBytes += up.currentSize;
        size_t tope = explUpEsConfig ? EXPL_MAX_CONFIG : EXPL_MAX_UPLOAD;
        if (explUpBytes > tope) { explUpError(413, "Archivo demasiado grande"); return; }
        if (explUpFile.write(up.buf, up.currentSize) != up.currentSize) {
            explUpError(500, "Error de escritura en la SD (tarjeta llena?)");
        }

    } else if (up.status == UPLOAD_FILE_END) {
        if (explUpCodigo != 0 || !explUpFile) return;
        explUpFile.close();

        String bak = String(CONFIG_FILE) + ".bak";
        if (explUpEsConfig) {
            // Copia de seguridad del config.ini anterior
            SD.remove(bak.c_str());
            if (SD.exists(CONFIG_FILE)) SD.rename(CONFIG_FILE, bak.c_str());
        } else {
            SD.remove(explUpDestino.c_str());
        }

        if (!SD.rename(EXPL_TMP, explUpDestino.c_str())) {
            if (explUpEsConfig && SD.exists(bak.c_str())) SD.rename(bak.c_str(), CONFIG_FILE);   // restaura el anterior
            explUpError(500, "No se pudo guardar el archivo");
            return;
        }
        Serial.printf(PSTR("[FS] Subido %s (%u bytes)\n"), explUpDestino.c_str(), (unsigned)explUpBytes);

    } else if (up.status == UPLOAD_FILE_ABORTED) {
        explUpError(400, "Subida cancelada");
    }
}

// ---------- Rutas ----------
void registrarRutasFS() {
    server.on("/fs/list",  HTTP_OPTIONS, explPreflight);
    server.on("/fs/get",   HTTP_OPTIONS, explPreflight);
    server.on("/fs/put",   HTTP_OPTIONS, explPreflight);
    server.on("/fs/del",   HTTP_OPTIONS, explPreflight);
    server.on("/fs/mkdir", HTTP_OPTIONS, explPreflight);

    // Listado paginado. Respuesta: {"path","items":[{"n","d","s"}],"more":bool,"next":int}
    server.on("/fs/list", HTTP_GET, [&]() {
        if (!explAutorizado()) return;
        server.sendHeader("Cache-Control", "no-store");

        String ruta = explRutaLimpia(server.hasArg("path") ? server.arg("path") : "/");
        int offset  = server.arg("offset").toInt();
        if (offset < 0) offset = 0;
        if (!explRutaValida(ruta)) { server.send(400, "text/plain", "Ruta no valida"); return; }

        File dir = SD.open(ruta);
        if (!dir || !dir.isDirectory()) {
            if (dir) dir.close();
            server.send(404, "text/plain", "Carpeta no encontrada");
            return;
        }

        DynamicJsonDocument doc(EXPL_LISTA_MAX * 160 + 512);
        if (doc.capacity() == 0) { dir.close(); server.send(500, "text/plain", "Sin memoria"); return; }
        doc["path"] = ruta;
        JsonArray items = doc.createNestedArray("items");

        int  idx = 0;
        bool mas = false;
        for (File f = dir.openNextFile(); f; f = dir.openNextFile()) {
            if (idx >= offset) {
                if ((int)items.size() >= EXPL_LISTA_MAX) { mas = true; f.close(); break; }
                JsonObject o = items.createNestedObject();
                o["n"] = String(f.name());            // String: ArduinoJson copia el texto antes de cerrar f
                o["d"] = f.isDirectory() ? 1 : 0;
                o["s"] = f.isDirectory() ? 0 : (uint32_t)f.size();
            }
            idx++;
            f.close();
        }
        dir.close();

        doc["more"] = mas;
        doc["next"] = offset + (int)items.size();

        String salida;
        serializeJson(doc, salida);
        server.send(200, "application/json", salida);
    });

    // Descarga
    server.on("/fs/get", HTTP_GET, [&]() {
        if (!explAutorizado()) return;

        String ruta = explRutaLimpia(server.arg("path"));
        if (!explRutaValida(ruta) || ruta == "/") { server.send(400, "text/plain", "Ruta no valida"); return; }

        File f = SD.open(ruta, FILE_READ);
        if (!f || f.isDirectory()) {
            if (f) f.close();
            server.send(404, "text/plain", "Archivo no encontrado");
            return;
        }

        String nombre = ruta.substring(ruta.lastIndexOf('/') + 1);
        nombre.replace("\"", "");
        server.sendHeader("Content-Disposition", "attachment; filename=\"" + nombre + "\"");
        server.sendHeader("Cache-Control", "no-store");
        server.streamFile(f, "application/octet-stream");
        f.close();
    });

    // Subida: la respuesta se envia cuando ya se ha recibido el archivo (el trabajo lo hace explManejarSubida)
    server.on("/fs/put", HTTP_POST, [&]() {
        server.sendHeader("Access-Control-Allow-Origin", "*");
        bool reiniciar = false;
        if (explUpCodigo == 0) {
            reiniciar = explUpEsConfig;               // se ha sustituido config.ini: hay que reiniciar para aplicarlo
            server.send(200, "text/plain", reiniciar ? "OK-REINICIO" : "OK");
        } else {
            server.send(explUpCodigo, "text/plain", explUpMensaje);
        }
        explUpCodigo = 400; explUpMensaje = "Sin archivo"; explUpEsConfig = false;   // estado inicial para la siguiente peticion
        if (reiniciar) { delay(500); ESP.restart(); }
    }, explManejarSubida);

    // Borrado de un archivo o de una carpeta vacia
    server.on("/fs/del", HTTP_POST, [&]() {
        if (!explAutorizado()) return;

        StaticJsonDocument<256> doc;
        if (deserializeJson(doc, server.arg("plain"))) { server.send(400, "text/plain", "JSON invalido"); return; }

        String ruta = explRutaLimpia(String((const char*)(doc["path"] | "")));
        if (!explRutaValida(ruta) || ruta == "/") { server.send(400, "text/plain", "Ruta no valida"); return; }

        File f = SD.open(ruta);
        if (!f) { server.send(404, "text/plain", "No encontrado"); return; }
        bool esDir = f.isDirectory();
        f.close();

        bool ok = esDir ? SD.rmdir(ruta.c_str()) : SD.remove(ruta.c_str());
        if (!ok) {
            server.send(esDir ? 409 : 500, "text/plain", esDir ? "La carpeta no esta vacia" : "No se pudo borrar");
            return;
        }
        Serial.printf(PSTR("[FS] Borrado %s\n"), ruta.c_str());
        server.send(200, "text/plain", "OK");
    });

    // Nueva carpeta
    server.on("/fs/mkdir", HTTP_POST, [&]() {
        if (!explAutorizado()) return;

        StaticJsonDocument<256> doc;
        if (deserializeJson(doc, server.arg("plain"))) { server.send(400, "text/plain", "JSON invalido"); return; }

        String ruta = explRutaLimpia(String((const char*)(doc["path"] | "")));
        if (!explRutaValida(ruta) || ruta == "/") { server.send(400, "text/plain", "Ruta no valida"); return; }
        if (SD.exists(ruta.c_str())) { server.send(409, "text/plain", "Ya existe"); return; }
        if (!SD.mkdir(ruta.c_str())) { server.send(500, "text/plain", "No se pudo crear"); return; }

        Serial.printf(PSTR("[FS] Carpeta creada %s\n"), ruta.c_str());
        server.send(200, "text/plain", "OK");
    });
}
