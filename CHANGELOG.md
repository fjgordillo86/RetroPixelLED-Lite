## 📝 Changelog (Registro de Cambios)

### [v3.2.0] - 2026-12-26
**Retro Pixel LED Lite: "Memoria y WiFi"**

#### ✨ Añadido
* **Potencia del WiFi (`WIFI_TX_POWER`):** permite elegir la potencia de transmisión de la radio: `8` (8,5 dBm), `11`, `13`, `15`, `17` o `19` (19,5 dBm, el máximo). Por defecto `13`. Se cambia desde `config.ini`, el OSD (*Ajustes avanzados → WiFi TX*) y la PWA (sección *Hardware*), y se aplica al instante, sin reiniciar. Útil para bajar la potencia si el panel se reinicia al usar el WiFi, o subirla si la señal llega justa.
* **PWA 2.0.4:** nuevo campo *Potencia WiFi* en la sección Hardware de Ajustes.

#### 🐛 Corregido
* **Reserva de memoria DMA del panel:** el firmware pasaba a la librería de la matriz el ancho de todos los paneles encadenados (128 px con 2 paneles) en lugar del de un solo panel (64 px), y la librería lo volvía a multiplicar por el número de paneles. El DMA se dimensionaba para 256×32 en vez de 128×32. Con 2 paneles y el Double Buffer desactivado, la RAM libre al arrancar pasa de unos 70 KB a unos 100 KB y el mayor bloque contiguo de unos 37 KB a unos 65 KB. El dibujo en pantalla no cambia.

#### ⚙️ Mejoras / Cambios Internos
* **Ancho del panel:** `HUB75_I2S_CFG` recibe `PANEL_RES_X` (un panel) y el número de paneles encadenados. El origen de dibujo `offset` pasa a 0 y el ancho visible total se guarda en `panelW`, que sustituye a `offset` donde se usaba como ancho (línea separadora de los submenús, límite y centrado de GIFs, límite y centrado de texto).
* **`WIFI_TX_POWER`:** usa `WiFi.setTxPower` y se aplica al conectar, al reconectar, antes de la actualización del clima y al guardar desde la PWA. *Salir sin guardar* restaura el valor guardado. Un valor no válido vuelve a 13.
* **`GET/POST /config`:** nuevo campo `WIFI_TX_POWER`. El `POST` lo aplica sin reiniciar.
* **Menú OSD:** *Ajustes avanzados* pasa de 11 a 12 entradas (*WiFi TX* tras Driver).
* **Idiomas:** nueva clave opcional `SUBMENU_AVANZADO.wifitx`. Si falta, el menú usa su texto de respaldo.
* **`config.ini`:** nueva clave `WIFI_TX_POWER` con su comentario explicativo.

#### ⚠️ Nota de actualización
* **Desde la v3.1.4 o superior** puedes pasar a la v3.2.0 por OTA.
* Para ver la opción nueva en la PWA servida desde la SD, pulsa **ACTUALIZAR INTERFAZ** en 🔄. Para el texto nuevo del menú, pulsa **Descargar idiomas**.
* Si tu `config.ini` no tiene `WIFI_TX_POWER`, se usan 13 dBm. En las versiones anteriores no se ajustaba y se usaba el valor de fábrica del ESP32, normalmente el máximo (19,5 dBm). Si notas menos alcance tras actualizar, sube el valor.
* Si el panel se reinicia al usar el WiFi, prueba con un valor más bajo.

---

### [v3.1.9] - 2026-12-13
**Retro Pixel LED Lite: "Compatibilidad"**

#### ✨ Añadido
* **Ajustes para paneles problemáticos (`CLKPHASE` y `DRIVER`):** si un panel se ve en blanco, desplazado, con ruido o con fantasmas, ahora se puede probar la fase del reloj y el chip driver (`SHIFTREG`, `FM6124`, `FM6126A`, `ICN2038S`, `MBI5124`, `SM5266P` o `DP3246`) desde `config.ini`, el menú OSD (Ajustes avanzados) y la PWA (Hardware). Se aplican al reiniciar.
* **Velocidad de los GIFs (`GIF_DELAY_PCT`):** retardo entre fotogramas en %, donde `100` es la velocidad real y, a mayor valor, más lento (por defecto `150`). Se cambia desde `config.ini` (25–400), el OSD (*Ajustes avanzados → Delay GIF*) y la PWA (sección *GIF*), y se aplica al instante, sin reiniciar.
* **Explorador de archivos de la SD en la PWA:** botón 📁 para navegar por la tarjeta, descargar, subir (con porcentaje de progreso), borrar y crear carpetas por WiFi. Al subir un `config.ini`, el anterior se guarda como `config.ini.bak` y el panel se reinicia para aplicarlo. Viene **desactivado**: se activa con `EXPLORADOR_ENABLE=1` o en *Ajustes → Archivos*.
* **Texto entre los GIFs:** igual que el reloj, el texto puede salir cada *N* GIFs durante unos segundos (`AUTO_TEXT_INT` y `TEXT_DURATION`). Usa el último texto enviado desde la PWA, con su color, fuente, velocidad y efecto.
* **El texto se guarda en la memoria del panel:** el último texto y su estilo siguen ahí tras un reinicio.
* **Nuevo submenú OSD «Texto»:** reúne todas las opciones del texto: activar, cada cuántos GIFs, duración, color, paso, fuente, efecto y pausa.
* **Plataforma y librerías:** actualización a la plataforma ESP32 de Arduino **3.3.13** y a la última versión de las librerías.

#### ⚙️ Mejoras / Cambios Internos
* **`DRIVER`:** rellena a la vez `driver` y `line_decoder` de la librería de la matriz. `FM6124`, `FM6126A`, `ICN2038S` y `MBI5124` van al `driver`; `SM5266P` fija `line_decoder`; `DP3246` usa `driver DP3246` con `line_decoder TYPE595`. Por defecto, `CLKPHASE=0` y `SHIFTREG`, igual que antes.
* **`GET/POST /config`:** nuevos campos `CLKPHASE`, `DRIVER`, `GIF_DELAY_PCT`, `AUTO_TEXT_INT`, `TEXT_DURATION` y `EXPLORADOR_ENABLE`.
* **Explorador de archivos:** nueva pestaña `FileExplorer.ino` con las rutas `/fs/list`, `/fs/get`, `/fs/put`, `/fs/del` y `/fs/mkdir`. Listado paginado, rutas validadas, subida a un archivo temporal que se renombra al terminar (tope de 16 MB; 16 KB para `config.ini`). Con `EXPLORADOR_ENABLE=0` todas responden 403.
* **Texto intercalado:** contador propio de GIFs y `mostrarTextoTemporal()`, que reinicia el scroll o el efecto en cada aparición. Se interrumpe al abrir el menú, recibir un texto nuevo o dormir. Si coincide con el reloj, sale primero el reloj y después el texto.
* **Texto persistente:** el mensaje, el color, la velocidad, la fuente, el efecto y la pausa se guardan en `Preferences` (espacio `texto-lite`). Solo se escribe lo que cambia, y se carga al arrancar.
* **Menú OSD:** el menú principal pasa a 14 entradas (nueva entrada *Texto* tras Reloj); *Reproducción* queda con Modo, Aleatorio y Arcade; *Ajustes avanzados* pasa a 11 entradas (Delay GIF, ClkPhase y Driver).
* **Idiomas (ES, EN y FR):** nuevas claves `MENU.texto`, `SUBMENU_REPRODUCCION.gifdelay`, `SUBMENU_AVANZADO.clkphase`, `SUBMENU_AVANZADO.driver` y la sección `SUBMENU_TEXTO`.
* **PWA X.X.X.**

#### ⚠️ Nota de actualización
* **Desde la v3.1.4 o superior** puedes pasar a la v3.1.9 por OTA.
* Para ver el explorador y los ajustes nuevos con la PWA servida desde la SD, pulsa **ACTUALIZAR INTERFAZ** en 🔄. Para los textos nuevos del menú, pulsa **Descargar idiomas**.
* Si tu `config.ini` no tiene las claves nuevas, se usan los valores de siempre: `CLKPHASE=0`, `DRIVER=SHIFTREG`, `GIF_DELAY_PCT=150`, `AUTO_TEXT_INT=0` (el texto no se intercala), `TEXT_DURATION=10` y `EXPLORADOR_ENABLE=0`.
* ⚠️ Con el explorador activado, cualquier dispositivo de tu red local puede ver, subir y borrar archivos de la SD (incluido `config.ini`, con la contraseña WiFi). Actívalo solo en una red de confianza.
* Si un `DRIVER` o `CLKPHASE` incorrecto deja el panel en negro, saca la SD y edita `config.ini` con `CLKPHASE=0` y `DRIVER=SHIFTREG`.

---

### [v3.1.8] - 2026-12-08
**Retro Pixel LED Lite: "Efectos"**

#### ✨ Añadido
* **Efectos de entrada para el texto:** además de deslizar, el mensaje puede entrar con **Subir**, **Letra a letra**, **Fundido** o **Lluvia de letras**. Se queda fijo unos segundos (pausa de 1 a 15 s) y se repite hasta que llega otro texto o se pulsa Stop. Se elige desde la PWA, en `Home → Texto`.
* **Textos largos con efectos:** si el texto no cabe en el panel, se reparte por palabras en páginas y cada página hace su entrada, pausa y salida con el efecto elegido. Si una palabra sola es más ancha que el panel (o el texto supera las 24 páginas), se usa el deslizamiento de siempre.
* **Elegir qué relojes dinámicos salen:** en los modos **Aleatoria** y **Rotar** se marca o desmarca cada cara con un toque (la PWA muestra un contador de caras activas y no deja desmarcar la última). El panel solo usa las marcadas.
* **Nuevo reloj dinámico: Duck Hunt (8 bits).** Ya son **28 temas**.

#### ⚙️ Mejoras / Cambios Internos
* **`POST /texto`:** admite los campos opcionales `effect` (`scroll`, `rise`, `letters`, `fade`, `rain`) y `pause` (500–30000 ms). Sin ellos se mantiene el deslizamiento, así que Home Assistant y las versiones anteriores de la PWA siguen funcionando igual.
* **Animación sin parpadeo extra:** cada fotograma repinta la pantalla completa, válido con y sin `DOUBLE_BUFF`, y durante la pausa no se repinta nada.
* **Selección de caras:** máscara de bits `dynMask`, guardada como `DYN_MASK` en `config.ini`, expuesta en `GET /status` y `POST /control`, e incluida en la copia y restauración de ajustes. Máscara vacía o ausente = todas las caras.
* **Duck Hunt** se añade al final de `RD_CARAS`, así que los índices guardados de las caras anteriores no cambian.
* **PWA 2.0.2.**

#### ⚠️ Nota de actualización
* **Desde la v3.1.4 o superior** puedes pasar a la v3.1.8 por OTA.
* Para usar los efectos y la selección de caras con la PWA servida desde la SD, pulsa **ACTUALIZAR INTERFAZ** en 🔄 y recibirás la interfaz nueva.
* Si tu `config.ini` no tiene `DYN_MASK`, todas las caras participan en Aleatoria y Rotar, como hasta ahora.

---

### [v3.1.7] - 2026-11-14
**Retro Pixel LED Lite: "iOS"**

#### ✨ Añadido
* **PWA servida desde la SD:** el panel sirve la interfaz desde `/web/index.htm.gz` por HTTP (`http://retropixel.local/` o la IP). Al ser la misma dirección que la API no hay contenido mixto, así que **la PWA funciona en iPhone, iPad y Mac** (Safari bloquea las llamadas `http://` desde páginas `https://`).
* **Actualizar interfaz desde la PWA:** botón **ACTUALIZAR INTERFAZ** en 🔄. El panel reinicia, descarga la última interfaz desde GitHub a la SD y la página se recarga sola. Valida la descarga (tamaño y formato gzip) y, si algo falla, conserva la versión anterior.
* **Página de recuperación:** si la SD no tiene la interfaz, `http://IP/` muestra una página mínima con un botón para descargarla.

#### ⚙️ Mejoras / Cambios Internos
* **Dos formas de usar la PWA:** la de GitHub Pages (Android y PC, instalable y offline) y la de la SD (cualquier dispositivo, sin modo offline). Es el mismo `index.htm`: detecta de dónde se abre y se adapta (IP automática, rutas relativas).
* **Aviso de interfaz nueva:** `version.json` incluye `web`; la PWA lo compara con su versión y marca con el punto ámbar sobre 🔄 cuando hay una interfaz nueva.
* **Comprobación de conexión más ligera:** la PWA comprueba el panel con `GET /status` en lugar de pedir la página completa, para no leer la interfaz de la SD en cada comprobación.

#### ⚠️ Nota de actualización
* **Desde la v3.1.4 o superior** puedes pasar a la v3.1.7 por OTA. Para usar la PWA desde la SD, copia la carpeta `web` de *Contenido SD* a la raíz de la SD, o abre `http://IP/` y pulsa **Descargar interfaz** (necesita WiFi con salida a internet).
* La descarga de la interfaz usa el mismo nivel de confianza que el OTA y los idiomas (no valida el certificado de GitHub).
* Al actualizar desde versiones anteriores a la v3.1.4, sigue vigente la nota de la v3.1.6 (más abajo).

---

### [v3.1.6] - 2026-11-01
**Retro Pixel LED Lite: "Reloj"**

#### ✨ Añadido
* **Relojes dinámicos:** Temas animados con sprites propios dentro del firmware (`RelojDinamico.h`), seleccionables desde la PWA y menú OSD.

#### ⚙️ Mejoras / Cambios Internos
* **Selector de relojes (PWA):** Cuadrícula con miniaturas, filtros 8/16 bits y modos Aleatoria/Rotar.
* **Reloj con fondo:** BMP 128×32 en `/relojes/imagenes`, posición izquierda/centro/derecha, sin parpadeo.
* **Cambio instantáneo:** ahora se cambia de manera instantánea entre Modo Reloj y GIFs desde la PWA.

#### 🛡️ Fixes
* **Reinicio por cambiar ajustes en PWA:** Corrección del error que hacia que cualquier cambio de ajustes desde la PWA solicitara reiniciar el panel.
#### ⚠️ Nota de actualización
* **Al actualizar desde versiones anteriores a la v3.1.4:** desde esa versión se usa el esquema de particiones *Minimal SPIFFS* (1,9 MB para la app con OTA) y el firmware ya no cabe en el espacio antiguo. No se puede instalar por OTA: reinstálalo desde el instalador web. Se borran los datos guardados en la memoria interna (playlist activa, ajustes del temporizador); la configuración y los GIFs de la SD se conservan. Si ya tienes la v3.1.4 o superior, puedes pasar a la v3.1.6 por OTA.
---

### [v3.1.5] - 2026-10-17
**Retro Pixel LED Lite: "Conexiones"**

#### ✨ Añadido
* **Portal WiFi integrado:** conecta el panel a tu red desde el móvil, sin editar `config.ini`. Se abre desde `Menú OSD → WiFi → Añadir red`, o solo en el primer arranque si no hay red configurada. El panel muestra su red y una clave aleatoria, eliges tu WiFi de una lista y él mismo comprueba la conexión antes de guardarla. Textos en español, inglés y francés.
* **Acceso por nombre (mDNS):** el panel responde en `retropixel.local`, sin depender de la IP. La PWA recuerda la última IP y te ofrece volver a ella si el nombre no se resuelve en tu dispositivo.
* **Diagnóstico `/diag`:** consulta rápida del estado interno desde el navegador (`http://retropixel.local/diag`)
#### ⚙️ Mejoras / Cambios Internos
* **Aviso de actualización en la PWA:** un punto ámbar sobre el icono 🔄 te avisa cuando hay una versión nueva, con su número y las novedades.
* **Nueva página "Acerca de" en la PWA:** versiones de la PWA y del firmware, creador, licencia y **diagnóstico en vivo** del panel (memoria, último reinicio, WiFi, SD...), con botón para copiar el informe.
* **Diagnóstico `/diag`:** consulta rápida del estado interno desde el navegador (`http://retropixel.local/diag`).
#### 🛡️ Fixes
* **Contraseñas WiFi con `#`:** corregido un fallo de lectura de `config.ini` que cortaba el SSID o la contraseña a partir de un `#`.
#### ⚠️ Nota de actualización
* **Al actualizar desde versiones anteriores a la v3.1.4:** desde esa versión se usa el esquema de particiones *Minimal SPIFFS* (1,9 MB para la app con OTA) y el firmware ya no cabe en el espacio antiguo. No se puede instalar por OTA: reinstálalo desde el instalador web. Se borran los datos guardados en la memoria interna (playlist activa, ajustes del temporizador); la configuración y los GIFs de la SD se conservan. Si ya tienes la v3.1.4, puedes pasar a la v3.1.5 por OTA..
---

### [v3.1.4] - 2026-10-04
**Retro Pixel LED Lite: "Fluidez Total"**

#### ✨ Añadido
* **Soporte para RetroBat:** se reproduce automáticamente el GIF o la marquesina del juego que ejecutas en RetroBat.
* **Velocidad de lectura de la SD configurable:** nuevo parámetro `SD_SPEED` (4, 10, 20 o 25 MHz) que se puede cambiar desde la PWA (grupo Hardware), desde el menú OSD (Ajustes avanzados) y desde `config.ini`. Por defecto 10 MHz.
#### ⚙️ Mejoras / Cambios Internos
* **Arranque de la SD en dos fases:** la tarjeta se inicia primero a 4 MHz para poder leer `config.ini` y después se reinicia a la velocidad configurada. Si la tarjeta no responde, baja automáticamente a una velocidad inferior (25 → 20 → 10 → 4 MHz).
* **Espera entre frames más precisa:** el tiempo de decodificación y dibujo de cada frame ahora cuenta dentro del retardo del GIF en vez de sumarse a él, con una reproducción más fluida.
* **Nuevo esquema de particiones (Minimal SPIFFS):** 1,9 MB para la aplicación con OTA, frente a los 1,25 MB anteriores, para dar margen al crecimiento del firmware.
* **Nueva clave de idioma `sdspeed`:** añadida a la sección `SUBMENU_AVANZADO` de los archivos `.json` de idioma para la nueva opción del menú.
#### 🛡️ Fixes
* **Velocidad de reproducción de GIFs:** corregida la doble espera entre frames (la librería esperaba el retardo y el firmware lo esperaba de nuevo), que hacía que los GIFs se reprodujeran más lentos que su ritmo real.
#### ⚠️ Nota de actualización
* Al cambiar el esquema de particiones, esta versión **no se puede instalar por OTA** desde versiones anteriores: reinstálala desde el instalador web. Se borran los datos de la memoria interna (playlist activa y ajustes del temporizador); la configuración y los GIFs de la SD se conservan. Actualiza también los archivos de idioma `.json`.
---

### [v3.1.3] - 2026-09-19
**Retro Pixel LED Lite: "Arcade ReplayOS"**

#### ✨ Añadido
* **Preproducción de GIFs con ReplayOS:** Se reproduce el GIF del juego que ejecutas en ReplayOS.
* **Nuevos estilos de Reloj:** Se añaden nuevos estilos para el reloj.
* **Configuración de IR mediante PWA:** Se añade a la PWA la función de configurar los botones del mando IR.
---

### [v3.1.2] - 2026-09-01
**Retro Pixel LED Lite: "Total Control"**

#### ✨ Añadido
* **Selección de estilo de fuente en la PWA:** Se puede elegir entre los estilos Bold, SemiBold, Regular y Light.
* **Integración con Home Assistant:** Se integra con Home Asistant mediante integración REST.
---

### [v3.1.0] - 2026-08-02
**Retro Pixel LED Lite: "PWA Total Control"**

#### ✨ Añadido
* **Progressive Web App (PWA) de control remoto:** interfaz web instalable con control total del panel desde cualquier dispositivo de la red local:
  - **Página principal:** brillo en tiempo real y selector de modo GIF / Reloj / Texto, cada uno mostrando solo sus controles relevantes (playlist + aleatorio en GIF; estilo + color en Reloj; vista previa en vivo de la matriz + color + velocidad en Texto).
  - **Temporizador:** horario de encendido/apagado con override manual inmediato desde la propia app.
  - **Actualización:** OTA de firmware y descarga de archivos de idioma `.json` desde GitHub directamente a `/idiomas` de la SD, sin necesidad de extraerla.
  - **Ajustes:** edición remota de `config.ini` (WiFi, Hardware, Arcade, Texto Deslizante, Reloj, Clima, Idioma), con reinicio automático cuando el cambio lo requiere.
* **Modo Texto Scroll con soporte de fuente personalizada:** motor de texto en desplazamiento con fuente `GFXfont` propia (incluye caracteres polacos) y decodificador UTF-8 en tiempo real, activable desde la PWA con color y velocidad configurables.
* **Segundo modo de instalación para Batocera:** igual que Recalbox, ahora se puede elegir entre "Menús y Juegos" (reacciona también al navegar por sistemas) o "Solo Juegos" (marquesina fija/reloj en menús, cambia solo al lanzar partida).
* **Hooks de apagado/reinicio para Batocera:** nuevos scripts para los eventos `quit`, `shutdown` y `reboot` de EmulationStation, que avisan al panel para que abandone la marquesina al salir del sistema.
#### ⚙️ Mejoras / Cambios Internos
* **Refactorización de Rutas Web:** los más de 20 endpoints HTTP del servidor se han extraído de `setup()` a un archivo `WebRoutes.ino` independiente, organizados por función (estado, control en vivo, temporizador, config, playlists, OTA, idiomas, arcade, texto).
* **Control en vivo sin reinicio:** brillo, modo de reproducción, aleatorio, estilo y color del reloj ahora se aplican al instante desde la PWA y se persisten en `config.ini` sin necesidad de reiniciar el panel.
* **Animación de apagado renovada:** sustituida la carita dormida por una animación estilo apagado de tubo CRT, además de reducir a la mitad el tiempo bloqueante de la transición.
* **Calidad de imagen en herramientas de marquesinas:** dithering Floyd-Steinberg a RGB565 y renderizado en alta calidad, portado a los conversores de Logos y Batocera, para eliminar bandas de color en degradados al mostrarse en el panel.
* **Instalador de scripts Arcade reorganizado:** los scripts de Batocera y Recalbox ahora se distribuyen en subcarpetas `Batocera/` y `Recalbox/` en vez de mezclados en una sola carpeta.
#### 🛡️ Fixes
* **Ciclo de Ajuste de Brillo:** corregido el error de lógica en el bucle de brillo que impedía reiniciar al 5% al alcanzar el 100%.
* **Temporizador y servidor web:** corregido un fallo por el que el panel dejaba de atender peticiones HTTP mientras estaba dormido, impidiendo encenderlo de forma remota desde la PWA.
---

### [v3.0.5] - 2026-06-18

#### 🛡️ Fixes
* **Estabilidad del Efecto Rainbow:** Corregido el renderizado del efecto dinámico *Rainbow* (Arcoíris), el cual se veía afectado negativamente por la optimización anti-parpadeo del reloj cuando el *Double Buffer* estaba desactivado.
* **Refresco de Brillo en OSD:** Corregido el fallo visual en el menú OSD; ahora el porcentaje de brillo se actualiza dinámicamente en la pantalla en tiempo real mientras se ajusta con el mando o el botón.

---  

### [v3.0.4] - 2026-05-31
**Retro Pixel LED Lite: "Particles & System Stability"**

#### ✨ Añadido
- **Transición "Explosión de Partículas":** Nuevo efecto dinámico para el reloj al aparecer y desaparecer, mejorando la fluidez visual.
- **Selección de Color vía OSD:** Nueva opción en el menú para cambiar el color del reloj en tiempo real sin necesidad de editar archivos `.ini`.
- **Servidor FTP Integrado:** Protocolo de transferencia de archivos inalámbrico para gestionar playlists y configuraciones directamente en la SD.
- **Control Remoto IR:** Mapeado dinámico de funciones para navegar menús, ajustar brillo y controlar el panel a distancia.

#### ⚙️ Mejoras
- **Implementación de Single Buffer:** Refactorización de la lógica de dibujado para eliminar parpadeos en el reloj y menús.
- **Optimización de RAM:** Migración completa de objetos `String` a `char[]` y uso extensivo de `PSTR()` / `F()` para liberar el Heap y evitar fragmentación.
- **Sistema Anti-Panic:** Verificación de seguridad en `display->begin()` con fallback automático a Single Buffer ante casos de fragmentación de memoria tras usar WiFi.
- **Confirmación Segura (Long Press):** Implementación de detección de pulsación larga en el botón físico para evitar entradas accidentales en menús.
- **Configuración de Color Universal:** Procesado dinámico del parámetro `colorOrder` (RGB/RBG/GBR) desde `config.ini` para compatibilidad con cualquier panel HUB75.

#### 🛡️ Fixes
- **Estabilidad de Renderizado:** Eliminación de errores de asignación de memoria (*StoreProhibited*) en situaciones de alta carga de red.
- **Limpieza de Logs:** Mejora en el diagnóstico de inicialización del sistema para detectar fallos en la asignación del buffer de forma temprana.
  
---  

### [v2.1.4] - 2026-04-24
**Retro Pixel LED Lite: "Arcade Mastery & Binary Speed"**

#### ✨ Añadido
- **Modo Arcade (Integración Batocera):** Implementado receptor de eventos HTTP para sincronización automática de marquesinas con sistemas externos.
- **Motor de Búsqueda Binaria:** Algoritmo de alto rendimiento para localizar juegos en la SD en milisegundos, eliminando el lag en colecciones masivas.
- **Lógica de Cascada (Fallback):** Sistema de visualización inteligente: Juego > Logo de Sistema > Imagen Default.
- **Herramienta de Indexación (PowerShell):** Script interactivo para PC que automatiza el procesamiento de imágenes (BMP 24-bit) y la creación de índices `.txt`.

#### ⚙️ Mejoras
- **Gestión Dinámica de Buffer:** El sistema ahora conmuta automáticamente a **Single Buffer** cuando el modo Arcade está activo para maximizar la RAM disponible.
- **Optimización de Memoria SD:** Implementado cierre forzado de archivos tras la lectura de índices para evitar el agotamiento de manejadores de archivos (File Handles).
- **Feedback por Consola:** Serial Log detallado para diagnosticar la recepción de comandos IP y la existencia de archivos en la SD.

#### 🛡️ Fixes
- **Error de Terminador en Scripts:** Corregido fallo de sintaxis en el lanzador `.ps1` que impedía su ejecución en sistemas Windows con políticas restrictivas.
- **Limpieza de Nombres (Trim):** Los nombres de juegos y sistemas ahora ignoran espacios en blanco accidentales enviados por Batocera, evitando errores de "Archivo no encontrado".
- **Estabilidad de Cambio de Estado:** Corregido bug que impedía volver correctamente a la galería de GIFs tras recibir un comando de parada (STOP/OFF).

---

### [v2.1.0] - 2026-04-18
**Retro Pixel LED Lite: "Global Voice & Wireless Evolution"**

#### ✨ Añadido
- **Sistema Multidioma Dinámico:** Soporte para diccionarios externos en formato `.json` (ES, EN, FR...). Carga inteligente desde la SD para ahorrar RAM.
- **Actualización Inalámbrica (OTA):** Motor de descarga e instalación de firmware directamente desde el menú OSD vía GitHub.
- **Smart Menu Centering:** Algoritmo de centrado automático de texto que ajusta los menús basándose en el ancho de los caracteres de cada idioma.
- **Feedback Visual "Sleep":** Iconografía personalizada de Luna y Emoji 😴 diseñada píxel a píxel para el modo de ahorro de energía.

#### ⚙️ Mejoras
- **Gestión de RAM (Anti-Panic):** Implementada liberación forzada de memoria tras cerrar el menú OSD para prevenir reinicios accidentales.
- **Generación de Config.ini:** El sistema ahora autogenera los comentarios del archivo de configuración en el idioma seleccionado por el usuario.
- **UX de Idiomas:** Selector de idioma en tiempo real que aplica los cambios sin necesidad de reiniciar el panel manualmente.

#### 🛡️ Fixes
- **JSON Parser Stability:** Corregido error crítico que provocaba un *Kernel Panic* al intentar leer archivos de idioma con etiquetas demasiado largas.
- **OTA Secure Client:** Ajuste en el manejo de certificados para garantizar la conexión segura con los servidores de actualización.
- **Texto OSD:** Eliminación de duplicidad de símbolos ":" en las cadenas de texto del menú para mejorar la limpieza visual.

---

### [v2.0.5] - 2026-04-11
**Retro Pixel LED Lite: "Smart Energy, Dual Vision & Safety Core"**

#### ✨ Añadido
- **Modo Visual Dual:** Selector en el menú para alternar entre "Solo Reloj" (minimalista) o "Playlist de GIFs" (animado).
- **Temporizador Inteligente (Smart Timer):** Programación de encendido/apagado automático con soporte para cruce de medianoche (Over-midnight).
- **Manual Override (Prioridad de Usuario):** Función de pulsación extra larga (4s) para forzar el estado de energía, bloqueando el temporizador hasta el siguiente ciclo.
- **I2S Safety Shield:** Sistema de protección que limita dinámicamente la frecuencia a 16MHz al activar el Double Buffer para garantizar estabilidad total.

#### ⚙️ Mejoras
- **Navegación UI Inteligente:**
    - Pulsación rápida: Despertar panel / Navegar.
    - Pulsación larga: Retroceso rápido de valores (-5 min en Timer).
    - Pulsación continua: Aceleración de valores (+5 min en Timer).
- **Ultra-Responsive Loop:** Eliminación de código bloqueante; el botón ahora interrumpe cualquier animación o proceso de red al instante.
- **Ciclo de Reloj Optimizado:** Rango de aparición del reloj ajustado de [2...10] GIFs con saltos de +2 para una configuración más lógica y rápida.
- **Sanitización de API Weather:** Mejora en el manejo de URLs para ciudades con espacios o guiones, evitando fallos en la obtención de datos meteorológicos.
- **Menús Paginados:** Reestructuración del OSD en varias páginas para mejorar la visibilidad de los nuevos ajustes avanzados.
  
---
### [v2.0.0] - 2026-03-26
**Retro Pixel LED Lite: "OSD Menu, Night Mode & Smart RAM"**

#### ✨ Añadido
- **Menú OSD (On-Screen Display):** Interfaz nativa en el panel LED para configurar Playlists, Brillo, WiFi y Reloj con un solo botón físico.
- **Modo Noche Dinámico:** Integración con iconos de Luna y paletas de colores fríos automáticas basadas en la hora local y datos de OpenWeatherMap.
- **Plug & Play Automático:** El sistema ahora escanea y reproduce la primera playlist encontrada en `/playlists` si no hay ninguna seleccionada.
- **Persistencia en SD:** Guardado automático de todos los ajustes realizados desde el menú OSD directamente en el archivo `config.ini`.

#### ⚙️ Mejoras
- **Smart RAM Refresh:** Lógica de reinicio inteligente al actualizar clima/hora para evitar la fragmentación de memoria causada por el Double Buffer.
- **Gestión WiFi Stealth:** Desactivación radical del stack de red tras la sincronización para eliminar el lag y reducir la temperatura del ESP32.
- **Sincronización NTP Silenciosa:** Ajuste del reloj interno en cada ventana de actualización de clima para evitar desviaciones horarias.
- **Optimización de Playlists:** Transiciones instantáneas entre listas temáticas desde el menú sin necesidad de reiniciar el dispositivo.

---
### [v1.1.2] - 2026-03-19
**Retro Pixel LED Lite: "Double Buffering & Splash Screen y Branding"**

#### ✨ Añadido
- **Motor de Renderizado:** Se ha implementado la técnica de Double Buffering (Doble Buffer de Memoria) para una reproducción de contenido ultra fluida.
- **Logo RGB Dinámico:** Inicio con el logotipo "RETRO PIXEL LED lite" utilizando colores independientes para las siglas LED y marcos de contorno estilizados.
- **Identificación de Firmware:** Visualización directa de la versión del sistema (`v1.1.2`) en la pantalla de carga, facilitando el control de versiones y soporte.

#### ⚙️ Mejoras
* **Secuencialidad Crítica:** El sistema ahora gestiona la conexión WiFi, sincronización NTP y descarga del clima *antes* de inicializar el panel LED. 
* **Liberación de Recursos:** Una vez obtenidos los datos, el driver de WiFi se apaga por completo para ceder toda la memoria RAM al motor gráfico, evitando el error de inicialización `0x3001`.

---
### [v1.1.0] - 2026-03-03
**Retro Pixel LED Lite: "The Weather & Notification Update"**

#### ✨ Añadido
- **Barra de Notificaciones:** Implementación de una franja superior (Y=0 a Y=8) para información del sistema.
- **Mensaje Personalizado:** Nueva etiqueta `WEATHER_MSG` en `config.ini` para mostrar un texto fijo (ej: "Game Room") en la marquesina.
- **Soporte de OpenWeatherMap:** Integración con la API oficial para descargar datos meteorológicos en tiempo real.
- **Iconografía Bitmap:** Añadidos 6 iconos exclusivos de 8x8 píxeles (Sol, Nubes, Lluvia, Nieve, Tormenta, Niebla) optimizados para paneles LED.
- **Posicionamiento Dinámico:** Lógica de ajuste automático del Reloj (`startY=9`) cuando el clima está activo para evitar colisiones visuales.

#### ⚙️ Mejoras
- **Gestión de WiFi:** Optimización del "Stealth Mode". Ahora el WiFi también se despierta cíclicamente según `WEATHER_INT` para refrescar los datos y vuelve a apagarse.
- **Lectura de INI:** Añadida lógica de parseo para `CITY`, `API_KEY` y `WEATHER_MSG`.
- **Estética del Reloj:** El símbolo de grado (°C) ahora utiliza un dibujo vectorial de 2x2 píxeles para mayor nitidez.

#### 🛡️ Correcciones
- Corregido el parpadeo de la barra superior al integrar el dibujo dentro del buffer DMA del reloj.
- Ajustada la conversión de temperaturas para mostrar solo valores enteros, evitando que el texto se salga del panel.
