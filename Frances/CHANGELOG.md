## 📝 Changelog (Registre des modifications)


### [v3.2.0] - 2026-12-26
**Retro Pixel LED Lite : « Mémoire et WiFi »**

#### ✨ Ajouté
* **Puissance du WiFi (`WIFI_TX_POWER`) :** permet de choisir la puissance d'émission de la radio : `8` (8,5 dBm), `11`, `13`, `15`, `17` ou `19` (19,5 dBm, le maximum). Par défaut : `13`. Elle se modifie depuis `config.ini`, l'OSD (*Réglages avancés → WiFi TX*) et la PWA (section *Hardware*), et s'applique immédiatement, sans redémarrage. Utile pour baisser la puissance si le panneau redémarre en utilisant le WiFi, ou l'augmenter si le signal est juste.
* **PWA 2.0.4 :** nouveau champ *Puissance WiFi* dans la section Hardware des Réglages.

#### 🐛 Corrigé
* **Réservation de la mémoire DMA du panneau :** le firmware transmettait à la bibliothèque de la matrice la largeur de tous les panneaux chaînés (128 px avec 2 panneaux) au lieu de celle d'un seul panneau (64 px), et la bibliothèque la multipliait de nouveau par le nombre de panneaux. Le DMA était dimensionné pour du 256×32 au lieu du 128×32. Avec 2 panneaux et le Double Buffer désactivé, la RAM libre au démarrage passe d'environ 70 Ko à environ 100 Ko et le plus grand bloc contigu d'environ 37 Ko à environ 65 Ko. L'affichage ne change pas.

#### ⚙️ Améliorations / Changements internes
* **Largeur du panneau :** `HUB75_I2S_CFG` reçoit `PANEL_RES_X` (un panneau) et le nombre de panneaux chaînés. L'origine de dessin `offset` passe à 0 et la largeur visible totale est stockée dans `panelW`, qui remplace `offset` partout où il servait de largeur (ligne de séparation des sous-menus, limite et centrage des GIF, limite et centrage du texte).
* **`WIFI_TX_POWER` :** utilise `WiFi.setTxPower` et s'applique à la connexion, à la reconnexion, avant la mise à jour de la météo et à l'enregistrement depuis la PWA. *Quitter sans enregistrer* restaure la valeur enregistrée. Une valeur non valide revient à 13.
* **`GET/POST /config` :** nouveau champ `WIFI_TX_POWER`. Le `POST` l'applique sans redémarrage.
* **Menu OSD :** *Réglages avancés* passe de 11 à 12 entrées (*WiFi TX* après Driver).
* **Langues :** nouvelle clé facultative `SUBMENU_AVANZADO.wifitx`. Si elle manque, le menu utilise son texte de secours.
* **`config.ini` :** nouvelle clé `WIFI_TX_POWER` avec son commentaire explicatif.

#### ⚠️ Note de mise à jour
* **À partir de la v3.1.4 ou supérieure**, vous pouvez passer à la v3.2.0 par OTA.
* Pour voir la nouvelle option dans la PWA servie depuis la carte SD, appuyez sur **METTRE À JOUR L'INTERFACE** sur 🔄. Pour le nouveau texte du menu, appuyez sur **Télécharger les langues**.
* Si votre `config.ini` n'a pas `WIFI_TX_POWER`, 13 dBm est utilisé. Les versions précédentes ne le réglaient pas et utilisaient la valeur d'usine de l'ESP32, normalement le maximum (19,5 dBm). Si vous constatez une portée réduite après la mise à jour, augmentez la valeur.
* Si le panneau redémarre en utilisant le WiFi, essayez une valeur plus basse.

---
### [v3.1.9] - 2026-12-13
**Retro Pixel LED Lite : « Compatibilité »**

#### ✨ Ajouté
* **Réglages pour les panneaux problématiques (`CLKPHASE` et `DRIVER`) :** si un panneau affiche une image vide, décalée, parasitée ou avec des rémanences, il est désormais possible d'essayer la phase de l'horloge et la puce driver (`SHIFTREG`, `FM6124`, `FM6126A`, `ICN2038S`, `MBI5124`, `SM5266P` ou `DP3246`) depuis `config.ini`, le menu OSD (Paramètres avancés) et la PWA (Matériel). Ils s'appliquent après un redémarrage.
* **Vitesse des GIFs (`GIF_DELAY_PCT`) :** délai entre les images en %, où `100` correspond à la vitesse réelle et, plus la valeur est élevée, plus la lecture est lente (par défaut `150`). Se modifie depuis `config.ini` (25–400), l'OSD (*Paramètres avancés → Délai GIF*) et la PWA (section *GIF*) ; il s'applique immédiatement, sans redémarrage.
* **Explorateur de fichiers de la carte SD dans la PWA :** bouton 📁 pour parcourir la carte, télécharger, téléverser (avec pourcentage de progression), supprimer et créer des dossiers par WiFi. Lorsqu'on téléverse un `config.ini`, l'ancien est conservé sous le nom `config.ini.bak` et le panneau redémarre pour l'appliquer. Il est livré **désactivé** : on l'active avec `EXPLORADOR_ENABLE=1` ou dans *Paramètres → Fichiers*.
* **Texte entre les GIFs :** comme l'horloge, le texte peut s'afficher tous les *N* GIFs pendant quelques secondes (`AUTO_TEXT_INT` et `TEXT_DURATION`). Il utilise le dernier texte envoyé depuis la PWA, avec sa couleur, sa police, sa vitesse et son effet.
* **Le texte est conservé dans la mémoire du panneau :** le dernier texte et son style sont toujours là après un redémarrage.
* **Nouveau sous-menu OSD « Texte » :** regroupe toutes les options du texte : activation, tous les combien de GIFs, durée, couleur, pas, police, effet et pause.
* **Plateforme et bibliothèques :** mise à jour vers la plateforme ESP32 d'Arduino **3.3.13** et vers la dernière version des bibliothèques.

#### ⚙️ Améliorations / Changements internes
* **`DRIVER` :** renseigne à la fois `driver` et `line_decoder` de la bibliothèque de la matrice. `FM6124`, `FM6126A`, `ICN2038S` et `MBI5124` vont dans `driver` ; `SM5266P` définit `line_decoder` ; `DP3246` utilise `driver DP3246` avec `line_decoder TYPE595`. Par défaut, `CLKPHASE=0` et `SHIFTREG`, comme avant.
* **`GET/POST /config` :** nouveaux champs `CLKPHASE`, `DRIVER`, `GIF_DELAY_PCT`, `AUTO_TEXT_INT`, `TEXT_DURATION` et `EXPLORADOR_ENABLE`.
* **Explorateur de fichiers :** nouvel onglet `FileExplorer.ino` avec les routes `/fs/list`, `/fs/get`, `/fs/put`, `/fs/del` et `/fs/mkdir`. Liste paginée, chemins validés, téléversement vers un fichier temporaire renommé à la fin (limite de 16 Mo ; 16 Ko pour `config.ini`). Avec `EXPLORADOR_ENABLE=0`, toutes renvoient 403.
* **Texte intercalé :** compteur de GIFs propre et `mostrarTextoTemporal()`, qui relance le défilement ou l'effet à chaque apparition. Il est interrompu à l'ouverture du menu, à la réception d'un nouveau texte ou en veille. S'il coïncide avec l'horloge, l'horloge passe d'abord, puis le texte.
* **Texte persistant :** le message, la couleur, la vitesse, la police, l'effet et la pause sont enregistrés dans `Preferences` (espace `texto-lite`). Seul ce qui change est écrit, et le tout est chargé au démarrage.
* **Menu OSD :** le menu principal passe à 14 entrées (nouvelle entrée *Texte* après Horloge) ; *Lecture* ne garde que Mode, Aléatoire et Arcade ; *Paramètres avancés* passe à 11 entrées (Délai GIF, ClkPhase et Driver).
* **Langues (ES, EN et FR) :** nouvelles clés `MENU.texto`, `SUBMENU_REPRODUCCION.gifdelay`, `SUBMENU_AVANZADO.clkphase`, `SUBMENU_AVANZADO.driver` et la section `SUBMENU_TEXTO`.
* **PWA X.X.X.**

#### ⚠️ Note de mise à jour
* **À partir de la v3.1.4 ou supérieure**, vous pouvez passer à la v3.1.9 par OTA.
* Pour voir l'explorateur et les nouveaux réglages avec la PWA servie depuis la carte SD, appuyez sur **METTRE À JOUR L'INTERFACE** sous 🔄. Pour obtenir les nouveaux textes du menu, utilisez **Télécharger les langues**.
* Si votre `config.ini` ne contient pas les nouvelles clés, les valeurs habituelles sont utilisées : `CLKPHASE=0`, `DRIVER=SHIFTREG`, `GIF_DELAY_PCT=150`, `AUTO_TEXT_INT=0` (le texte n'est pas intercalé), `TEXT_DURATION=10` et `EXPLORADOR_ENABLE=0`.
* ⚠️ Lorsque l'explorateur est activé, tout appareil de votre réseau local peut voir, téléverser et supprimer des fichiers de la carte SD (y compris `config.ini`, qui contient le mot de passe WiFi). Ne l'activez que sur un réseau de confiance.
* Si un `DRIVER` ou un `CLKPHASE` incorrect laisse le panneau noir, retirez la carte SD et modifiez `config.ini` avec `CLKPHASE=0` et `DRIVER=SHIFTREG`.

---

### [v3.1.8] - 2026-12-08
**Retro Pixel LED Lite : « Effets »**

#### ✨ Ajouté
- **Effets d'entrée pour le texte :** En plus du défilement, le message peut désormais apparaître avec **Montée**, **Lettre par lettre**, **Fondu** ou **Pluie de lettres**. Il reste fixe quelques secondes (pause de 1 à 15 s) et tourne en boucle jusqu'à l'arrivée d'un nouveau texte ou un appui sur Stop. Configurable depuis la PWA dans `Accueil → Texte`.
- **Textes longs avec effets :** Si le texte dépasse la largeur du panneau, il est découpé par mots en plusieurs pages, et chaque page effectue son entrée, sa pause et sa sortie avec l'effet choisi. Si un seul mot est plus large que le panneau (ou si le texte dépasse 24 pages), le défilement classique est utilisé.
- **Sélection des horloges dynamiques :** Dans les modes **Aléatoire** et **Rotation**, cochez ou décochez chaque cadran d'un simple toucher (la PWA affiche un compteur de cadrans actifs et empêche de décocher le dernier). Le panneau n'utilise que les cadrans sélectionnés.
- **Nouvelle horloge dynamique : Duck Hunt (8 bits).** Désormais **28 thèmes** disponibles.

#### ⚙️ Améliorations / Changements internes
- **`POST /texto` :** Prend en charge les champs optionnels `effect` (`scroll`, `rise`, `letters`, `fade`, `rain`) et `pause` (500–30000 ms). Sans ces paramètres, le défilement classique est conservé, garantissant la compatibilité avec Home Assistant et les versions précédentes de la PWA.
- **Animation sans scintillement supplémentaire :** Chaque image redessine l'écran complet (fonctionne avec et sans `DOUBLE_BUFF`), et aucun rafraîchissement n'a lieu pendant la pause.
- **Sélection des cadrans :** Masque de bits `dynMask`, enregistré sous `DYN_MASK` dans `config.ini`, exposé dans `GET /status` et `POST /control`, et inclus dans la sauvegarde et la restauration des paramètres. Masque vide ou absent = tous les cadrans actifs.
- **Duck Hunt** est ajouté à la fin de `RD_CARAS`, conservant ainsi inchangés les index enregistrés des cadrans précédents.
- **PWA 2.0.2.**

#### ⚠️ Note de mise à jour
- **Depuis la v3.1.4 ou supérieure**, vous pouvez passer à la v3.1.8 par OTA.
- Pour profiter des effets et de la sélection des cadrans avec la PWA hébergée sur la carte SD, appuyez sur **METTRE À JOUR L'INTERFACE** dans 🔄 afin de recevoir la nouvelle interface.
- Si votre fichier `config.ini` ne contient pas `DYN_MASK`, tous les cadrans participent aux modes Aléatoire et Rotation, comme auparavant.
---

- ### [v3.1.7] - 2026-11-14
**Retro Pixel LED Lite: "iOS"**

#### ✨ Ajouts
* **PWA servie depuis la carte SD :** le panneau sert l'interface depuis `/web/index.htm.gz` par HTTP (`http://retropixel.local/` ou l'adresse IP). Étant donné qu'il s'agit de la même origine que l'API, il n'y a pas de contenu mixte, donc **la PWA fonctionne sur iPhone, iPad et Mac** (Safari bloque les requêtes `http://` depuis les pages `https://`).
* **Mettre à jour l'interface depuis la PWA :** bouton **METTRE À JOUR L'INTERFACE** sous 🔄. Le panneau redémarre, télécharge la dernière interface depuis GitHub vers la carte SD et la page se recharge toute seule. Il valide le téléchargement (taille et format gzip) et, en cas d'échec, conserve l'ancienne version.
* **Page de récupération :** si la carte SD ne contient pas l'interface, `http://IP/` affiche une page minimale avec un bouton pour la télécharger.

#### ⚙️ Améliorations / Changements internes
* **Deux façons d'utiliser la PWA :** la version GitHub Pages (Android et PC, installable et hors ligne) et la version carte SD (tout appareil, sans mode hors ligne). C'est le même `index.htm` : il détecte d'où il est ouvert et s'adapte (IP automatique, chemins relatifs).
* **Notification de nouvelle interface :** `version.json` inclut `web` ; la PWA le compare à sa propre version et affiche un point ambre sur 🔄 lorsqu'une nouvelle interface est disponible.
* **Vérification de connexion plus légère :** la PWA vérifie le panneau avec `GET /status` au lieu de demander la page complète, ce qui évite de lire l'interface de la carte SD à chaque vérification.

#### ⚠️ Note de mise à jour
* **Depuis la v3.1.4 ou supérieure**, vous pouvez passer à la v3.1.7 par OTA. Pour utiliser la PWA depuis la carte SD, copiez le dossier `web` de *Contenido SD* à la racine de la carte SD, ouvrez `http://IP/` et cliquez sur **Télécharger l'interface** (nécessite un Wi-Fi avec accès à Internet).
* Le téléchargement de l'interface utilise le même niveau de confiance que l'OTA et les langues (ne valide pas le certificat GitHub).
* Lors de la mise à jour depuis des versions antérieures à la v3.1.4, la note de la v3.1.6 (ci-dessous) s'applique toujours.

---

### [v3.1.6] - 2026-11-01
**Retro Pixel LED Lite: "Horloge"**

#### ✨ Ajouts
- **Horloges dynamiques :** Thèmes animés avec des sprites intégrés dans le firmware (`RelojDinamico.h`), sélectionnables depuis la PWA et le menu OSD.

#### ⚙️ Améliorations / Changements internes
- **Sélecteur d'horloges (PWA) :** Grille avec vignettes, filtres 8/16 bits et modes Aléatoire/Rotation.
- **Horloge avec arrière-plan :** BMP 128×32 dans `/relojes/imagenes`, alignement gauche/centre/droite, sans scintillement.
- **Changement instantané :** passage instantané entre le mode horloge et les GIFs depuis la PWA.

#### 🛡️ Corrections
- **Redémarrage lors de la modification des paramètres dans la PWA :** Correction d'un bug qui faisait que n'importe quelle modification de paramètre depuis la PWA forçait le redémarrage du panneau.

#### ⚠️ Note de mise à jour
- **Lors de la mise à jour depuis des versions antérieures à la v3.1.4 :** à partir de cette version, le schéma de partitionnement *Minimal SPIFFS* est utilisé (1,9 Mo pour l'application avec OTA) et le firmware ne rentre plus dans l'ancien espace. L'installation par OTA est impossible : réinstallez-le depuis l'installateur web. Les données enregistrées dans la mémoire interne (playlist active, paramètres de minuterie) seront effacées ; les paramètres et les GIFs de la carte SD sont conservés. Si vous possédez déjà la v3.1.4 ou une version supérieure, vous pouvez passer à la v3.1.6 par OTA.
---

### [v3.1.5] - 2026-10-17
**Retro Pixel LED Lite : "Connexions"**

#### ✨ Ajouté
- **Portail WiFi intégré :** connectez le panneau à votre réseau depuis votre smartphone, sans éditer `config.ini`. Il s'ouvre depuis `Menu OSD → WiFi → Ajouter réseau`, ou automatiquement au premier démarrage si aucun réseau n'est configuré. Le panneau affiche son réseau et une clé aléatoire, vous choisissez votre WiFi dans une liste et il vérifie lui-même la connexion avant de la sauvegarder. Textes en espagnol, anglais et français.
- **Accès par nom (mDNS) :** le panneau répond à l'adresse `retropixel.local`, sans dépendre de l'IP. La PWA conserve en mémoire la dernière IP connue et vous propose de l'utiliser si le nom ne se résout pas sur votre appareil.
- **Diagnostic `/diag` :** consultation rapide de l'état interne depuis le navigateur (`http://retropixel.local/diag`).

#### ⚙️ Améliorations / Changements internes
- **Notification de mise à jour dans la PWA :** un point ambre sur l'icône 🔄 vous informe lorsqu'une nouvelle version est disponible, avec son numéro et ses nouveautés.
- **Nouvelle page "À propos" dans la PWA :** versions de la PWA et du firmware, créateur, licence et **diagnostic en direct** du panneau (mémoire, dernier redémarrage, WiFi, carte SD...), avec un bouton pour copier le rapport.
- **Diagnostic `/diag` :** consultation rapide de l'état interne depuis le navigateur (`http://retropixel.local/diag`).

#### 🛡️ Correctifs
- **Mots de passe WiFi contenant `#` :** correction d'une erreur de lecture de `config.ini` qui tronquait le SSID ou le mot de passe à partir d'un `#`.

#### ⚠️ Note de mise à jour
- **Lors d'une mise à jour depuis une version antérieure à la v3.1.4 :** à partir de cette version, le schéma de partitionnement *Minimal SPIFFS* (1,9 Mo pour l'application avec OTA) est utilisé et le firmware ne rentre plus dans l'ancien espace. La mise à jour OTA est impossible : réinstallez-le depuis l'installateur web. Les données sauvegardées dans la mémoire interne seront effacées (playlist active, paramètres du minuteur) ; la configuration et les GIFs de la carte SD seront conservés. Si vous possédez déjà la v3.1.4, vous pouvez passer à la v3.1.5 via OTA.
---

### [v3.1.4] - 2026-10-04
**Retro Pixel LED Lite : « Fluidité Totale »**

#### ✨ Ajouté
* **Prise en charge de RetroBat :** lecture automatique du GIF ou de la marquise du jeu que vous lancez sur RetroBat.
* **Vitesse de lecture de la carte SD configurable :** nouveau paramètre `SD_SPEED` (4, 10, 20 ou 25 MHz) modifiable depuis la PWA (groupe Matériel), depuis le menu OSD (Paramètres avancés) et depuis le fichier `config.ini`. Par défaut à 10 MHz.
#### ⚙️ Améliorations / Changements internes
* **Démarrage de la carte SD en deux phases :** la carte démarre d'abord à 4 MHz pour pouvoir lire `config.ini`, puis redémarre à la vitesse configurée. Si la carte ne répond pas, elle bascule automatiquement sur une vitesse inférieure (25 → 20 → 10 → 4 MHz).
* **Attente entre les images plus précise :** le temps de décodage et d'affichage de chaque image est désormais inclus dans le délai du GIF au lieu d'y être ajouté, offrant ainsi une lecture plus fluide.
* **Nouveau schéma de partitionnement (Minimal SPIFFS) :** 1,9 Mo pour l'application avec OTA, contre 1,25 Mo auparavant, afin d'offrir une marge de manœuvre pour l'évolution du firmware.
* **Nouvelle clé de langue `sdspeed` :** ajoutée à la section `SUBMENU_AVANZADO` des fichiers de langue `.json` pour la nouvelle option du menu.
#### 🛡️ Correctifs
* **Vitesse de lecture des GIFs :** correction du double temps d'attente entre les images (la bibliothèque attendait le délai et le firmware l'attendait à nouveau), ce qui ralentissait la lecture des GIFs par rapport à leur vitesse réelle.
#### ⚠️️ Note de mise à jour
* En raison du changement de schéma de partitionnement, cette version **ne peut pas être installée via OTA** depuis des versions antérieures : réinstallez-la à partir de l'installeur web. Les données de la mémoire interne (playlist active et paramètres du minuteur) seront effacées ; la configuration et les GIFs présent sur la carte SD sont conservés. Pensez également à mettre à jour les fichiers de langue `.json`.
---

### [v3.1.3] - 2026-09-19
**Retro Pixel LED Lite : « Arcade ReplayOS »**

#### ✨ Ajouté
* **Lecture de GIFs avec ReplayOS :** lecture du GIF du jeu que vous lancez sur ReplayOS.
* **Nouveaux styles d'horloge :** ajout de nouveaux styles pour l'horloge.
* **Configuration IR via la PWA :** ajout dans la PWA de la fonction permettant de configurer les boutons de la télécommande IR.
---

### [v3.1.2] - 2026-09-01
**Retro Pixel LED Lite : « Total Control »**

#### ✨ Ajouté
* **Sélection du style de police dans la PWA :** choix possible entre les styles Bold, SemiBold, Regular et Light.
* **Intégration avec Home Assistant :** intégration à Home Assistant via une API REST.
---

### [v3.1.0] - 2026-08-02
**Retro Pixel LED Lite: "PWA Total Control"**

#### ✨ Ajouté
* **Progressive Web App (PWA) de contrôle à distance :** Interface web installable permettant un contrôle total du panneau depuis n'importe quel appareil du réseau local :
  - **Page principale :** Réglage de la luminosité en temps réel et sélecteur de mode GIF / Horloge / Texte, chacun affichant uniquement ses commandes pertinentes (playlist + mode aléatoire en GIF ; style + couleur pour l'Horloge ; aperçu en direct de la matrice + couleur + vitesse pour le Texte).
  - **Minuteur (Temporisateur) :** Programmation des horaires d'allumage/extinction avec dérogation manuelle immédiate depuis l'application elle-même.
  - **Mise à jour :** Mises à jour OTA du firmware et téléchargement des fichiers de langue `.json` depuis GitHub directement dans le dossier `/idiomas` de la carte SD, sans avoir à l'extraire.
  - **Paramètres :** Édition à distance du fichier `config.ini` (WiFi, Matériel, Arcade, Texte défilant, Horloge, Météo, Langue), avec redémarrage automatique lorsque la modification le requiert.
* **Mode Texte défilant avec prise en charge de polices personnalisées :** Moteur de texte défilant avec police `GFXfont` dédiée (incluant les caractères polonais) et décodeur UTF-8 en temps réel, activable depuis la PWA avec couleur et vitesse configurables.
* **Second mode d'installation pour Batocera :** Identique à Recalbox, possibilité de choisir entre "Menus et Jeux" (réagit également lors de la navigation dans les systèmes) ou "Jeux uniquement" (marquee fixe/horloge dans les menus, change uniquement au lancement d'une partie).
* **Hooks d'extinction/redémarrage pour Batocera :** Nouveaux scripts pour les événements `quit`, `shutdown` et `reboot` d'EmulationStation, avertissant le panneau de quitter le marquee lors de la fermeture du système.

#### ⚙️ Améliorations / Modifications internes
* **Refactorisation des routes Web :** Les plus de 20 points de terminaison (endpoints) HTTP du serveur ont été extraits de `setup()` vers un fichier `WebRoutes.ino` indépendant, organisés par fonction (état, contrôle en direct, minuteur, configuration, playlists, OTA, langues, arcade, texte).
* **Contrôle en direct sans redémarrage :** La luminosité, le mode de lecture, le mode aléatoire, ainsi que le style et la couleur de l'horloge s'appliquent désormais instantanément depuis la PWA et sont enregistrés dans `config.ini` sans nécessiter de redémarrer le panneau.
* **Animation d'extinction renouvelée :** Remplacement du visage endormi par une animation de style extinction de tube cathodique (CRT), tout en réduisant de moitié le temps de transition bloquant.
* **Qualité d'image dans les outils de marquees :** Intégration du dithering Floyd-Steinberg vers RGB565 et rendu en haute qualité sur les convertisseurs de Logos et Batocera, afin d'éliminer le banding de couleur sur les dégradés affichés sur le panneau.
* **Installateur de scripts Arcade réorganisé :** Les scripts Batocera et Recalbox sont désormais distribués dans des sous-dossiers distincts `Batocera/` et `Recalbox/` au lieu d'être mélangés dans un seul dossier.

#### 🛡️ Correctifs
* **Cycle de réglage de la luminosité :** Correction d'une erreur logique dans la boucle de luminosité qui empêchait la réinitialisation à 5 % une fois la valeur de 100 % atteinte.
* **Minuteur et serveur web :** Correction d'un problème en raison duquel le panneau cessait de répondre aux requêtes HTTP en mode veille, empêchant son allumage à distance depuis la PWA.

---

### [v3.0.5] - 2026-06-18

#### 🛡️ Correctifs
* **Stabilité de l'effet Rainbow :** Correction du rendu de l'effet dynamique *Rainbow* (Arc-en-ciel), qui était affecté négativement par l'optimisation anti-scintillement de l'horloge lorsque le *Double Buffer* était désactivé.
* **Rafraîchissement de la luminosité dans l'OSD :** Correction d'un bug visuel dans le menu OSD ; le pourcentage de luminosité s'actualise désormais dynamiquement à l'écran en temps réel lors de son ajustement à la télécommande ou au bouton.

---  

### [v3.0.4] - 2026-05-31
**Retro Pixel LED Lite: "Particles & System Stability"**

#### ✨ Ajouté
- **Transition "Explosion de particules" :** Nouvel effet dynamique pour l'apparition et la disparition de l'horloge, améliorant la fluidité visuelle.
- **Sélection de couleur via OSD :** Nouvelle option dans le menu pour changer la couleur de l'horloge en temps réel sans éditer le fichier `.ini`.
- **Serveur FTP intégré :** Protocole de transfert de fichiers sans fil permettant de gérer les playlists et configurations directement sur la carte SD.
- **Télécommande IR :** Mappage dynamique des fonctions pour naviguer dans les menus, ajuster la luminosité et contrôler le panneau à distance.

#### ⚙️ Améliorations
- **Mise en œuvre du Buffer Unique (Single Buffer) :** Refactorisation de la logique de rendu afin d'éliminer les scintillements sur l'horloge et les menus.
- **Optimisation de la RAM :** Migration complète des objets `String` vers des tableaux `char[]` et utilisation intensive de `PSTR()` / `F()` pour libérer le Heap et éviter la fragmentation.
- **Système Anti-Panic :** Vérification de sécurité lors de `display->begin()` avec basculement automatique sur le Buffer Unique en cas de fragmentation mémoire après l'utilisation du WiFi.
- **Confirmation sécurisée (Pression longue) :** Détection de la pression longue sur le bouton physique pour éviter les actions accidentelles dans les menus.
- **Configuration de couleur universelle :** Traitement dynamique du paramètre `colorOrder` (RGB/RBG/GBR) depuis `config.ini` pour assurer la compatibilité avec tous les panneaux HUB75.

#### 🛡️ Correctifs
- **Stabilité du rendu :** Élimination des erreurs d'allocation mémoire (*StoreProhibited*) lors de fortes charges réseau.
- **Nettoyage des journaux (Logs) :** Amélioration des diagnostics d'initialisation du système pour détecter rapidement les échecs d'allocation de buffer.
  
---  

### [v2.1.4] - 2026-04-24
**Retro Pixel LED Lite: "Arcade Mastery & Binary Speed"**

#### ✨ Ajouté
- **Mode Arcade (Intégration Batocera) :** Implémentation d'un récepteur d'événements HTTP pour la synchronisation automatique des marquees avec des systèmes externes.
- **Moteur de recherche binaire :** Algorithme haute performance pour localiser les jeux sur la carte SD en quelques millisecondes, éliminant le ralentissement sur les grandes collections.
- **Logique de repli (Fallback) :** Système d'affichage intelligent : Jeu > Logo de système > Image par défaut.
- **Outil d'indexation (PowerShell) :** Script interactif pour PC automatisant le traitement des images (BMP 24 bits) et la création de fichiers d'indexation `.txt`.

#### ⚙️ Améliorations
- **Gestion dynamique du buffer :** Le système bascule automatiquement en **Single Buffer** lorsque le mode Arcade est actif afin de maximiser la mémoire RAM disponible.
- **Optimisation de la mémoire SD :** Fermeture forcée des fichiers après la lecture des index pour éviter la saturation des descripteurs de fichiers (File Handles).
- **Retour d'information via console :** Journaux série détaillés pour diagnostiquer la réception des commandes IP et vérifier l'existence des fichiers sur la carte SD.

#### 🛡️ Correctifs
- **Erreur de fin de ligne dans les scripts :** Correction d'une erreur de syntaxe dans le lanceur `.ps1` qui empêchait son exécution sur les systèmes Windows soumis à des politiques restrictives.
- **Nettoyage des noms (Trim) :** Les noms de jeux et de systèmes ignorent désormais les espaces superflus envoyés par Batocera, évitant les erreurs de type "Fichier non trouvé".
- **Stabilité de changement d'état :** Correction d'un bug qui empêchait le retour correct à la galerie de GIFs après la réception d'une commande d'arrêt (STOP/OFF).

---

### [v2.1.0] - 2026-04-18
**Retro Pixel LED Lite: "Global Voice & Wireless Evolution"**

#### ✨ Ajouté
- **Système multilingue dynamique :** Prise en charge de dictionnaires externes au format `.json` (ES, EN, FR...). Chargement intelligent depuis la carte SD pour économiser la RAM.
- **Mise à jour sans fil (OTA) :** Moteur de téléchargement et d'installation du firmware directement depuis le menu OSD via GitHub.
- **Centrage intelligent du menu (Smart Menu Centering) :** Algorithme de centrage automatique du texte ajustant l'affichage des menus selon la largeur des caractères de chaque langue.
- **Indicateur visuel "Sleep" :** Iconographie personnalisée (Lune et Emoji 😴) conçue pixel par pixel pour le mode d'économie d'énergie.

#### ⚙️ Améliorations
- **Gestion de la RAM (Anti-Panic) :** Libération forcée de la mémoire après la fermeture du menu OSD pour éviter les redémarrages intempestifs.
- **Génération du fichier Config.ini :** Le système génère désormais automatiquement les commentaires du fichier de configuration dans la langue sélectionnée par l'utilisateur.
- **Expérience utilisateur (UX) multilingue :** Sélecteur de langue en temps réel appliquant les modifications sans nécessiter de redémarrage manuel du panneau.

#### 🛡️ Correctifs
- **Stabilité de l'analyseur JSON (JSON Parser) :** Correction d'une erreur critique provoquant un *Kernel Panic* lors de la lecture de fichiers de langue contenant des clés trop longues.
- **Sécurisation du client OTA :** Ajustement de la gestion des certificats pour garantir une connexion sécurisée avec les serveurs de mise à jour.
- **Texte OSD :** Élimination des deux-points ":" en double dans les chaînes de caractères du menu pour un affichage plus propre.

---

### [v2.0.5] - 2026-04-11
**Retro Pixel LED Lite: "Smart Energy, Dual Vision & Safety Core"**

#### ✨ Ajouté
- **Mode visuel double :** Option dans le menu permettant d'alterner entre "Horloge seule" (minimaliste) et "Playlist de GIFs" (animé).
- **Minuteur intelligent (Smart Timer) :** Programmation de l'allumage/extinction automatique avec gestion du passage de minuit.
- **Dérogation manuelle (Manual Override) :** Pression très longue (4s) pour forcer l'état d'alimentation, bloquant le minuteur jusqu'au cycle suivant.
- **Bouclier de sécurité I2S (I2S Safety Shield) :** Système de protection limitant dynamiquement la fréquence à 16 MHz lors de l'activation du Double Buffer pour garantir une stabilité totale.

#### ⚙️ Améliorations
- **Navigation UI intelligente :**
    - Pression courte : Sortie de veille / Navigation.
    - Pression longue : Diminution rapide des valeurs (-5 min sur le minuteur).
    - Pression continue : Accélération des valeurs (+5 min sur le minuteur).
- **Boucle ultra-réactive :** Élimination du code bloquant ; le bouton interrompt désormais instantanément toute animation ou processus réseau.
- **Cycle d'horloge optimisé :** Fréquence d'apparition de l'horloge ajustée de [2...10] GIFs avec des incréments de +2 pour une configuration plus logique et rapide.
- **Assainissement de l'API Météo :** Amélioration du traitement des URL pour les villes contenant des espaces ou des tirets, évitant les échecs de récupération des données météo.
- **Menus paginés :** Réorganisation de l'OSD sur plusieurs pages pour améliorer la lisibilité des nouveaux paramètres avancés.

---

### [v2.0.0] - 2026-03-26
**Retro Pixel LED Lite: "OSD Menu, Night Mode & Smart RAM"**

#### ✨ Ajouté
- **Menu OSD (On-Screen Display) :** Interface native sur le panneau LED pour configurer les playlists, la luminosité, le WiFi et l'horloge à l'aide d'un seul bouton physique.
- **Mode nuit dynamique :** Intégration d'icônes de lune et de palettes de couleurs froides automatiques basées sur l'heure locale et les données OpenWeatherMap.
- **Plug & Play automatique :** Le système recherche et lit désormais la première playlist trouvée dans `/playlists` si aucune n'est sélectionnée.
- **Sauvegarde sur carte SD :** Enregistrement automatique de tous les réglages effectués depuis le menu OSD directement dans le fichier `config.ini`.

#### ⚙️ Améliorations
- **Rafraîchissement intelligent de la RAM (Smart RAM Refresh) :** Logique de réinitialisation intelligente lors de l'actualisation de la météo ou de l'heure afin d'éviter la fragmentation de la mémoire causée par le Double Buffer.
- **Gestion du WiFi en mode furtif (Stealth) :** Désactivation complète de la pile réseau après la synchronisation pour éliminer les ralentissements et réduire la température de l'ESP32.
- **Synchronisation NTP silencieuse :** Ajustement de l'horloge interne à chaque plage d'actualisation météo pour éviter les décalages horaires.
- **Optimisation des playlists :** Transitions instantanées entre les listes thématiques depuis le menu sans redémarrage de l'appareil.

---

### [v1.1.2] - 2026-03-19
**Retro Pixel LED Lite: "Double Buffering & Splash Screen y Branding"**

#### ✨ Ajouté
- **Moteur de rendu :** Implémentation de la technique de Double Buffering (double tampon mémoire) pour une lecture de contenu fluide.
- **Logo RGB dynamique :** Écran de démarrage avec le logo "RETRO PIXEL LED lite" utilisant des couleurs distinctes pour le sigle LED et des cadres de contour stylisés.
- **Identification du firmware :** Affichage direct de la version du système (`v1.1.2`) sur l'écran de chargement pour faciliter le suivi des versions et le support.

#### ⚙️ Améliorations
* **Séquencement critique :** Le système gère désormais la connexion WiFi, la synchronisation NTP et le téléchargement des données météo *avant* d'initialiser le panneau LED.
* **Libération des ressources :** Une fois les données récupérées, le pilote WiFi est totalement désactivé afin d'allouer toute la mémoire RAM au moteur graphique, évitant ainsi l'erreur d'initialisation `0x3001`.

---

### [v1.1.0] - 2026-03-03
**Retro Pixel LED Lite: "The Weather & Notification Update"**

#### ✨ Ajouté
- **Barre de notifications :** Intégration d'une bande supérieure (Y=0 à Y=8) dédiée aux informations système.
- **Message personnalisé :** Nouveau paramètre `WEATHER_MSG` dans `config.ini` pour afficher un texte fixe (ex : "Game Room") sur le marquee.
- **Prise en charge d'OpenWeatherMap :** Intégration de l'API officielle pour télécharger les données météorologiques en temps réel.
- **Iconographie Bitmap :** Ajout de 6 icônes exclusives en 8x8 pixels (Soleil, Nuages, Pluie, Neige, Orage, Brouillard) optimisées pour les panneaux LED.
- **Positionnement dynamique :** Réglage automatique de la position de l'Horloge (`startY=9`) lorsque la météo est active afin d'éviter les chevauchements visuels.

#### ⚙️ Améliorations
- **Gestion du WiFi :** Optimisation du "Stealth Mode". Le WiFi s'active désormais périodiquement selon l'intervalle `WEATHER_INT` pour rafraîchir les données avant de se désactiver à nouveau.
- **Lecture du fichier INI :** Ajout de la logique d'analyse pour `CITY`, `API_KEY` et `WEATHER_MSG`.
- **Esthétique de l'horloge :** Le symbole du degré (°C) utilise désormais un tracé vectoriel en 2x2 pixels pour une plus grande netteté.

#### 🛡️ Correctifs
- Correction du scintillement de la barre supérieure en intégrant son rendu directement dans le buffer DMA de l'horloge.
- Ajustement de la conversion des températures pour n'afficher que des valeurs entières, évitant ainsi que le texte ne dépasse du panneau.
