## 📝 Changelog

### [v3.2.0] - 2026-12-26
**Retro Pixel LED Lite: "Memory and WiFi"**

#### ✨ Added
* **WiFi power (`WIFI_TX_POWER`):** lets you choose the radio's transmit power: `8` (8.5 dBm), `11`, `13`, `15`, `17` or `19` (19.5 dBm, the maximum). Default: `13`. Change it from `config.ini`, the OSD (*Advanced settings → WiFi TX*) and the PWA (*Hardware* section); it applies instantly, with no restart. Useful to lower the power if the panel reboots when using WiFi, or to raise it if the signal is borderline.
* **PWA 2.0.4:** new *WiFi power* field in the Hardware section of Settings.

#### 🐛 Fixed
* **Panel DMA memory allocation:** the firmware passed the matrix library the width of all the chained panels (128 px with 2 panels) instead of the width of a single panel (64 px), and the library multiplied it again by the number of panels. The DMA was sized for 256×32 instead of 128×32. With 2 panels and Double Buffer off, free RAM at boot goes from about 70 KB to about 100 KB and the largest contiguous block from about 37 KB to about 65 KB. What is drawn on screen does not change.

#### ⚙️ Improvements / Internal Changes
* **Panel width:** `HUB75_I2S_CFG` receives `PANEL_RES_X` (one panel) and the number of chained panels. The drawing origin `offset` becomes 0 and the total visible width is stored in `panelW`, which replaces `offset` wherever it was used as a width (submenu separator line, GIF width limit and centering, text width limit and centering).
* **`WIFI_TX_POWER`:** uses `WiFi.setTxPower` and is applied on connect, on reconnect, before the weather update and when saving from the PWA. *Exit without saving* restores the saved value. An invalid value falls back to 13.
* **`GET/POST /config`:** new `WIFI_TX_POWER` field. `POST` applies it without a restart.
* **OSD menu:** *Advanced settings* goes from 11 to 12 entries (*WiFi TX* after Driver).
* **Languages:** new optional key `SUBMENU_AVANZADO.wifitx`. If it is missing, the menu uses its fallback text.
* **`config.ini`:** new `WIFI_TX_POWER` key with an explanatory comment.

#### ⚠️ Update note
* **From v3.1.4 or later** you can move to v3.2.0 over OTA.
* To see the new option in the PWA when it is served from the SD card, tap **UPDATE INTERFACE** on 🔄. For the new menu text, tap **Download languages**.
* If your `config.ini` has no `WIFI_TX_POWER`, 13 dBm is used. Earlier versions did not set it and used the ESP32 factory value, normally the maximum (19.5 dBm). If you notice less range after updating, raise the value.
* If the panel reboots when using WiFi, try a lower value.

---

### [v3.1.9] - 2026-12-13
**Retro Pixel LED Lite: "Compatibility"**

#### ✨ Added
* **Settings for problematic panels (`CLKPHASE` and `DRIVER`):** if a panel shows a blank, shifted, noisy, or ghosted image, you can now try the clock phase and the driver chip (`SHIFTREG`, `FM6124`, `FM6126A`, `ICN2038S`, `MBI5124`, `SM5266P`, or `DP3246`) from `config.ini`, the OSD menu (Advanced Settings), and the PWA (Hardware). They take effect after a reboot.
* **GIF speed (`GIF_DELAY_PCT`):** frame delay in %, where `100` is the real speed and, the higher the value, the slower it plays (default `150`). Change it from `config.ini` (25–400), the OSD (*Advanced Settings → Delay GIF*), and the PWA (*GIF* section); it takes effect instantly, with no reboot.
* **SD card file explorer in the PWA:** 📁 button to browse the card, download, upload (with a progress percentage), delete, and create folders over WiFi. When you upload a `config.ini`, the previous one is saved as `config.ini.bak` and the panel reboots to apply it. It ships **disabled**: enable it with `EXPLORADOR_ENABLE=1` or in *Settings → Files*.
* **Text between GIFs:** like the clock, the text can appear every *N* GIFs for a few seconds (`AUTO_TEXT_INT` and `TEXT_DURATION`). It uses the last text sent from the PWA, with its color, font, speed, and effect.
* **The text is stored in the panel's memory:** the last text and its style are still there after a reboot.
* **New "Text" OSD submenu:** gathers all the text options: enable, every how many GIFs, duration, color, step, font, effect, and pause.
* **Platform and libraries:** updated to the Arduino ESP32 platform **3.3.13** and to the latest version of the libraries.

#### ⚙️ Improvements / Internal Changes
* **`DRIVER`:** fills both `driver` and `line_decoder` of the matrix library. `FM6124`, `FM6126A`, `ICN2038S`, and `MBI5124` go to `driver`; `SM5266P` sets `line_decoder`; `DP3246` uses `driver DP3246` with `line_decoder TYPE595`. By default, `CLKPHASE=0` and `SHIFTREG`, as before.
* **`GET/POST /config`:** new fields `CLKPHASE`, `DRIVER`, `GIF_DELAY_PCT`, `AUTO_TEXT_INT`, `TEXT_DURATION`, and `EXPLORADOR_ENABLE`.
* **File explorer:** new `FileExplorer.ino` tab with the `/fs/list`, `/fs/get`, `/fs/put`, `/fs/del`, and `/fs/mkdir` routes. Paged listing, validated paths, upload to a temporary file that is renamed when finished (16 MB limit; 16 KB for `config.ini`). With `EXPLORADOR_ENABLE=0`, all of them return 403.
* **Interleaved text:** its own GIF counter and `mostrarTextoTemporal()`, which restarts the scroll or effect on every appearance. It is interrupted when the menu is opened, a new text arrives, or the panel goes to sleep. If it coincides with the clock, the clock goes first and the text follows.
* **Persistent text:** the message, color, speed, font, effect, and pause are saved in `Preferences` (`texto-lite` namespace). Only what changes is written, and it is loaded at boot.
* **OSD menu:** the main menu grows to 14 entries (new *Text* entry after Clock); *Playback* is left with Mode, Random, and Arcade; *Advanced Settings* grows to 11 entries (Delay GIF, ClkPhase, and Driver).
* **Languages (ES, EN, and FR):** new keys `MENU.texto`, `SUBMENU_REPRODUCCION.gifdelay`, `SUBMENU_AVANZADO.clkphase`, `SUBMENU_AVANZADO.driver`, and the `SUBMENU_TEXTO` section.
* **PWA X.X.X.**

#### ⚠️ Update Note
* **From v3.1.4 or later** you can upgrade to v3.1.9 via OTA.
* To see the explorer and the new settings with the PWA served from the SD card, press **UPDATE INTERFACE** under 🔄. To get the new menu texts, use **Download languages**.
* If your `config.ini` does not have the new keys, the usual values are used: `CLKPHASE=0`, `DRIVER=SHIFTREG`, `GIF_DELAY_PCT=150`, `AUTO_TEXT_INT=0` (text is not interleaved), `TEXT_DURATION=10`, and `EXPLORADOR_ENABLE=0`.
* ⚠️ With the explorer enabled, any device on your local network can view, upload, and delete files on the SD card (including `config.ini`, which contains the WiFi password). Enable it only on a trusted network.
* If an incorrect `DRIVER` or `CLKPHASE` leaves the panel black, remove the SD card and edit `config.ini` with `CLKPHASE=0` and `DRIVER=SHIFTREG`.

---

### [v3.1.8] - 2026-12-08
**Retro Pixel LED Lite: "Effects"**

#### ✨ Added
- **Text entrance effects:** In addition to scrolling, messages can now enter with **Rise**, **Letter by letter**, **Fade**, or **Letter rain**. The text stays static for a few seconds (1 to 15 s pause) and loops until a new message arrives or Stop is pressed. Selectable from the PWA under `Home → Text`.
- **Long texts with effects:** If the text does not fit on the panel, it is split by words into pages, and each page performs its entrance, pause, and exit using the selected effect. If a single word is wider than the panel (or the text exceeds 24 pages), it falls back to standard scrolling.
- **Choose which dynamic clocks appear:** In **Random** and **Rotate** modes, you can check or uncheck each watch face with a tap (the PWA displays an active face counter and prevents unchecking the last remaining one). The panel only uses the selected faces.
- **New dynamic clock: Duck Hunt (8-bit).** Now featuring **28 themes**.

#### ⚙️ Improvements / Internal Changes
- **`POST /texto`:** Supports optional `effect` (`scroll`, `rise`, `letters`, `fade`, `rain`) and `pause` (500–30000 ms) fields. Without them, standard scrolling is preserved, ensuring Home Assistant and older PWA versions continue to work seamlessly.
- **Flicker-free animation:** Each frame repaints the full screen—working both with and without `DOUBLE_BUFF`—and nothing is repainted during the pause.
- **Face selection:** `dynMask` bitmask saved as `DYN_MASK` in `config.ini`, exposed in `GET /status` and `POST /control`, and included in settings backup and restore. Empty or missing mask = all faces enabled.
- **Duck Hunt** is appended to the end of `RD_CARAS`, so saved indices for previous faces remain unchanged.
- **PWA 2.0.2.**

#### ⚠️ Upgrade Note
- **From v3.1.4 or higher**, you can upgrade to v3.1.8 via OTA.
- To use the new effects and face selection with the SD-hosted PWA, tap **UPDATE INTERFACE** under 🔄 to get the updated UI.
- If your `config.ini` does not contain `DYN_MASK`, all faces are included in Random and Rotate modes, just as before.

---

- ### [v3.1.7] - 2026-11-14
**Retro Pixel LED Lite: "iOS"**

#### ✨ Added
* **PWA served from the SD card:** the panel serves the interface from `/web/index.htm.gz` via HTTP (`http://retropixel.local/` or the IP address). Since it's the same origin as the API, there is no mixed content, so **the PWA works on iPhone, iPad, and Mac** (Safari blocks `http://` requests from `https://` pages).
* **Update interface from the PWA:** **UPDATE INTERFACE** button under 🔄. The panel reboots, downloads the latest interface from GitHub to the SD card, and the page reloads automatically. It validates the download (size and gzip format) and, if anything fails, keeps the previous version.
* **Recovery page:** if the SD card lacks the interface, `http://IP/` displays a minimal page with a button to download it.

#### ⚙️ Improvements / Internal Changes
* **Two ways to use the PWA:** the GitHub Pages version (Android and PC, installable and offline) and the SD card version (any device, no offline mode). It is the same `index.htm`: it detects where it is opened from and adapts accordingly (automatic IP, relative paths).
* **New interface notification:** `version.json` includes `web`; the PWA compares it with its own version and shows an amber dot over 🔄 when a new interface is available.
* **Lighter connection check:** the PWA checks the panel with `GET /status` instead of requesting the full page, avoiding reading the interface from the SD on every check.

#### ⚠️ Update Note
* **From v3.1.4 or higher** you can upgrade to v3.1.7 via OTA. To use the PWA from the SD card, copy the `web` folder from *Contenido SD* to the root of the SD card, or open `http://IP/` and click **Download interface** (requires Wi-Fi with internet access).
* The interface download uses the same trust level as OTA and languages (does not validate the GitHub certificate).
* When upgrading from versions prior to v3.1.4, the note from v3.1.6 (below) still applies.

---

### [v3.1.6] - 2026-11-01
**Retro Pixel LED Lite: "Clock"**

#### ✨ Added
- **Dynamic clocks:** Animated themes with custom sprites built into the firmware (`RelojDinamico.h`), selectable from the PWA and OSD menu.

#### ⚙️ Improvements / Internal Changes
- **Clock selector (PWA):** Grid layout with thumbnails, 8/16-bit filters, and Random/Rotate modes.
- **Clock with background:** 128×32 BMP in `/relojes/imagenes`, left/center/right alignment, flicker-free.
- **Instant switch:** instant switching between Clock Mode and GIFs from the PWA.

#### 🛡️ Fixes
- **Reboot caused by PWA settings changes:** Fixed a bug that caused any settings change from the PWA to trigger a panel reboot.

#### ⚠️ Update Note
- **When upgrading from versions prior to v3.1.4:** starting from that version, the *Minimal SPIFFS* partition scheme is used (1.9 MB for the app with OTA) and the firmware no longer fits in the old space. It cannot be installed via OTA: please reinstall it from the web installer. Data saved in internal memory (active playlist, timer settings) will be erased; settings and GIFs on the SD card are preserved. If you already have v3.1.4 or higher, you can upgrade to v3.1.6 via OTA.
---

### [v3.1.5] - 2026-10-17
**Retro Pixel LED Lite: "Connections"**

#### ✨ Added
- **Built-in WiFi Portal:** Connect the panel to your network directly from your mobile phone, without editing `config.ini`. Opens from `OSD Menu → WiFi → Add network`, or automatically on first boot if no network is configured. The panel displays its network SSID and a random password; select your WiFi from a list, and it will verify the connection before saving. Texts available in Spanish, English, and French.
- **Access by Name (mDNS):** The panel responds at `retropixel.local`, without depending on an IP address. The PWA remembers the last known IP and prompts you to use it if the name cannot be resolved on your device.
- **`/diag` Diagnostics:** Quick view of the internal system state directly from your browser (`http://retropixel.local/diag`).

#### ⚙️ Improvements / Internal Changes
- **Update Notification in PWA:** An amber badge over the 🔄 icon notifies you when a new version is available, displaying its version number and changelog.
- **New "About" Page in PWA:** Shows PWA and firmware versions, creator credits, license, and **live diagnostics** of the panel (free memory, last reboot reason, WiFi signal, SD card status...), with a one-click button to copy the report.
- **`/diag` Diagnostics:** Quick status check of the internal system state directly from your browser (`http://retropixel.local/diag`).

#### 🛡️ Fixes
- **WiFi Passwords containing `#`:** Fixed a parsing issue in `config.ini` that truncated the SSID or password at a `#` character.

#### ⚠️ Update Notice
- **Upgrading from versions prior to v3.1.4:** Starting from v3.1.4, the *Minimal SPIFFS* partition scheme (1.9 MB application space with OTA support) is used, and the firmware no longer fits in the old partition layout. Installation via OTA is not possible: please reinstall using the Web Installer. Data stored in internal flash memory (active playlist, timer settings) will be reset; SD card configuration files and GIFs will remain intact. If you are already running v3.1.4, you can upgrade directly to v3.1.5 via OTA.

---
### [v3.1.4] - 2026-10-04
**Retro Pixel LED Lite: "Total Smoothness"**

#### ✨ Added
* **RetroBat Support:** automatically plays the GIF or retro marquee of the game you run in RetroBat.
* **Configurable SD Read Speed:** new `SD_SPEED` parameter (4, 10, 20, or 25 MHz) editable from the PWA (Hardware group), the OSD menu (Advanced Settings), and `config.ini`. Defaults to 10 MHz.
#### ⚙️ Improvements / Internal Changes
* **Two-Stage SD Boot:** the card first initializes at 4 MHz to read `config.ini` and then restarts at the configured speed. If the card fails to respond, it automatically falls back to a lower speed (25 → 20 → 10 → 4 MHz).
* **More Precise Inter-Frame Delay:** decoding and drawing time for each frame is now included within the GIF delay instead of being added to it, resulting in smoother playback.
* **New Partition Scheme (Minimal SPIFFS):** 1.9 MB for the app with OTA, compared to the previous 1.25 MB, giving more headroom for firmware growth.
* **New Language Key `sdspeed`:** added to the `SUBMENU_AVANZADO` section of language `.json` files for the new menu option.
#### 🛡️ Fixes
* **GIF Playback Speed:** fixed double frame delay (the library waited for the delay and the firmware waited for it again), which caused GIFs to play slower than their real-time rate.
#### ⚠️ Update Note
* Due to the partition scheme change, this version **cannot be updated via OTA** from previous versions: reinstall it using the web installer. Saved data in internal memory (active playlist and timer settings) will be wiped; settings and GIFs stored on the SD card are preserved. Also remember to update the `.json` language files.
---

### [v3.1.3] - 2026-09-19
**Retro Pixel LED Lite: "Arcade ReplayOS"**

#### ✨ Added
* **GIF Playback with ReplayOS:** plays the GIF of the game you run in ReplayOS.
* **New Clock Styles:** added new styles for the clock.
* **IR Configuration via PWA:** added the ability to configure IR remote control buttons to the PWA.
---

### [v3.1.2] - 2026-09-01
**Retro Pixel LED Lite: "Total Control"**

#### ✨ Added
* **Font Style Selection in PWA:** choose between Bold, SemiBold, Regular, and Light styles.
* **Home Assistant Integration:** integrated with Home Assistant via REST API.
---

### [v3.1.0] - 2026-08-02
**Retro Pixel LED Lite: "PWA Total Control"**

#### ✨ Added
* **Remote Control Progressive Web App (PWA):** installable web interface providing complete control of the panel from any device on the local network:
  - **Main Page:** real-time brightness and mode selector for GIF / Clock / Text, each displaying only relevant controls (playlist + random in GIF mode; style + color in Clock mode; live matrix preview + color + speed in Text mode).
  - **Timer:** power on/off schedule with immediate manual override from the app itself.
  - **Updater:** firmware OTA and language `.json` files downloader directly from GitHub into the SD card's `/idiomas` directory, without needing to remove the card.
  - **Settings:** remote editing of `config.ini` (WiFi, Hardware, Arcade, Scrolling Text, Clock, Weather, Language), with automatic reboot when required by changes.
* **Scrolling Text Mode with Custom Font Support:** scrolling text engine featuring a custom `GFXfont` (includes Polish characters) and a real-time UTF-8 decoder, togglable from the PWA with configurable color and speed.
* **Second Installation Mode for Batocera:** similar to Recalbox, you can now choose between "Menus and Games" (also reacts when browsing systems) or "Games Only" (fixed marquee/clock in menus, changes only upon launching a game).
* **Shutdown/Reboot Hooks for Batocera:** new scripts for EmulationStation's `quit`, `shutdown`, and `reboot` events, notifying the panel to exit the marquee upon exiting the system.
#### ⚙️ Improvements / Internal Changes
* **Web Routes Refactoring:** over 20 HTTP server endpoints extracted from `setup()` into a dedicated `WebRoutes.ino` file, organized by function (status, live control, timer, config, playlists, OTA, languages, arcade, text).
* **Rebootless Live Control:** brightness, playback mode, random toggle, clock style, and color are now instantly applied from the PWA and saved to `config.ini` without requiring a panel reboot.
* **Revamped Power-Off Animation:** replaced the sleeping face with a CRT screen power-off style animation, while halving the transition's blocking time.
* **Image Quality in Marquee Tools:** Floyd-Steinberg dithering to RGB565 and high-quality rendering ported to Logos and Batocera converters to eliminate color banding in gradients when displayed on the panel.
* **Reorganized Arcade Scripts Installer:** Batocera and Recalbox scripts are now distributed in separate `Batocera/` and `Recalbox/` subfolders instead of being mixed in a single folder.
#### 🛡️ Fixes
* **Brightness Adjustment Cycle:** fixed logic bug in the brightness loop that prevented resetting to 5% after reaching 100%.
* **Timer and Web Server:** fixed an issue where the panel stopped responding to HTTP requests while sleeping, preventing remote power-on from the PWA.
---

### [v3.0.5] - 2026-06-18

#### 🛡️ Fixes
* **Rainbow Effect Stability:** fixed rendering of the dynamic *Rainbow* effect, which was negatively affected by clock anti-flicker optimization when *Double Buffer* was disabled.
* **OSD Brightness Refresh:** fixed visual glitch in the OSD menu; brightness percentage now updates dynamically on-screen in real time while adjusting via remote or button.

---  

### [v3.0.4] - 2026-05-31
**Retro Pixel LED Lite: "Particles & System Stability"**

#### ✨ Added
- **"Particle Explosion" Transition:** new dynamic effect for the clock appearing and disappearing, improving visual smoothness.
- **Color Selection via OSD:** new menu option to change clock color in real time without editing `.ini` files.
- **Built-in FTP Server:** wireless file transfer protocol to manage playlists and configurations directly on the SD card.
- **IR Remote Control:** dynamic function mapping to navigate menus, adjust brightness, and control the panel remotely.

#### ⚙️ Improvements
- **Single Buffer Implementation:** refactored drawing logic to eliminate flickering in the clock and menus.
- **RAM Optimization:** full migration from `String` objects to `char[]` and extensive use of `PSTR()` / `F()` to free Heap memory and prevent fragmentation.
- **Anti-Panic System:** safety check in `display->begin()` with automatic fallback to Single Buffer in case of memory fragmentation after using WiFi.
- **Safe Confirmation (Long Press):** implemented long press detection on the physical button to prevent accidental menu entries.
- **Universal Color Configuration:** dynamic processing of the `colorOrder` parameter (RGB/RBG/GBR) from `config.ini` for compatibility with any HUB75 panel.

#### 🛡️ Fixes
- **Rendering Stability:** eliminated memory allocation errors (*StoreProhibited*) under high network load conditions.
- **Log Cleanup:** improved system initialization diagnostics to detect buffer allocation failures early.
  
---  

### [v2.1.4] - 2026-04-24
**Retro Pixel LED Lite: "Arcade Mastery & Binary Speed"**

#### ✨ Added
- **Arcade Mode (Batocera Integration):** implemented HTTP event receiver for automatic marquee synchronization with external systems.
- **Binary Search Engine:** high-performance algorithm to locate games on the SD card in milliseconds, eliminating lag in massive collections.
- **Fallback Cascading Logic:** smart display priority: Game > System Logo > Default Image.
- **Indexing Tool (PowerShell):** interactive PC script that automates image processing (24-bit BMP) and `.txt` index creation.

#### ⚙️ Improvements
- **Dynamic Buffer Management:** system automatically switches to **Single Buffer** when Arcade mode is active to maximize available RAM.
- **SD Memory Optimization:** enforced file closure after reading indexes to prevent running out of File Handles.
- **Console Feedback:** detailed Serial Log to diagnose IP command reception and file existence on the SD card.

#### 🛡️ Fixes
- **Script Terminator Error:** fixed syntax error in the `.ps1` launcher that prevented execution on Windows systems with restrictive execution policies.
- **Name Trimming:** game and system names now ignore accidental trailing whitespace sent by Batocera, preventing "File Not Found" errors.
- **State Switch Stability:** fixed bug preventing proper return to the GIF gallery after receiving a stop command (STOP/OFF).

---

### [v2.1.0] - 2026-04-18
**Retro Pixel LED Lite: "Global Voice & Wireless Evolution"**

#### ✨ Added
- **Dynamic Multi-Language System:** support for external dictionaries in `.json` format (ES, EN, FR...). Smart loading from SD to save RAM.
- **Wireless Update (OTA):** firmware download and installation engine directly from the OSD menu via GitHub.
- **Smart Menu Centering:** automatic text centering algorithm that adjusts menus based on character width per language.
- **"Sleep" Visual Feedback:** custom Moon icon and pixel-designed 😴 Emoji for power-saving mode.

#### ⚙️ Improvements
- **RAM Management (Anti-Panic):** enforced memory release after closing the OSD menu to prevent accidental reboots.
- **Config.ini Generation:** system now auto-generates configuration file comments in the user's selected language.
- **Language UX:** real-time language selector that applies changes without manually rebooting the panel.

#### 🛡️ Fixes
- **JSON Parser Stability:** fixed critical bug causing a *Kernel Panic* when trying to read language files with overly long tags.
- **OTA Secure Client:** adjusted certificate handling to guarantee secure connections with update servers.
- **OSD Text:** eliminated duplicate ":" symbols in menu text strings to improve visual cleanliness.

---

### [v2.0.5] - 2026-04-11
**Retro Pixel LED Lite: "Smart Energy, Dual Vision & Safety Core"**

#### ✨ Added
- **Dual Display Mode:** menu selector to toggle between "Clock Only" (minimalist) or "GIF Playlist" (animated).
- **Smart Timer:** automatic power on/off scheduling with support for midnight crossover (Over-midnight).
- **Manual Override (User Priority):** extra long press function (4s) to force power state, locking out the timer until the next cycle.
- **I2S Safety Shield:** protection system that dynamically caps frequency at 16MHz when Double Buffer is enabled to ensure total stability.

#### ⚙️ Improvements
- **Smart UI Navigation:**
    - Short press: Wake panel / Navigate.
    - Long press: Fast decrement (-5 min in Timer).
    - Continuous press: Fast increment (+5 min in Timer).
- **Ultra-Responsive Loop:** removed blocking code; button input now instantly interrupts any animation or network process.
- **Optimized Clock Cycle:** clock appearance range adjusted to [2...10] GIFs in steps of +2 for faster, more logical configuration.
- **Weather API Sanitization:** improved URL handling for cities with spaces or hyphens, preventing weather data fetch failures.
- **Paged Menus:** restructured OSD into multiple pages to improve visibility of new advanced settings.
  
---
### [v2.0.0] - 2026-03-26
**Retro Pixel LED Lite: "OSD Menu, Night Mode & Smart RAM"**

#### ✨ Added
- **OSD (On-Screen Display) Menu:** native interface on the LED panel to configure Playlists, Brightness, WiFi, and Clock using a single physical button.
- **Dynamic Night Mode:** integration with Moon icons and automatic cool color palettes based on local time and OpenWeatherMap data.
- **Automatic Plug & Play:** system scans and plays the first playlist found in `/playlists` if none is selected.
- **SD Persistence:** automatic saving of all settings made from the OSD menu directly to `config.ini`.

#### ⚙️ Improvements
- **Smart RAM Refresh:** intelligent reboot logic when refreshing weather/time to prevent memory fragmentation caused by Double Buffering.
- **Stealth WiFi Management:** complete shutdown of the network stack after synchronization to eliminate lag and reduce ESP32 temperature.
- **Silent NTP Sync:** internal clock adjustment during each weather update window to prevent time drift.
- **Playlist Optimization:** instant transitions between thematic lists from the menu without rebooting the device.

---
### [v1.1.2] - 2026-03-19
**Retro Pixel LED Lite: "Double Buffering, Splash Screen & Branding"**

#### ✨ Added
- **Rendering Engine:** implemented Double Buffering technique for ultra-smooth content playback.
- **Dynamic RGB Logo:** startup sequence displaying the "RETRO PIXEL LED lite" logo with independent colors for the LED acronym and stylized outline borders.
- **Firmware Identification:** direct display of the system version (`v1.1.2`) on the loading screen for easier version tracking and support.

#### ⚙️ Improvements
* **Critical Sequencing:** system now manages WiFi connection, NTP synchronization, and weather download *before* initializing the LED panel. 
* **Resource Release:** once data is fetched, the WiFi driver is completely shut down to yield all RAM memory to the graphics engine, avoiding initialization error `0x3001`.

---
### [v1.1.0] - 2026-03-03
**Retro Pixel LED Lite: "The Weather & Notification Update"**

#### ✨ Added
- **Notification Bar:** implemented a top bar (Y=0 to Y=8) for system information.
- **Custom Message:** new `WEATHER_MSG` key in `config.ini` to display fixed text (e.g., "Game Room") on the marquee.
- **OpenWeatherMap Support:** integration with the official API to download real-time weather data.
- **Bitmap Iconography:** added 6 custom 8x8 pixel icons (Sun, Clouds, Rain, Snow, Storm, Fog) optimized for LED panels.
- **Dynamic Positioning:** automatic Clock adjustment logic (`startY=9`) when weather is active to prevent visual overlap.

#### ⚙️ Improvements
- **WiFi Management:** "Stealth Mode" optimization. WiFi now periodically wakes up according to `WEATHER_INT` to refresh data and turns back off.
- **INI Reading:** added parsing logic for `CITY`, `API_KEY`, and `WEATHER_MSG`.
- **Clock Aesthetics:** degree symbol (°C) now uses a crisp 2x2 pixel vector drawing.

#### 🛡️ Fixes
- Fixed top bar flickering by integrating rendering into the clock's DMA buffer.
- Adjusted temperature conversion to display integer values only, preventing text overflow.
