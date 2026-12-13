# ✨ Retro Pixel LED Lite

<p align="center">
  <img alt="Version" src="https://img.shields.io/badge/version-3.1.9-blue">
  <img alt="Plateforme" src="https://img.shields.io/badge/plateforme-ESP32-informational">
  <img alt="Licence" src="https://img.shields.io/badge/licence-MIT-green">
  <img alt="Statut" src="https://img.shields.io/badge/statut-actif-success">
</p>

<p align="center">
  <a href="https://github.com/fjgordillo86/RetroPixelLED-Lite/blob/main/README.md">🇪🇸 Español</a> ·
  <a href="https://github.com/fjgordillo86/RetroPixelLED-Lite/blob/main/Frances/README.md">🇫🇷 Français</a> ·
  <a href="https://github.com/fjgordillo86/RetroPixelLED-Lite/blob/main/Ingles/README.md">🇬🇧 English</a> ·
  <a href="https://t.me/RetroPixelLed">✈️ Groupe Telegram</a>
</p>

<p align="center">
  <a href="https://paypal.me/fjgordillo"><img alt="Faire un don avec PayPal" src="https://img.shields.io/badge/☕_Offrez_moi_un_café-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white"></a>
</p>

> 💛 Si Retro Pixel LED illumine votre coin retro à la maison, vous pouvez m'offrir un café via le bouton ci-dessus. Chaque contribution m'aide à continuer à développer de nouvelles fonctionnalités !

---

## 💡 Description du projet

**Retro Pixel LED Lite** est la version haute performance de Retro Pixel LED, conçue pour ceux qui recherchent une stabilité absolue, une vitesse instantanée et un système sans entretien.

Si la branche 2.x.x a apporté le Menu OSD, la **v3.0.0** a été l'étape définitive vers l'indépendance matérielle : le panneau est devenu un appareil intelligent autonome, sans qu'il soit nécessaire de le connecter à l'ordinateur pour la maintenance ou la configuration. Le fichier `config.ini` et les playlists s'éditent directement depuis l'Explorateur Windows ou un client FTP, transformant la carte SD en une unité réseau sans fil. Il intègre également la prise en charge native des télécommandes infrarouges : naviguez dans le Menu OSD, ajustez la luminosité et allumez/éteignez l'appareil depuis votre canapé.

Aujourd'hui, vous le contrôlez depuis n'importe quel appareil grâce à une **application (PWA)**, également sur **iPhone, iPad et Mac** : le panneau peut la servir depuis sa propre carte SD, et l'interface se met à jour d'un simple bouton. Si vous utilisez la domotique, il s'intègre à **Home Assistant**. 🏠🍎 Pour le connecter au Wi-Fi, nul besoin de modifier le moindre fichier : le panneau ouvre son propre portail de configuration depuis votre mobile, et vous le retrouvez ensuite toujours sur `retropixel.local`. 📶

Et l'horloge a sa propre vie : des **horloges dynamiques** animées avec des personnages et des scènes de jeux vidéo, de séries et de films, que vous choisissez depuis la PWA ou le menu OSD. 🕒🎮

<p align="center">
  <img src="../docs/img/relojes/Mario.gif" width="30%" alt="Reloj Mario">
  <img src="../docs/img/relojes/Ghostbusters.gif" width="30%" alt="Reloj Ghostbusters">
  <img src="../docs/img/relojes/Sonic.gif" width="30%" alt="Reloj Sonic">
</p>

### 📺 Vidéo du Retro Pixel LED Lite en action
[![Fonctionnement de Retro Pixel LED Lite](https://img.youtube.com/vi/PCU4Z985G7Y/maxresdefault.jpg)](https://youtu.be/PCU4Z985G7Y)
> 💡 *Cliquez sur l'image ci-dessus pour regarder la vidéo complète du fonctionnement sur YouTube.*
---

## 📑 Sommaire

1. [🆕 Nouveautés de la version actuelle](#-nouveautés-de-la-version-v319-lite)
2. [🚀 Guide rapide](#-guide-rapide-premiers-pas)
3. [🎛️ Fonctionnalités principales](#️-fonctionnalités-principales)
   - [🖥️ Menu OSD](#️-menu-osd-navigation-intelligente)
   - [📱 PWA — Application de contrôle à distance](#-pwa--application-de-contrôle-à-distance)
   - [🏠 Home Assistant](#-home-assistant)
   - [🕹️ Mode Arcade](#️-mode-arcade-batocera-recalbox-retrobat--replayos)
   - [🕒 Horloge et Météo](#-horloge-et-météo)
   - [🎞️ Horloges dynamiques](#️-horloges-dynamiques)
   - [⏰ Minuteur](#-minuteur)
   - [🌐 Multi-langue](#-multi-langue)
   - [📂 Serveur FTP](#-serveur-ftp)
   - [🔄 Mise à jour OTA](#-mise-à-jour-ota)
   - [📶 Portail WiFi et accès par nom](#-portail-wifi-et-accès-par-nom-mdns)
4. [⚙️ Installation et configuration](#️-installation-et-configuration)
   - [1. Programmer l'ESP32](#1--programmer-lesp32-web-installer)
   - [2. Préparer la carte SD](#2--préparation-de-la-carte-sd)
   - [3. Le fichier `config.ini`](#3--configuration-via-configini)
   - [4. Fuseau horaire (TZ)](#4--configuration-du-fuseau-horaire-tz)
   - [5. Clé API météo](#-horloge-et-m%C3%A9t%C3%A9o)
5. [📖 Générateur de playlists (Windows)](#-générateur-de-playlists-windows)
6. [🕹️ Intégration Arcade](#️-intégration-arcade-batocera-recalbox-retrobat-ou-replayos)
7. [🏠 Intégration Home Assistant](#-intégration-home-assistant-guide-complet)
8. [🧠 Architecture interne / Core Lite](#-architecture-interne--core-lite)
9. [📜 Historique détaillé des modifications](#-historique-détaillé-des-modifications-v300--v319)
10. [🛒 Liste du matériel](#-liste-du-matériel)
11. [🔌 Connexions (Pinout)](#-connexions)
12. [🛠️ Feuille de route (Roadmap)](#️-feuille-de-route-roadmap)
13. [⚖️ Licence et remerciements](#️-licence-et-remerciements)

---

## 🆕 Nouveautés de la version v3.1.9 Lite

- **🧩 Réglages pour les panneaux problématiques (`CLKPHASE` et `DRIVER`) :** si votre panneau affiche une image vide, décalée, parasitée ou avec des rémanences, vous pouvez désormais essayer la phase de l'horloge et la puce driver (`SHIFTREG`, `FM6124`, `FM6126A`, `ICN2038S`, `MBI5124`, `SM5266P` ou `DP3246`) depuis `config.ini`, le menu OSD (Paramètres avancés) et la PWA (Matériel). Ils s'appliquent après un redémarrage. Par défaut, tout reste comme avant.
- **🐢 Vitesse des GIFs (`GIF_DELAY_PCT`) :** délai entre les images en % : `100` = vitesse réelle du GIF et, plus la valeur est élevée, plus la lecture est lente (par défaut `150`). Se modifie depuis `config.ini` (25–400), le menu OSD (*Paramètres avancés → Délai GIF*) et la PWA (section *GIF*) ; il s'applique immédiatement, sans redémarrage.
- **📂 Explorateur de fichiers de la carte SD dans la PWA :** bouton 📁 pour parcourir la carte, **télécharger**, **téléverser** (avec pourcentage de progression), **supprimer** et **créer des dossiers** par WiFi. Si vous téléversez un `config.ini`, l'ancien est conservé sous le nom `config.ini.bak` et le panneau redémarre pour appliquer le nouveau. Il est livré **désactivé** : activez-le avec `EXPLORADOR_ENABLE=1` ou dans *Paramètres → Fichiers*. *(À ne pas confondre avec « Explorateur SD » du menu OSD, qui lance le serveur FTP.)*
- **💬 Texte entre les GIFs :** comme l'horloge, le texte peut s'afficher tous les *N* GIFs pendant quelques secondes (`AUTO_TEXT_INT` et `TEXT_DURATION`). Il utilise le dernier texte envoyé depuis la PWA, avec sa couleur, sa police, sa vitesse et son effet. Ce texte est **conservé dans la mémoire du panneau** et reste disponible après un redémarrage.
- **🔧 Plateforme et bibliothèques mises à jour :** le firmware est désormais compilé avec les **dernières versions des bibliothèques** et la **plateforme ESP32 d'Arduino 3.3.13**.
- **🖥️ Nouveau sous-menu OSD « Texte » :** regroupe toutes les options du texte : activation, tous les combien de GIFs, durée, couleur, vitesse, police, effet et pause.

### 🔙 Nouveautés de la version v3.1.8

- **💬 Effets d'entrée pour le texte :** En plus du défilement, le message peut désormais apparaître avec **Montée**, **Lettre par lettre**, **Fondu** ou **Pluie de lettres**. Il reste fixe quelques secondes (pause de 1 à 15 s) et se répète jusqu'à l'envoi d'un autre texte ou un appui sur Stop. Choix disponible depuis la PWA dans `Accueil → Texte`.
- **📄 Textes longs avec effets :** Si le texte ne tient pas sur le panneau, il est découpé par mots en pages, et chaque page effectue son entrée, sa pause et sa sortie avec l'effet choisi. Si un seul mot est plus large que le panneau (ou si le texte dépasse 24 pages), le défilement classique est utilisé.
- **✅ Choisissez les horloges dynamiques affichées :** Dans les modes **Aléatoire** et **Rotation**, cochez ou décochez chaque thème d'un simple toucher ; le panneau n'utilise que ceux sélectionnés. La sélection est enregistrée dans `config.ini` (`DYN_MASK`). Lorsque tous sont cochés, tout fonctionne comme avant.
- **🦆 Nouvelle horloge dynamique : Duck Hunt (8 bits).** Désormais **28 thèmes** disponibles.
- **🔁 Rétrocompatible :** Un texte envoyé sans effet (Home Assistant, anciennes versions de la PWA) continue de défiler comme d'habitude.

> ⚠️ **Lors de la mise à jour depuis des versions antérieures à la v3.1.4 :** à partir de cette version, le schéma de partition *Minimal SPIFFS* est utilisé (1,9 Mo pour l'application avec OTA) et le firmware ne rentre plus dans l'ancien espace. Il ne peut pas être installé par OTA : réinstallez-le depuis l'installateur Web. Les données enregistrées dans la mémoire interne seront effacées (playlist active, paramètres de minuterie) ; la configuration et les GIFs sur la carte SD sont conservés. Si vous possédez déjà la version v3.1.4 ou v3.1.5... vous pouvez passer à la v3.1.9 par OTA.

Pour le détail des versions antérieures (marqueurs GIF en Arcade, reconnexion WiFi, IP dans le menu OSD...), consultez l'[Historique des modifications](#-historique-détaillé-des-modifications-v300--v319).

---

## 🚀 Guide rapide (premiers pas)

S'il s'agit de votre première installation de Retro Pixel LED Lite, voici la méthode la plus rapide :

1. **Flashez le firmware** avec l'[installateur web](#1--programmer-lesp32-web-installer) — vous avez seulement besoin de Chrome ou Edge, rien à installer sur le PC.
2. **Préparez la carte MicroSD** en FAT32 avec le [contenu du dossier `Contenido SD`](#2--préparation-de-la-carte-sd).
3. **Vérifiez `config.ini`** selon vos préférences (fuseau horaire, ville pour la météo...) — [référence complète](#3--configuration-via-configini). Vous pouvez laisser le WiFi vide : le panneau vous le demandera depuis votre smartphone au premier démarrage.
4. **Allumez le panneau.** S'il n'a pas de réseau configuré, ouvrez le [portail WiFi](#-portail-wifi-et-accès-par-nom-mdns) : connectez votre smartphone au réseau affiché à l'écran et sélectionnez votre WiFi. Il synchronisera ensuite l'heure, chargera vos GIFs et sera prêt. ✨
5. *(Optionnel)* Installez la [PWA](#-pwa--application-de-contrôle-à-distance) pour le contrôler depuis votre smartphone, ou [intégrez-le à Home Assistant](#-intégration-home-assistant-guide-complet) si vous utilisez la domotique.
6. *(Optionnel)* Si vous utilisez Batocera, Recalbox, RetroBat ou ReplayOS, suivez le [guide d'intégration Arcade](#️-intégration-arcade-batocera-recalbox-retrobat-ou-replayos) pour afficher des marqueurs dynamiques.

Le reste de ce document constitue la référence détaillée de chaque fonction — il n'est pas nécessaire de tout lire pour commencer. 🙂

---

## 🎛️ Fonctionnalités principales

Cette section résume **ce que fait** chaque partie du système. Pour les étapes d'installation, rendez-vous à la section [⚙️ Installation et configuration](#️-installation-et-configuration).

### 🖥️ Menu OSD (navigation intelligente)

Le système se contrôle à l'aide d'un **bouton unique** (ou de la télécommande IR), avec une logique de pression qui s'adapte au contexte du menu :

- **Pression courte :**
  - **Dans les menus :** déplacer le curseur / naviguer vers le bas.
  - **En mode veille :** réveil immédiat du panneau (wake-up).
- **Pression prolongée :**
  - **Action générale :** entrer dans les sous-menus ou confirmer la sélection.
  - **Dans la configuration du temps (minuteur) :** soustrait **-5 minutes** à la valeur actuelle.
- **Pression très longue (> 4 sec) :**
  - **Override manuel :** force l'extinction (mode veille), bloquant le minuteur jusqu'au prochain cycle.
- **Maintenir la pression continue :**
  - **Dans la configuration du temps (minuteur) :** incrémente automatiquement **+5 minutes** en boucle tant que la pression est maintenue.

```text
🏠 MENU PRINCIPAL
├── 📂 Playlists
│   ├── 📄 Favoris
│   ├── 📄 Arcade
│   ├── 📄 ...
│   └── 🔙 Retour
├── 📂 Lecture
│   ├── 🖼️ Mode: [GIFs / Horloge]
│   ├── 🔀 Aléatoire: [OUI / NON]
│   ├── 🕹️ Arcade: [OFF / Batocera / Recalbox / ReplayOS / RetroBat]
│   └── 🔙 Retour
├── ☀️ Luminosité
│   └── Luminosité: [5% - 100%]
├── 📶 WiFi: [ON / OFF]
│   ├── 🔄 Activer: [OUI / NON]
│   ├── ➕ Ajouter réseau Wifi
│   ├── 📱 Contrôle APP: [OUI / NON]
│   ├── 🏷️ IP: [192.168.1.117]
│   ├── 🔎 Afficher IP: [OUI / NON]
│   └── 🔙 Retour
├── 🕒 Horloge : [ON / OFF]
│   ├── 🔄 Activer : [OUI / NON]
│   ├── 🎨 Type : [Lite / Dynamique]
│   ├── 🖼️ Toutes les : [1...20] GIFs
│   ├── ⏳ Durée : [5...30] s
│   ├── 📟 Lite
│   │   ├── 🔤 Style d'horloge : [Matrix, Solid, Rainbow, Pulse, Gradient]
│   │   ├── 🎨 Couleur : [Blanc, Rouge, Vert, Bleu, Jaune, Cyan, Magenta, Orange, Rose]
│   │   ├── ⬛ Arrière-plan : [Noir,.....]
│   │   ├── 📍 Position : [Centre, Gauche, Droite]
│   │   ├── ✨ Transition : [OUI / NON]
│   │   └── 🔙 Retour
│   ├── 🎞️ Dynamique
│   │   ├── 🎭 Thème : [Mario, Sonic, Back to Future, Dragon Ball....]
│   │   ├── 🔀 Mode : [Fixe, Aléatoire, Rotation]
│   │   ├── ⏱️ Rotation : [5, 15, 30, 60, 120]
│   │   └── 🔙 Retour
│   └── 🔙 Retour
├── 💬 Texte: [ON / OFF]
│   ├── 🔄 Activer: [OUI / NON]
│   ├── 🖼️ Toutes les: [OFF, 2...10] GIFs
│   ├── ⏳ Durée: [5...30] s
│   ├── 🎨 Couleur: [Blanc, Rouge, Vert, Bleu, Jaune, Cyan, Magenta, Orange, Rose]
│   ├── ⏱️ Pas: [10, 20, 30, 50, 80, 120] ms
│   ├── 🔤 Police: [Bold, Light, Regular, SemiBold]
│   ├── ✨ Effet: [Défilement, Montée, Lettres, Fondu, Pluie]
│   ├── ⏸️ Pause: [1, 2, 3, 5] s
│   └── 🔙 Retour
├── 🌡️ Météo: [ON / OFF]
│   ├── 🔄 Activer: [OUI / NON]
│   └── 🔙 Retour
├── 🕒 Minuteur: [ON / OFF]
│   ├── 🔄 Activer: [OUI / NON]
│   ├── ⏳ ON: [00:00 à 24:00]
│   ├── ⏳ OFF: [00:00 à 24:00]
│   └── 🔙 Retour
├── ⚙️ Paramètres avancés
│   ├── ⚡ Vitesse I2S: [8, 10, 16, 20MHz]
│   ├── 🔄 Rafraîchissement: [30, 60, 90, 120Hz]
│   ├── 🐢 Délai GIF: [75, 100, 125, 150, 200]%
│   ├── 🖼️ Buffer: [OUI / NON]
│   ├── 👻 AntiGhost: [1, 2, 3, 4]
│   ├── 🚀 Lecture SD: [4, 10, 20, 25MHz]
│   ├── 🔁 ClkPhase: [ON / OFF]
│   ├── 🧩 Driver: [SHIFTREG, FM6124, FM6126A, ICN2038S, MBI5124, SM5266P, DP3246]
│   ├── 🎮 Mappage télécommande IR: [On, Off, Menu, Valider, Haut, Bas, Brillo+, Brillo-]
│   ├── ⚠️ Réinitialisation
│   └── 🔙 Retour
├── 🚀 Mise à jour
│   ├── 🔄 Chercher OTA
│   ├── 🔤 Télécharger langues
│   └── 🔙 Retour
├── 📂 Explorateur SD
│   ├── 🔄 Démarrer FTP
│   └── 🔙 Retour
├── 🌐 Langue
│   ├── [ES] Español
│   ├── [EN] English
│   ├── [FR] Français
│   ├── ...
│   └── 🔙 Retour
├── 💾 Sauvegarder
└── 🔙 Quitter
```

---

### 📱 PWA — Application de contrôle à distance

**[👉 Installer ou tester Retro Pixel LED Control](https://fjgordillo86.github.io/RetroPixelLED-Lite/control/)** *(Android et PC)* · Sur iPhone, iPad ou Mac, ouvrez `http://retropixel.local/` ([voir comment](#️-installation-et-configuration-de-la-pwa)).

Application web moderne pour contrôler le panneau depuis n'importe quel appareil (mobile, tablette, ordinateur) connecté au même réseau. Ne nécessite aucun serveur externe et fonctionne sur le réseau local. Il y a **deux façons de l'utiliser** :

| | 🌍 GitHub Pages (HTTPS) | 💾 Depuis la carte SD du panneau (HTTP) |
| :--- | :--- | :--- |
| **Adresse** | `https://fjgordillo86.github.io/RetroPixelLED-Lite/control/` | `http://retropixel.local/` ou `http://IP/` |
| **Android et PC** | ✅ | ✅ |
| **iPhone, iPad et Mac (Safari)** | ❌ Safari bloque `http://` depuis une page `https://` | ✅ |
| **Installable et hors ligne** | ✅ (service worker) | ❌ Sans HTTPS, pas de service worker ; sur iOS, il s'ajoute à l'écran d'accueil comme raccourci |
| **Mise à jour** | Automatique | Bouton **METTRE À JOUR L'INTERFACE** (🔄) |
| **IP du panneau** | Vous la saisissez (⚙) | Automatique |
| **Paramètres enregistrés** | Indépendants | Indépendants (chaque adresse enregistre les siens) |

https://github.com/user-attachments/assets/f5231448-7862-4476-901e-ac25ac7f4248

L'interface est divisée en **7 sections** :

**1️⃣ Page d'accueil (Home)**
- **☀️ Contrôle de la luminosité :** curseur 0–100 % avec application instantanée, sans redémarrage.
- **🎛️ Sélecteur de mode :** GIF, Horloge ou Texte en temps réel.
  - **Mode GIF :** playlist active + bouton de lecture aléatoire.
  - **Mode Horloge :** sélecteur *Horloge Lite / Dynamique*. Lite : styles, couleurs (palette + RVB libre), arrière-plan et position. Dynamique : grille de thèmes avec miniatures, filtres Films, Anime, 8/16 bits et modes Fixe, Aléatoire, Rotation. En mode Aléatoire et Rotation, chaque cadran se coche ou se décoche d'un simple toucher pour choisir ceux qui participent. *(nouveau dans la v3.1.8)*
  - **Mode Texte :** aperçu en direct de la matrice pendant la saisie, avec couleur, police, vitesse et **effet d'entrée**.
- **🔌 État de la connexion :** indicateur visuel (vert/rouge) du Wi-Fi.

**2️⃣ Minuteur ⏰**
- Activer/désactiver via un interrupteur.
- Heure d'allumage et d'extinction (format 24 h).
- Bouton d'allumage/extinction manuel immédiat (forçage / override).
- État actuel : allumé (✓ vert) ou en veille (● gris).

**3️⃣ Mode texte**
- Aperçu de la matrice 26×7 en temps réel pendant la saisie.
- Sélecteur de couleur : palette de 9 couleurs + sélecteur hexadécimal personnalisé.
- **Sélecteur de police :** `Bold`, `SemiBold`, `Regular`, `Light` — *(nouveau dans la v3.1.2)*.
- Contrôle de la vitesse : curseur 5–200 ms/pas avec aperçu en direct.
- **Effet d'entrée :** Défilement, Montée, Lettre par lettre, Fondu ou Pluie, avec une **pause** de 1 à 15 s entre l'entrée et la sortie. Pour les textes longs, le contenu est découpé par mots en pages. L'aperçu continue d'afficher le défilement. *(nouveau dans la v3.1.8)*.
- Boutons « ▶ Envoyer » et « ■ Stop ».
- **Texte entre les GIFs :** le dernier texte envoyé peut être intercalé entre les GIFs (voir *Paramètres → Texte défilant*) et il est conservé après un redémarrage. *(nouveau dans la v3.1.9)*

**4️⃣ Mise à jour 🔄**
- **OTA du firmware :** vérifie GitHub et met à jour automatiquement si une nouvelle version est disponible.
- **Alerte de nouvelle version :** un point ambre sur l'icône 🔄 indique qu'une nouvelle version est disponible ; l'ouverture de la fenêtre modale affiche la version et ses nouveautés. *(nouveau dans la v3.1.5)*
- **Téléchargement des langues :** récupère les fichiers `.json` depuis GitHub vers `/idiomas` sur la carte SD.
- **Interface web (uniquement lorsque vous ouvrez la PWA depuis la carte SD) :** bouton **METTRE À JOUR L'INTERFACE** ; télécharge `index.htm.gz` depuis GitHub vers `/web` sur la carte SD. Un point ambre sur 🔄 signale l'arrivée d'une nouvelle interface. *(nouveau dans la v3.1.7)*

**5️⃣ Paramètres 🛠**

Édition à distance de `config.ini`, organisée en 9 sections : Wi-Fi (SSID, mot de passe, afficher l'IP au démarrage, fuseau horaire), Matériel (nombre de panneaux, ordre des couleurs RVB/RBG/GBR, luminosité, vitesse I2S, taux de rafraîchissement, mise en mémoire tampon, anti-rémanence, puce driver et phase de l'horloge), GIF (délai entre les images), Fichiers (activer l'explorateur de la SD), Arcade (Batocera, Recalbox, ReplayOS ou aucun), Texte défilant (activer, intervalle et durée entre les GIFs), Horloge (actif, transition par particules, intervalle, durée, style, couleur), Météo (activer, ville, clé API, intervalle, texte sur l'horloge) et Langue (ES, EN, FR...).

Redémarrage automatique après enregistrement, uniquement si la modification l'exige.

**6️⃣ À propos ℹ️** *(nouveau en v3.1.5)*

S'ouvre depuis le lien "ℹ À propos" en bas de l'écran principal.
- **Versions :** de la PWA et du firmware du panneau, avec alerte si une nouvelle version est disponible.
- **Crédits :** créateur (`fjgordillo86`), licence MIT et lien vers le code source.
- **Diagnostic en direct :** mémoire libre, dernier redémarrage, signal WiFi, carte SD, CPU et utilisation de la partition du firmware, avec bouton pour **copier le rapport** et l'joindre en cas de problème.

**7️⃣ Fichiers 📁** *(nouveau dans la v3.1.9)*

Explorateur de la carte SD, depuis le bouton 📁 de l'en-tête.
- **Parcourir** les dossiers (50 par 50, avec « charger plus »), **télécharger** des fichiers, **téléverser** un ou plusieurs fichiers avec un pourcentage de progression (jusqu'à 16 Mo chacun), **supprimer** des fichiers ou des dossiers vides et **créer des dossiers**.
- **Téléverser un `config.ini` :** l'ancien est conservé sous le nom `config.ini.bak` et le panneau redémarre pour appliquer le nouveau.
- **Désactivé par défaut :** activez-le dans *Paramètres → Fichiers* ou avec `EXPLORADOR_ENABLE=1`.
- ⚠️ **Sécurité :** le panneau n'a pas de mot de passe. Lorsque l'explorateur est activé, tout appareil de votre réseau local peut voir, téléverser et supprimer des fichiers de la carte SD, y compris `config.ini` (qui contient le mot de passe WiFi). Ne l'activez que sur un réseau de confiance.
- Pendant un gros téléversement ou téléchargement, le panneau suspend la lecture quelques secondes.

#### ⚙️ Installation et configuration de la PWA

**Option A — Android et PC (GitHub Pages) :**

1. Ouvrez <https://fjgordillo86.github.io/RetroPixelLED-Lite/control/> depuis votre appareil.
2. Touchez l'icône de connexion (⚙) et saisissez le nom du panneau (`retropixel.local`) ou son IP locale (ex. `192.168.1.117`). Si le nom est introuvable sur votre appareil, la PWA vous proposera d'utiliser la dernière IP connue.
3. *(Facultatif)* Installez-la comme application : Chrome/Edge le propose généralement automatiquement ; sinon, allez dans le menu (⋮) → « Installer l'application ».
4. C'est prêt — elle apparaît comme une application normale, sans avoir à saisir d'URL à chaque fois. 🎉

**Option B — iPhone, iPad, Mac et tout appareil (depuis la carte SD du panneau) :**

1. Copiez sur la carte SD le dossier `web` depuis [Contenido SD](https://github.com/fjgordillo86/RetroPixelLED-Lite/tree/main/Contenido%20SD) (il contient `index.htm.gz`). Si vous ne le faites pas, ce n'est pas grave : le panneau vous proposera de la télécharger (étape 3).
2. Avec l'appareil connecté au même Wi-Fi, ouvrez `http://retropixel.local/` (ou `http://IP/`) dans Safari. Utilisez **http**, pas https.
3. Si vous voyez la page « Interface non installée », appuyez sur **Télécharger l'interface** : le panneau redémarre, la télécharge depuis GitHub et la page se recharge toute seule. Nécessite un Wi-Fi avec accès à Internet et la carte SD insérée.
4. Sur iOS : bouton Partager → **Sur l'écran d'accueil**. Elle s'ouvre comme une application, mais sans mode hors ligne.
5. Pour la mettre à jour : 🔄 → **METTRE À JOUR L'INTERFACE** (un point ambre apparaît lorsqu'une nouvelle version est disponible).

> [!NOTE]
> - Fonctionne uniquement tant que vous êtes sur le même réseau que le panneau.
> - Si `.local` ne fonctionne pas sur votre appareil, utilisez l'adresse IP.
> - Les miniatures des horloges dynamiques sont chargées depuis GitHub Pages, votre appareil a donc besoin d'une connexion Internet.

#### 📝 Prérequis

- Le panneau doit se trouver sur le même réseau WiFi que votre appareil.
- `CONFI_APP_ENABLE=1` dans le panneau, afin de pouvoir le contrôler depuis l'application.
- `TEXT_ENABLE=1` pour permettre l'envoi de messages.
- `EXPLORADOR_ENABLE=1` pour utiliser l'explorateur de fichiers de la carte SD (désactivé par défaut).
- Connexion Internet sur le panneau pour l'OTA et les langues (accès sortant vers GitHub).
- Les langues sont téléchargées une fois, puis fonctionnent hors ligne.
- Pour utiliser la PWA depuis la carte SD : `index.htm.gz` dans `/web` sur la carte SD (copié manuellement ou via le bouton **Télécharger l'interface**).

---

### 🏠 Home Assistant

Contrôle complet depuis votre tableau de bord Home Assistant via l'**API REST locale** — sans cloud, sans dépendre d'Internet. Permet de :
- 🟢 **Allumer / Éteindre** le panneau avec un `switch`.
- 📊 **Consulter l'état actuel** (mode actif, playlist en cours de lecture, etc.).
- 🔄 **Changer de mode** (Horloge / GIF) et de **playlist** instantanément.
- 💬 **Envoyer du texte défilant** en choisissant la couleur, la vitesse et la **police** depuis le tableau de bord.

Consultez le [guide complet d'intégration avec Home Assistant](#-intégration-home-assistant-guide-complet) plus bas, incluant le fichier `.yaml` prêt à être copié.

---

### 🕹️ Mode Arcade (Batocera, Recalbox, RetroBat & ReplayOS)

Transforme le panneau en une enseigne/marqueur dynamique qui réagit à votre jeu en cours, avec deux voies de synchronisation : scripts locaux (**Batocera / Recalbox / RetroBat**) ou surveillance native par réseau (**ReplayOS**).

Affiche automatiquement :
1. **Marqueur du jeu :** image `.bmp` 24 bits, ou un **GIF animé** s'il en existe un pour ce jeu — y compris des séquences de plusieurs GIFs joués les uns après les autres en boucle.
2. **Logo du système :** image `.bmp` lorsque vous naviguez dans les systèmes.

S'active depuis `Menu → Lecture → Arcade`. Le guide d'installation complet se trouve dans la section [Intégration Arcade](#️-intégration-arcade-batocera-recalbox-retrobat-ou-replayos).

---

### 🕒 Horloge et Météo

- **Horloge Lite :** 10 styles (Solid, Aurora, Rainbow, Gradient, Fuego, Glitch, Latido, Destello...) et 9 couleurs, avec transition de particules. Prend en charge l'image de fond et la position. Interrompt la galerie toutes les *x* GIFs pour l'afficher pendant *x* secondes.
- **Horloge dynamique :** thèmes animés, voir [Horloges dynamiques](#️-relojes-dinámicos).

### 🎞️ Horloges dynamiques

Chaque thème est une petite scène animée avec l'heure intégrée. Il se sélectionne depuis la PWA (`Home → Horloge → Dynamique`) ou le menu OSD (`Menu → Horloge → Dynamique`) et tout réside dans le firmware : aucune carte SD requise.

<details>
<summary>🕹️ <b>8 bits</b></summary>

| | | |
|:-:|:-:|:-:|
| ![Mario](../docs/img/relojes/Mario.gif)<br>**Mario** | ![Luigi](../docs/img/relojes/Luigi.gif)<br>**Luigi** | ![Peach](../docs/img/relojes/Peach.gif)<br>**Peach** |
| ![Space Invaders](../docs/img/relojes/SpaceInvaders.gif)<br>**Space Invaders** | ![Pac-Man](../docs/img/relojes/Pacman.gif)<br>**Pac-Man** | ![Tetris](../docs/img/relojes/Tetris.gif)<br>**Tetris** |
| ![Zelda](../docs/img/relojes/Zelda.gif)<br>**Zelda** | ![Donkey Kong](../docs/img/relojes/DonkeyKong.gif)<br>**Donkey Kong** | ![Bubble Booble](../docs/img/relojes/BubbleBooble.gif)<br>**Bubble Booble** |
| ![Duck Hunt](../docs/img/relojes/DuckHunt.gif)<br>**Duck Hunt** |

</details>

<details>
<summary>🎮 <b>16 bits</b></summary>

| | | |
|:-:|:-:|:-:|
| ![Sonic](../docs/img/relojes/Sonic.gif)<br>**Sonic** | ![Mega Man X](../docs/img/relojes/MegaManX.gif)<br>**Mega Man X** | ![Bomberman](../docs/img/relojes/Bomberman.gif)<br>**Bomberman** |
| ![Streets of Rage](../docs/img/relojes/StreetsOfRage.gif)<br>**Streets of Rage** | ![Street Fighter](../docs/img/relojes/StreetFighter.gif)<br>**Street Fighter** | ![Castlevania](../docs/img/relojes/Castlevania.gif)<br>**Castlevania** |
| ![Chrono Trigger](../docs/img/relojes/ChronoTrigger.gif)<br>**Chrono Trigger** | ![Metal Slug](../docs/img/relojes/MetalSlug.gif)<br>**Metal Slug** |

</details>

<details>
<summary>🖼️ <b>Anime</b></summary>

| | | |
|:-:|:-:|:-:|
| ![Dragon Ball](../docs/img/relojes/DragonBall.gif)<br>**Dragon Ball** | ![Naruto](../docs/img/relojes/Naruto.gif)<br>**Naruto** | ![One Pice](../docs/img/relojes/OnePice.gif)<br>**One Pice** |
| ![Pokemon](../docs/img/relojes/Pokemon.gif)<br>**Pokemon** |

</details>

<details>
<summary>🎬 <b>Películas</b></summary>

| | | |
|:-:|:-:|:-:|
| ![Terminator](../docs/img/relojes/Terminator.gif)<br>**Terminator** | ![Regreso al Futuro](../docs/img/relojes/BackToFuture.gif)<br>**Regreso al Futuro** | ![Matrix](../docs/img/relojes/Matrix.gif)<br>**Matrix** |
| ![Star Wars](../docs/img/relojes/StarWars.gif)<br>**Star Wars** | ![Jurassic Park](../docs/img/relojes/JurassicPark.gif)<br>**Jurassic Park** | ![Ghostbusters](../docs/img/relojes/Ghostbusters.gif)<br>**Ghostbusters** |

</details>

**Modes de sélection :** Thème fixe, **Aléatoire** (un thème différent à chaque fois) ou **Rotation** (défilement dans l'ordre).

**Choisir les cadrans participants** *(nouveau dans la v3.1.8)* : Dans les modes Aléatoire et Rotation, la PWA affiche tous les cadrans avec un compteur de cadrans actifs (par exemple, `17 / 28 actifs`). Touchez un cadran pour le cocher ou le décocher ; les cadrans décochés apparaissent grisés/atténués. Les filtres 8/16 bits, Anime et Films permettent de les localiser. Au moins un cadran reste toujours sélectionné. La sélection est enregistrée dans `DYN_MASK` et n'affecte pas le mode Fixe.

- **Météo :** avec une clé API gratuite d'OpenWeatherMap, affiche la température et l'icône météo au-dessus de l'horloge, accompagnées d'un message personnalisable (`WEATHER_MSG`). Voir [comment obtenir votre clé API](#5--comment-obtenir-votre-clé-api-météo).

---

### ⏰ Minuteur

Allumage/extinction programmés par horaire, avec possibilité de débrayage manuel (override) depuis le bouton physique ou la PWA. Un appui sur le bouton annule l'automatisme jusqu'au prochain cycle programmé.

---

### 🌐 Multi-langue

Système de **dictionnaires dynamiques** : la langue ne réside PAS en permanence dans la RAM ; elle est chargée uniquement lors de l'entrée dans le menu et libérée à la sortie — le moteur de GIFs conserve ainsi toute la mémoire disponible.

- **Emplacement :** `/idioma/` sur la carte SD. Le nom du fichier (sans extension) correspond à ce qui apparaît dans le menu : `/idioma/FR.json` → "FR".
- **Structure du JSON :** blocs `MENU`, `SUBMENU_XXX`, `ESTADOS`, `CONFIG_INI`.
- **Règles critiques :**
  - 🚫 Pas d'accents ni de caractères spéciaux non-ASCII (utilisez des caractères standard).
  - 📏 Maximum 21 caractères pour les étiquettes de sous-menu, pour garantir le centrage sur 128px.
  - 🔡 Incluez les deux-points et l'espace si vous souhaitez qu'ils s'affichent (ex: `"modo": "Mode: "`).
  - 💾 Enregistrez au format UTF-8 sans BOM.
- **Téléchargement à distance :** depuis la PWA ou le menu OSD (`Mise à jour → Télécharger langues`), directement depuis GitHub, sans retirer la carte SD.
- **Portail WiFi :** ses textes (panneau et web) sont intégrés au firmware en ES, EN et FR, selon la variable `LANGUAGE` ; toute autre langue affichera l'anglais. Ils n'utilisent pas ces fichiers JSON.
- **Nouvelles clés en v3.1.5 :** le bloc `SUBMENU_WIFI` inclut `anadir_red`, `portal_abriendo` et `portal_reinicio`. Si vous maintenez votre propre fichier de langue, ajoutez-les ; tant qu'elles manquent, le menu affichera le texte en espagnol pour ces clés.

---

### 📂 Serveur FTP

Serveur de fichiers sans fil pour la maintenance sans extraction de la carte MicroSD.

> [!IMPORTANT]
> Conçu pour **`config.ini`**, les fichiers de langue (`.json`) et les **playlists** (`.txt`) — non recommandé pour transférer des collections complètes de GIFs, la vitesse étant limitée par rapport à un lecteur de carte physique.

**Activation :** `Menu OSD → Explorateur SD → Démarrer FTP`. Le panneau stoppe la lecture des GIFs et affiche son adresse IP.

**Client recommandé — FileZilla :**

| Paramètre | Valeur |
| :--- | :--- |
| Protocole | FTP simple (non sécurisé) |
| Serveur/Hôte | IP affichée sur le panneau |
| Utilisateur / Mot de passe | `admin` / `admin` |
| Port | `21` |
| Connexions simultanées | 1 (limitation activée) |
| Limite de téléchargement/envoi | 20 KiB/s |

Vous pouvez également le monter comme un emplacement réseau dans l'Explorateur Windows (`ftp://<IP>`, utilisateur `admin`) — bien que lors des tests, FileZilla se soit révélé plus fiable.

**Consignes de sécurité :** le panneau ne lit pas de GIFs tant que le FTP est actif (tout le CPU est alloué au transfert). Pour quitter, appuyez sur le bouton physique ou sur la touche "Valider" de la télécommande. Ne coupez pas l'alimentation pendant l'édition d'un fichier via FTP.

Voir le [guide étape par étape avec captures](#-explorateur-sd-ftp--détail) plus bas.

---

### 🔄 Mise à jour OTA

Sans avoir besoin de connecter le panneau au PC :
1. WiFi configuré et actif (dans `config.ini` ou via le [portail WiFi](#-portail-wifi-et-accès-par-nom-mdns)).
2. La PWA vous avertit lorsqu'une nouvelle version est disponible : point ambre sur 🔄, avec la version disponible et ses nouveautés.
3. `Menu OSD → Mise à jour → Chercher OTA` (ou le bouton dans la PWA).
4. Le système télécharge le firmware depuis GitHub et redémarre automatiquement. 🔃

> [!WARNING]
> Ne débranchez pas l'alimentation pendant la mise à jour.

---

### 📶 Portail WiFi et accès par nom (mDNS)

Connectez le panneau à votre réseau **sans éditer `config.ini`** ni retirer la carte MicroSD, et retrouvez-le à tout moment à l'adresse `retropixel.local`.

**Quand le portail s'ouvre-t-il :**
- `Menu OSD → WiFi → Ajouter réseau` — pour changer de routeur ou de mot de passe quand vous le souhaitez.
- **Automatiquement** au démarrage, si `WIFI_ENABLE=1` et que `SSID` est vide dans `config.ini` (première installation).

**Étape par étape :**
1. Le panneau affiche son propre réseau : `WiFi: RetroPixel-LED`, `Pass:` (8 chiffres aléatoires, différents à chaque fois) et `IP: 192.168.4.1`.
2. Connectez votre smartphone à ce réseau. La page de configuration s'ouvre automatiquement ; sinon, naviguez vers `192.168.4.1`.
3. Appuyez sur votre réseau dans la liste (ou saisissez le nom s'il est masqué), entrez le mot de passe et appuyez sur **Connecter**.
4. Le panneau teste la connexion (jusqu'à 15 s). S'il se connecte, il enregistre les données dans `config.ini`, affiche son IP et `retropixel.local`, puis redémarre. En cas d'échec, il affiche `NO CONECTA` et vous permet de réessayer.

**Pour quitter sans sauvegarder :** bouton **Annuler** de la page web, touche **OK** de la télécommande IR ou le bouton physique. En l'absence d'interaction, le portail se ferme automatiquement au bout de 5 minutes.

> [!NOTE]
> - Nécessite la carte SD présente, car la configuration réseau est enregistrée dans `config.ini`.
> - L'ESP32 fonctionne uniquement avec les réseaux **2,4 GHz**.
> - Les textes s'affichent en espagnol ou en français si `LANGUAGE` est réglé sur `ES` ou `FR` ; pour toute autre langue, l'anglais est utilisé.
> - Pour économiser de la mémoire, le panneau démarre sans *Double Buffer* tant que le portail est ouvert. Votre paramètre initial est restauré après sauvegarde.

**Accès par nom (mDNS) :** lorsque le WiFi est actif, le panneau répond à l'adresse **`http://retropixel.local`**. Dans la PWA, saisissez `retropixel.local` au lieu de l'IP ; si votre appareil ne résout pas le nom, la PWA vous proposera de revenir à la dernière IP connue.

> [!TIP]
> `.local` fonctionne sous Windows 10/11, macOS, iOS et Linux. Certains appareils Android et certains réseaux (invités, VLAN, routeurs filtrant le multicast) ne le résolvent pas : dans ce cas, utilisez l'adresse IP.

**Diagnostic :** `http://retropixel.local/diag` renvoie un objet JSON contenant la mémoire libre et minimale, le motif du dernier redémarrage, le signal WiFi, la carte SD et l'utilisation de la partition du firmware. Il s'agit des mêmes données que celles affichées sur la page **À propos** de la PWA.

---

## ⚙️ Installation et configuration

### 1. 🚀 Programmer l'ESP32 (Web Installer)

Installez cette version sans rien installer sur votre PC :

**[👉 Ouvrir l'installateur web de Retro Pixel LED Lite](https://fjgordillo86.github.io/RetroPixelLED-Lite/)**

1. Utilisez un navigateur compatible (**Google Chrome** ou **Microsoft Edge**).
2. Connectez votre ESP32 en USB.
3. Appuyez sur **"Install"** et sélectionnez le port COM correspondant.
4. **Important :** cochez **"Erase device"** pour un nettoyage complet de la mémoire et éviter les erreurs de fragmentation.

> 💡 **Votre ESP32 n'est pas reconnu ?** Si aucun port COM n'apparaît, installez les pilotes du composant USB de votre carte :
> - **Puce CP2102 :** [Pilotes Silicon Labs](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)
> - **Puce CH340/CH341 :** [Pilotes SparkFun](https://learn.sparkfun.com/tutorials/how-to-install-ch340-drivers/all)

### 2. 📂 Préparation de la carte SD

Formatez votre carte MicroSD en **FAT32** et ajoutez tout le contenu du dossier [Contenido SD](https://github.com/fjgordillo86/RetroPixelLED-Lite/tree/main/Contenido%20SD) à la racine :

```text
/ (Racine de la carte SD)
├── gifs/                        <-- Vos dossiers contenant les GIFs (Arcade, Consoles, etc.)
├── idioma/                      <-- Fichiers .json avec les textes traduits.
│   ├── ES.json
│   ├── EN.json
│   └── FR.json
├── web/                         <-- PWA servie depuis le panneau (pour iOS et Mac).
│   └── index.htm.gz
├── playlists/                   <-- Listes générées par le script "Generador de Playlists".
│   ├── Arcade.txt
│   ├── Computers.txt
│   ├── Consolas.txt
│   └── Todos.txt
├── config.ini                   <-- Configuration du WiFi et du panneau.
└── Generador de Playlists.bat   <-- Script Windows pour générer les playlists.
```

> [!IMPORTANT]
> Si vous ajoutez, supprimez ou déplacez des GIFs dans `/gifs/`, exécutez à nouveau le fichier **Generador de Playlists.bat** pour mettre à jour l'index.

### 3. 📝 Configuration via `config.ini`

Le fichier `config.ini` se trouve dans le dossier [Contenido SD](https://github.com/fjgordillo86/RetroPixelLED-Lite/tree/main/Contenido%20SD) — copiez-le à la racine de la carte SD et ajustez-le selon vos besoins :

```ini
# ============================================================
# 🕹️ RETRO PIXEL LED LITE v3.1.9 - FICHIER DE CONFIGURATION
# ============================================================
# Note: Ne laissez pas d'espaces autour du symbole '='.
# Exemple correct: BRIGHTNESS=40

[WIFI_NTP]
# Configurez votre réseau WiFi. Laissez vide (SSID= et PASS=) pour le configurer depuis votre smartphone via le portail WiFi du panneau
# Si votre mot de passe contient '#', écrivez-le tel quel (seul un '#' précédé d'un espace est considéré comme un commentaire)
WIFI_ENABLE=1
SSID=
PASS=
# Afficher l'IP au démarrage
MOSTRAR_IP=0
# Configurez votre fuseau horaire
TZ=CET-1CEST,M3.5.0,M10.5.0/3

[HARDWARE]
# Nombre de panneaux chaînés
PANEL_CHAIN=2
# Ordre des couleurs du panneau: RGB, RBG ou GBR
COLOR_ORDER=RGB
# Luminosité (0 à 255)
BRIGHTNESS=38
# Vitesse I2S: 0=8MHz, 1=10MHz, 2=16MHz, 3=20MHz (Turbo)
I2S_SPEED=2
# Rafraîchissement minimum (Hz): 30 à 120
REFRESH_MIN=120
# Double Buffer: 0=OFF, 1=ON (Élimine les scintillements)
DOUBLE_BUFF=0
# Anti-Ghosting: 1 à 4 (Augmentez si des rémanences apparaissent)
LATCH_BLANK=1
# Vitesse SD (MHz): 4, 10, 20 ou 25. Réduisez en cas d'erreurs de lecture
SD_SPEED=10
# Phase de l'horloge du panneau: 0=normale, 1=inversée. Essayez de la changer si l'image est décalée ou parasitée
CLKPHASE=0
# Puce driver du panneau: SHIFTREG (par défaut), FM6124, FM6126A, ICN2038S, MBI5124, SM5266P, DP3246
DRIVER=SHIFTREG
# Délai entre les images des GIFs en %: 100 = vitesse réelle, plus élevé = plus lent (75-200)
GIF_DELAY_PCT=150

[LOGIC]
# Mode d'affichage: 0=GIFs, 1=Horloge seule
PLAY_MODE=0
# Active ou désactive la configuration via l'APP: 0=OFF, 1=ON (Nécessite le WiFi)
CONFI_APP_ENABLE=1
# Explorateur de fichiers de la PWA: 0=OFF, 1=ON (tout appareil de votre réseau pourra voir, téléverser et supprimer des fichiers de la SD)
EXPLORADOR_ENABLE=0
# Sélectionnez votre système Arcade: 0=OFF, 1=Batocera, 2=Recalbox, 3=ReplayOS, 4=RetroBat
ARCADE_ENABLE=0
# Active ou désactive le texte défilant: 0=OFF, 1=ON (Nécessite le WiFi)
TEXT_ENABLE=1
# Intervalle: Nombre de GIFs affichés entre chaque affichage du texte (0=jamais). Utilise le dernier texte envoyé depuis la PWA
AUTO_TEXT_INT=0
# Durée: Nombre de secondes d'affichage du texte
TEXT_DURATION=10
# Active ou désactive l'horloge: 0=OFF, 1=ON (Nécessite le WiFi)
CLOCK_ENABLE=1
# Mode de lecture: 0=Séquentiel, 1=Aléatoire
RANDOM_MODE=1
# Intervalle: Nombre de GIFs affichés entre chaque affichage de l'horloge
AUTO_CLOCK_INT=6
# Durée: Nombre de secondes d'affichage de l'horloge
CLOCK_DURATION=30
# Horloge dynamique : 0=OFF (horloge Lite), 1..N=numéro du thème de 1 à 28 (1=Mario)
DYN_CLOCK=23
# Mode de l'horloge dynamique : 0=Fixe (toujours le thème de DYN_CLOCK), 1=Aléatoire, 2=Rotation
DYN_MODE=1
# Minutes entre les changements de thèmes en mode Rotation (DYN_MODE=2) : 1-240
DYN_ROT=5
# Thèmes participant aux modes Aléatoire et Rotation : masque de bits (bit 0 = Mario). 0 = tous
DYN_MASK=0
# Styles : 0=Solid, 1=Aurora, 2=Rainbow, 3=Gradient, 4=Feu (Fuego), 5=Glitch
CLOCK_STYLE=2
# Nom de l'arrière-plan à appliquer à l'horloge, par exemple Mario.bmp
CLOCK_BG=
# Position de l'horloge : 0=Gauche, 1=Centre, 2=Droite
CLOCK_POS=1
# Active la transition de l'horloge vers les GIFs avec une explosion de particules : 0=OFF, 1=ON
TRANSITION_ENABLE=1
# Couleur de l'horloge (-1=CLOCK_COLOR_RGB, 0=Blanc, 1=Rouge, 2=Vert, 3=Bleu, 4=Jaune, 5=Cyan, 6=Magenta, 7=Orange, 8=Rose)
CLOCK_COLOR=6
CLOCK_COLOR_RGB=FF00FF

[WEATHER]
# Active la météo: 0=OFF, 1=ON (Nécessite le WiFi)
WEATHER_ENABLE=1
# Votre ville (Sans espaces, utilisez '+' si nécessaire: Paris,FR ou Lyon,FR)
CITY=Navalmoral+de+la+Mata,ES
# Votre clé API gratuite OpenWeatherMap
API_KEY=xxxxxxxxxxxxxxxxxxxxxxx
# Intervalle de mise à jour météo en MINUTES
WEATHER_INT=60
# Texte affiché au-dessus de l'horloge
WEATHER_MSG=Game Room

[LANGUAGE]
# Indique la langue (Nom du fichier sans .json: ES, EN, FR...)
LANGUAGE=FR

[IR_REMOTE]
# Codes HEX de la télécommande IR (Retro Pixel LED les enregistrera automatiquement via l'OSD)
BTN_ON=F20DFF00
BTN_OFF=E01FFF00
BTN_BRILLO_UP=F609FF00
BTN_BRILLO_DOWN=E21DFF00
BTN_MENU=EA15FF00
BTN_OK=ED12FF00
BTN_SUBIR=E41BFF00
BTN_BAJAR=B34CFF00

[REPLAY_OS]
# Adresse IP assignée à ReplayOS
IP=192.168.1.101
# Token ReplayOS: SYSTEM > INFORMATION > NET CONTROL CODE
TOKEN=xxxxxx

[END]
```

### 4. 🌍 Configuration du fuseau horaire (TZ)

Pour que l'**horloge** et le **minuteur** fonctionnent correctement, la variable `TZ` doit respecter la syntaxe POSIX.

- **France / Espagne (Péninsule) / Italie :** `TZ=CET-1CEST,M3.5.0,M10.5.0/3`
- **Royaume-Uni / Portugal / Îles Canaries :** `TZ=WET0WEST,M3.5.0/1,M10.5.0`

👉 Consultez l'[**outil / base de données ESP32 TZ**](https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv) pour obtenir la chaîne exacte correspondant à votre région.

**Explication du format :** `CET-1CEST` (nom standard, décalage UTC+1, nom d'été) · `M3.5.0` (passage à l'heure d'été : mars, dernière semaine, dimanche) · `M10.5.0/3` (passage à l'heure d'hiver : octobre, dernière semaine, dimanche à 03:00).

### 5. ☁️ Comment obtenir votre clé API météo

1. Rendez-vous sur [OpenWeatherMap.org](https://openweathermap.org/) et créez un compte gratuit.
2. Dans votre profil, accédez à **"My API Keys"**.
3. Générez une nouvelle clé (ex. "RetroPixel").
4. **Important :** l'activation peut prendre entre 30 minutes et 2 heures. Si le panneau affiche "0.0C", patientez un moment. ⏳
5. Copiez-la dans la ligne `API_KEY=` de votre fichier `config.ini`.

**🔍 Vérifier le nom de votre ville :** collez dans votre navigateur l'URL `http://api.openweathermap.org/data/2.5/weather?q=VOTRE_VILLE&appid=VOTRE_CLE_API` (en remplaçant les deux valeurs). Un retour JSON avec des données indique que la configuration est correcte ; une erreur 401/404 indique une clé non activée ou un nom de ville incorrect.

---

## 📖 Générateur de playlists (Windows)

Le script `Generador de Playlist v1.0.1.bat` permet de créer des collections personnalisées sans modifier de code. Il est situé dans le dossier [Contenido SD](https://github.com/fjgordillo86/RetroPixelLED-Lite/tree/main/Contenido%20SD).

1. **Préparation :** placez le fichier `.bat` à la racine de votre carte SD, aux côtés du dossier `gifs`.
2. **Exécution :** double-cliquez sur le fichier — une fenêtre d'invite de commandes s'ouvre.
3. **Sélection :** le script liste les sous-dossiers situés dans `/gifs`. Saisissez les numéros séparés par des virgules (ex: `3,4,10`) ou tapez `TODO` pour tout inclure.
4. **Nom :** choisissez le nom de votre liste (ex: `MesFavoris`).
5. **Résultat :** le fichier `playlists/MesFavoris.txt` est créé avec les chemins formatés pour l'ESP32.
6. **Utilisation :** insérez la carte SD ; le système lira la première playlist trouvée. Pour changer de liste, accédez à `Menu OSD → Playlists`. 🎞️

<img width="514" height="565" alt="Script PlayList" src="https://github.com/user-attachments/assets/3c600615-5539-4430-af7b-26cd219fc7fe" />

---

## 🕹️ Intégration Arcade (Batocera, Recalbox, RetroBat ou ReplayOS)

Activez l'option `Menu → Lecture → Arcade` pour que le panneau affiche les marqueurs du jeu ou du système en cours d'utilisation :

```text
🏠 MENU PRINCIPAL
├── 📂 Lecture
│   ├── 🖼️ Mode: [GIFs / Horloge]
│   ├── 🔀 Aléatoire: [OUI / NON]
│   ├── 🕹️ Arcade: [OFF / Batocera / Recalbox / ReplayOS / RetroBat]   <-- ICI
│   └── 🔙 Retour
```

> [!IMPORTANT]
> Pour synchroniser vos ROMs, utiliser le script PC et installer les scripts de communication, consultez le guide détaillé propre à chaque système :
>
> **[👉 Instructions pour Batocera](https://github.com/fjgordillo86/RetroPixelLED-Lite/blob/main/Frances/README_BATOCERA.md)**
>
> **[👉 Instructions pour Recalbox](https://github.com/fjgordillo86/RetroPixelLED-Lite/blob/main/Frances/README_RECALBOX.md)**
>
> **[👉 Instructions pour RetroBat](https://github.com/fjgordillo86/RetroPixelLED-Lite/blob/main/Frances/README_RETROBAT.md)**
>
> **[👉 Instructions pour ReplayOS](https://github.com/fjgordillo86/RetroPixelLED-Lite/blob/main/Frances/README_REPLAYOS.md)**

---

## 🏠 Intégration Home Assistant (guide complet)

Vous pouvez intégrer et contrôler entièrement **Retro Pixel LED Lite** depuis **Home Assistant** via l'API REST locale, sans dépendre du cloud.

Cette intégration vous permet de :
- 🟢 **Allumer / Éteindre** le panneau à l'aide d'un interrupteur (*switch*).
- 📊 **Consulter l'état actuel** (mode actif, playlist en cours, etc.).
- 🔄 **Changer de mode** (Horloge / GIF) et de **playlist** de manière instantanée.
- 💬 **Envoyer des messages texte défilants** en sélectionnant la couleur, la vitesse et la police depuis le tableau de bord.

### 📦 Ajouter la configuration à Home Assistant

Si vous utilisez une structure par paquets (`packages`), enregistrez le fichier `retropixel.yaml` disponible **[ici](https://github.com/fjgordillo86/RetroPixelLED-Lite/tree/main/Home%20Asisstant)** dans le dossier `/config/packages/`. Si vous n'utilisez pas les paquets, collez son contenu dans votre fichier `configuration.yaml`.

> ⚠️ **Important :** remplacez l'adresse IP `192.168.31.210` par celle de votre ESP32, et adaptez les noms des playlists selon votre configuration.

Une carte `entities.yaml` prête à être intégrée à votre tableau de bord est également disponible.

<img width="822" height="1005" alt="Captura HA" src="https://github.com/user-attachments/assets/9294b479-f428-4c68-9fcc-c871ad2e88e4" />

---

## 🧠 Architecture interne / Core Lite

Détails techniques sur le fonctionnement interne du système :

- **📡 Contrôle IR et mappage dynamique :** prise en charge des télécommandes infrarouges avec mappage des fonctions depuis le menu OSD (luminosité, navigation, alimentation, confirmation).
- **📂 Serveur FTP de maintenance :** gestion sans fil du fichier `config.ini` et des playlists sans retirer la carte MicroSD.
- **Anti-Panic RAM Management :** surveillance du *heap* — si le DMA ne peut pas allouer de mémoire après l'utilisation du WiFi, le système bascule en Single Buffer pour garantir la stabilité.
- **Moteur de recherche binaire (Arcade) :** localise les marqueurs parmi des milliers de fichiers en quelques millisecondes en sautant directement à la position sur la SD grâce à des index triés par ordre alphabétique — sans scanner les dossiers.
- **Mémoire adaptative (Single/Double Buffer) :** Double Buffer pour une fluidité optimale dans la lecture des GIFs ; bascule automatique en Single Buffer en mode Arcade lors du chargement de bitmaps haute définition.
- **API HTTP en temps réel :** gestionnaire de commandes pour la synchronisation avec Batocera, Recalbox, ReplayOS et Home Assistant.
- **📶 Portail WiFi intégré :** point d'accès temporaire avec DNS captive portal et serveur web dédié détruit à la fin de l'opération, sans laisser de routes ouvertes sur le réseau. Recherche les réseaux *avant* d'activer le point d'accès, génère une clé aléatoire affichée uniquement sur le panneau et démarre en Single Buffer pour économiser la RAM (la valeur de l'utilisateur est restaurée à la sauvegarde).
- **🏷️ mDNS :** le panneau s'annonce sous le nom `retropixel.local` tant que le WiFi est actif ; la PWA conserve la dernière IP connue comme solution de secours.
- **🩺 Diagnostic `/diag` :** JSON en lecture seule, sans accès à la SD, indiquant la mémoire libre et minimale, la raison du dernier redémarrage, le signal WiFi et l'utilisation de la partition OTA.
- **🧩 Code modulaire :** les routes HTTP sont gérées dans `WebRoutes.ino` et le portail dans `PortalWiFi.ino` (utilisant `PortalPaginas.h` et `PortalTextos.h`).
- **Smart Text Centering :** aligne automatiquement les menus et les états au centre de la matrice (`offset + 64px`), en calculant la largeur de chaque chaîne de caractères.
- **WiFi Stealth Mode :** le WiFi ne s'active que brièvement pour synchroniser l'heure et la météo ; le reste du temps, le système fonctionne **100% hors ligne**, garantissant **0 lag** lors de la lecture.
- **Barre de notifications dynamique :** lorsque la météo est active, l'horloge abaisse sa position (`startY=9`) pour afficher le paramètre `WEATHER_MSG`, l'icône météo et la température.
- **Iconographie avancée (jour/nuit) :** icônes de 8×8 px dessinées sur mesure (Soleil, Lune, Nuages, Pluie, Neige, Orage, Brouillard), adaptées en fonction de l'heure.
- **Système de playlists dynamiques :** prise en charge de plusieurs fichiers `.txt` dans `/playlists/`, permettant de basculer entre des collections thématiques depuis le menu OSD.
- **💬 Texte auto-intercalé :** tous les *x* GIFs, il affiche le dernier texte pendant *x* secondes, avec son effet, puis reprend la lecture. Le message et son style sont conservés dans la mémoire interne.
- **📂 Explorateur de fichiers :** API `/fs/*` (lister, télécharger, téléverser, supprimer, créer un dossier) avec chemins validés, téléversement atomique via un fichier temporaire et activation explicite (`EXPLORADOR_ENABLE`).
- **Interruption automatique par l'horloge :** interrompt la galerie de GIFs tous les *x* GIFs pour afficher l'heure pendant *x* secondes, puis reprend la lecture là où elle s'était arrêtée.
- **Résilience hors ligne :** en l'absence de WiFi, le système ignore la synchronisation et lit immédiatement les GIFs en s'appuyant sur l'horloge interne de la puce.
- **Moteur de rendu Double Buffer :** exploite le DMA de l'ESP32 pour dessiner les images de manière invisible, sans aucun scintillement.

---

## 📜 Historique détaillé des modifications (v3.0.0 → v3.1.9)

| Fonctionnalité | Détail technique | Bénéfice |
| :--- | :--- | :--- |
| **🔧 Bibliothèques et plateforme mises à jour** | Toutes les bibliothèques mises à jour vers leur dernière version et plateforme ESP32 d'Arduino mise à jour vers la **3.3.13**. | **Une base plus actuelle**, avec les correctifs des dépendances. |
| **🧩 `CLKPHASE` et `DRIVER`** | Réglages dans `config.ini`, le menu OSD et la PWA. `DRIVER` remplit à la fois `driver` et `line_decoder` de la bibliothèque de la matrice : `FM6124`, `FM6126A`, `ICN2038S` et `MBI5124` vont dans `driver` ; `SM5266P` définit `line_decoder` ; `DP3246` utilise `driver DP3246` avec `line_decoder TYPE595`. Appliqués à la création du DMA (redémarrage nécessaire). | **Compatibilité avec davantage de panneaux** sans recompiler. |
| **🐢 `GIF_DELAY_PCT`** | La constante devient un réglage (25–400 %) modifiable depuis `config.ini`, l'OSD et la PWA, appliqué à l'image suivante. | **Vitesse des GIFs à votre goût**, sans redémarrage. |
| **📂 Explorateur de fichiers (SD)** | Routes `/fs/list`, `/fs/get`, `/fs/put`, `/fs/del` et `/fs/mkdir` dans `FileExplorer.ino`. Liste paginée, validation des chemins, téléversement vers un fichier temporaire renommé à la fin (limite de 16 Mo ; 16 Ko pour `config.ini`, avec copie `.bak` et redémarrage). Désactivé par défaut (`EXPLORADOR_ENABLE`) : renvoie 403 s'il vaut 0. | **Gérer la SD par WiFi** sans la retirer du panneau. |
| **💬 Texte entre les GIFs** | `AUTO_TEXT_INT` et `TEXT_DURATION`, avec un compteur de GIFs propre. Affiche le dernier texte envoyé, en relançant le défilement ou l'effet à chaque fois. Interrompu à l'ouverture du menu, à la réception d'un nouveau texte ou en veille. S'il coïncide avec l'horloge, l'horloge passe d'abord, puis le texte. | **Messages récurrents** sans les envoyer à la main. |
| **💾 Texte persistant** | Le dernier texte, avec sa couleur, sa vitesse, sa police, son effet et sa pause, est enregistré dans la mémoire interne (`Preferences`, espace `texto-lite`). Seul ce qui change est écrit, et il est chargé au démarrage. | **Le texte survit aux redémarrages.** |
| **🖥️ Sous-menu OSD « Texte »** | Nouvelle entrée du menu principal, après Horloge (14 entrées). *Lecture* ne garde que Mode, Aléatoire et Arcade. | **Toutes les options du texte** au même endroit. |
| **💬 Effets d'entrée du texte** | `POST /texto` accepte `effect` (`scroll`, `rise`, `letters`, `fade`, `rain`) et `pause` (500–30000 ms). Chaque image de l'animation redessine l'écran complet (fonctionne avec et sans `DOUBLE_BUFF`), et rien n'est redessiné pendant la pause. Sans `effect`, le défilement est conservé. | **Messages plus percutants**, sans rien modifier dans Home Assistant ni dans les intégrations existantes. |
| **📄 Texte long paginé** | Si le texte ne tient pas, il est découpé par mots en pages (jusqu'à 24, de 32 lettres maximum chacune), et chacune effectue entrée, pause et sortie. Un mot plus large que le panneau, ou plus de 24 pages, revient au défilement. | **Les effets fonctionnent aussi pour les phrases longues.** |
| **✅ Sélection des cadrans (Aléatoire/Rotation)** | Masque de bits `dynMask` : `DYN_MASK` dans `config.ini`, `dynMask` dans `GET /status` et `POST /control`, et inclus dans la sauvegarde et la restauration des paramètres. Masque vide = tous ; la PWA empêche de décocher le dernier. | **Aléatoire et Rotation uniquement avec vos cadrans préférés.** |
| **🦆 Horloge dynamique Duck Hunt** | Nouveau cadran 8 bits à la fin de `RD_CARAS` (28 thèmes), sans modifier les index enregistrés des précédents. | **Plus de variété** dans les horloges dynamiques. |
| **🍎 PWA depuis la SD (iOS/Mac)** | Le panneau sert `/web/index.htm.gz` depuis la carte SD en HTTP avec `serveStatic` (gzip, `Cache-Control: no-cache`), enregistré en dernier pour ne pas masquer les routes de l'API. La PWA détecte si elle est servie par le panneau (`EN_PANEL`) et utilise des chemins relatifs ainsi que la propre IP du panneau, sans contenu mixte. Même `index.htm` que sur GitHub Pages. | **La PWA fonctionne sur iPhone, iPad et Mac**, sans HTTPS sur l'ESP32. |
| **🌐 Mise à jour de l'interface** | `POST /web/actualizar` active un drapeau dans `Preferences` et redémarre ; dans `setup()` (Wi-Fi actif et sans panneau, avec la RAM libre), il télécharge `index.htm.gz` depuis GitHub vers `.tmp`, le valide (taille, `Content-Length` et en-tête gzip `1F 8B`), conserve l'ancienne version en `.bak` et la restaure en cas d'échec. `GET /web/estado` informe du résultat. | **Mettre à jour l'interface sans retirer la carte SD**, avec l'ancienne version en sauvegarde. |
| **🛟 Page de récupération** | Si `/web/index.htm.gz` n'existe pas, `GET /` renvoie une page minimale avec un bouton pour la télécharger. | **Vous ne perdez jamais l'accès** à l'interface. |
| **🔔 Notification de nouvelle interface** | `version.json` inclut `web` (numéro de l'interface publiée) ; la PWA le compare au sien (`PWA_WEB_NUM`). Point ambre sur 🔄. | **Vous êtes informé des nouvelles interfaces** sans avoir à les chercher. |
| **🎞️ Horloges dynamiques** | Cadrans animés avec des sprites personnalisés intégrés au firmware (`RelojDinamico.h`), sélectionnables depuis la PWA. | **Horloge avec personnalité**, sans carte SD ni configuration supplémentaire. |
| **🗂️ Sélecteur d'horloges (PWA)** | Grille avec miniatures, filtres 8/16 bits et modes Aléatoire/Rotation. | **Choisir des thèmes en deux clics.** |
| **🖼️ Horloge avec fond** | BMP 128×32 dans `/relojes/imagenes`, position gauche/centre/droite, sans scintillement. | **Personnalisation visuelle totale.** |
| **📶 Portail WiFi intégré** | Point d'accès temporaire (`RetroPixel-LED`) avec clé aléatoire affichée à l'écran, DNS captive portal et page web intégrée listant les réseaux triés par puissance de signal. Teste la connexion avant de l'enregistrer dans `config.ini`. S'ouvre depuis `Menu OSD → WiFi → Ajouter réseau` ou automatiquement si `WIFI_ENABLE=1` et `SSID` est vide. Textes en ES/EN/FR intégrés au firmware. | **Connectez le panneau sans éditer de fichiers.** Changer de routeur ne nécessite plus de retirer la carte SD. |
| **🏷️ Accès par nom (mDNS)** | Le panneau s'annonce sous le nom `retropixel.local`. La PWA accepte le nom ou l'IP (`GET /status` inclut désormais `ip`), conserve la dernière IP connue et propose son utilisation si le nom ne se résout pas. | **Indépendance vis-à-vis de l'adresse IP**, qui peut changer selon le routeur. |
| **🔔 Notification de mise à jour** | La PWA compare la version du firmware (`fw` et `fwNum` dans `GET /status`) avec le fichier `version.json` sur GitHub Pages. Point ambre sur 🔄, affichant la version disponible et ses nouveautés (`notes`). | **Soyez informé des nouvelles versions** sans recherche manuelle. |
| **ℹ️ Page "À propos" (PWA)** | Affiche la version de la PWA (lue depuis le cache du service worker) et du firmware, le créateur, la licence et un diagnostic en direct avec bouton de copie du rapport. | **Rapports d'erreurs simplifiés** et visibilité immédiate sur l'état du panneau. |
| **🩺 Endpoint `/diag`** | `GET /diag` : temps de fonctionnement (uptime), heap libre et minimum, plus grand bloc libre, raison du dernier redémarrage, RSSI, taille et vitesse de la SD, CPU et utilisation de la partition OTA. | **Diagnostic de mémoire et de stabilité** sans câble USB. |
| **🔐 Mots de passe WiFi avec `#`** | Dans `config.ini`, pour `SSID` et `PASS`, seul un `#` précédé d'un espace est considéré comme un commentaire. | **Tous les mots de passe fonctionnent**, y compris ceux contenant un `#`. |
| **🛡️ Service worker PWA** | Version unique dans `sw.js` (nom du cache), installation tolérante aux pannes, correspondance exacte des routes (n'intercepte plus les requêtes du panneau) et suppression ciblée de ses propres caches. | **Mises à jour de la PWA plus fiables.** |
| **🕹️ Support RetroBat** | Intégration avec le frontend RetroBat pour la détection et la lecture automatique des GIFs/marqueurs associés aux jeux. | **Expérience arcade dynamique.** Affiche le marqueur du jeu actif lors du changement de titre dans RetroBat. |
| **💾 Vitesse de lecture SD configurable** | Paramètre `SD_SPEED` (4, 10, 20 ou 25 MHz ; 10 par défaut) éditable depuis la PWA, le menu OSD (Paramètres avancés) et `config.ini`. Démarrage en deux phases avec bascule automatique vers une vitesse inférieure si la carte ne répond pas. | **Chargement des GIFs plus rapide** et ajustable selon la qualité de chaque carte SD, sans recompilation. |
| **🎞️ Correctif de vitesse des GIFs** | Suppression du double temps d'attente entre les images (`playFrame` synchronisé + délai propre). Le temps de décodage est désormais déduit du temps d'attente. | **Lecture plus fluide** et fidèle à la vitesse réelle de chaque image du GIF. |
| **🧩 Partitionnement Minimal SPIFFS** | Schéma *Minimal SPIFFS* (1,9 Mo pour l'application avec OTA) au lieu du schéma par défaut de 1,25 Mo. | **Plus d'espace firmware** pour de futures fonctionnalités. Nécessite une réinstallation web depuis les versions antérieures. |
| **🕹️ Support RePlayOS** | Intégration avec le frontend RePlayOS pour la détection et la lecture automatique des GIFs/marqueurs associés aux jeux. | **Expérience arcade dynamique.** Affiche le marqueur du jeu actif lors du changement de titre dans RePlayOS. |
| **⏰ Nouveaux styles d'horloge** | Ajout de nouveaux modes de rendu et visuels sélectionnables pour l'affichage de l'heure. | **Personnalisation esthétique accrue** adaptée à différents environnements. |
| **📡 Mappage IR dans la PWA** | Interface dans la PWA pour capturer, attribuer et enregistrer les codes des touches de la télécommande dans `config.ini`. | **Configuration intuitive de la télécommande IR** désormais accessible depuis la PWA. |
| **🏠 Intégration Home Assistant** | Exposition d'endpoints REST API (`GET /status`, `POST /control`, `/playlist`, `/texto`, `/timer/toggle`) et paquet YAML complet. | **Domotique et automatisation.** Allumez, éteignez, changez de mode, de playlist et envoyez du texte depuis HA. |
| **🔤 Sélection de police pour le texte** | 4 typographies sélectionnables par paramètre (`Bold`, `SemiBold`, `Regular`, `Light`) dans les endpoints HTTP, la PWA et l'intégration REST. | **Personnalisation visuelle** du texte défilant. |
| **🎛️ Panneau de contrôle PWA** | Application web progressive comprenant 5 modules de contrôle et d'édition à distance de `config.ini`. | **Contrôle total depuis n'importe quel appareil**, sans serveur externe. |
| **☀️ Contrôle de la luminosité** | Curseur en temps réel (0-100%), application immédiate. | **Ajustement fluide** selon la luminosité ambiante. |
| **🔤 Texte défilant UTF-8** | Décodeur UTF-8→Latin-1 en temps réel, prise en charge des caractères accentués. | Messages avec caractères accentués sans altération. |
| **🎨 Mode GIF / Horloge / Texte** | Sélecteur de mode sur la page d'accueil de la PWA, sans redémarrage. | Modifications visibles instantanément. |
| **🎞️ Playlists dynamiques** | Changement de playlist en temps réel depuis la PWA. | Basculez entre vos collections sans interrompre la lecture. |
| **⏰ Minuteur intelligent** | Plage horaire programmée, débrayage manuel par bouton ou via la PWA. | Automatisation complète de l'allumage et de l'extinction. |
| **🔄 Mise à jour à distance (OTA + langues)** | Téléchargement du firmware et des langues depuis GitHub sans extraire la carte SD. | Maintenance entièrement sans fil. |
| **⚙️ Paramètres à distance** | Édition à distance du fichier `config.ini` : WiFi, matériel, lecture, météo, langue. | Configuration sans fil intégrale. |
| **💬 Contrôle du texte défilant** | Endpoints HTTP POST + PWA pour la gestion des messages, de la couleur et de la vitesse. | Envoi d'alertes à la volée sans reprogrammation. |
| **💥 Transition de particules** | Moteur de particules animé pour l'apparition et la disparition de l'horloge. | Fluidité visuelle, sans coupures brutes. |
| **🎨 Sélection de couleur OSD** | Menu interactif mappé avec télécommande IR et sauvegarde en mémoire EEPROM/SD. | Changez la couleur de l'horloge sans éditer `config.ini`. |
| **⚡ Horloge sans scintillement** | Rendu optimisé en mode *Single Buffer*. | Zéro scintillement lors du rafraîchissement des données. |
| **🧠 Optimisation de la RAM** | Remplacement de `String` par `char[]`, utilisation massive de `PSTR()`/`F()`. | Zéro fragmentation ; plus de heap disponible pour le Double Buffer. |
| **🛡️ Système Anti-Panique** | Vérification de `display->begin()` avec bascule en Single Buffer en cas d'échec. | Évite les plantages (`StoreProhibited`) liés à la fragmentation mémoire après l'usage du WiFi. |
| **🖱️ Confirmation sécurisée** | Détection par durée de pression (*Long Press*). | Évite les validations accidentelles dans les menus. |
| **📂 Serveur FTP intégré** | Transfert de fichiers sans fil directement sur la carte SD. | Gère les playlists ainsi que les fichiers `.ini`/`.json` sans retirer la carte MicroSD. |
| **📡 Contrôle distant IR** | Mappage dynamique des fonctions et de la navigation. | Luminosité, allumage et menu accessibles depuis la télécommande. |
| **🎨 Configuration des couleurs** | Paramètre `colorOrder` (RGB/RBG/GBR) dynamique depuis `config.ini`. | Compatible avec n'importe quel panneau HUB75 sans reprogrammation. |

---

## 🛒 Liste du matériel

Composants testés durant le développement :

- **Microcontrôleur :** [ESP32 DevKit V1 (30 broches) - AliExpress](https://es.aliexpress.com/item/1005005704190069.html)
- **Panneau LED Matrix (HUB75) :** [P2.5 / P4 RGB Matrix Panel - AliExpress](https://es.aliexpress.com/item/1005008479388445.html)
- **Lecteur de carte :** [Module adaptateur Micro SD (SPI) - AliExpress](https://es.aliexpress.com/item/1005005591145849.html)
- **Carte d'interconnexion ESP32-Panneau LED :** [DMDos Board V3 - Mortaca](https://www.mortaca.com/) *(optionnelle, sans soudure, avec lecteur SD intégré)*
- **Récepteur IR :** [Module récepteur infrarouge universel - AliExpress](https://es.aliexpress.com/item/1005005343424296.html)
- **Bouton-poussoir :** [Interrupteur momentané DS-316 - AliExpress](https://es.aliexpress.com/item/4000888761296.html)
- **Alimentation :** alimentation 5V (minimum 2A recommandé pour les panneaux 64×32).

---

## 🔌 Connexions

Si vous utilisez la carte **DMDos Board V3**, cette étape est déjà réalisée — passez au point suivant.

#### 📂 Lecteur de carte Micro SD (Interface SPI)
| Broche SD | Broche ESP32 | Fonction |
| :--- | :--- | :--- |
| **CS** | GPIO 5 | Chip Select |
| **CLK** | GPIO 18 | Clock |
| **MOSI** | GPIO 23 | Master Out Slave In |
| **MISO** | GPIO 19 | Master In Slave Out |
| **VCC** | 3.3V | Alimentation |
| **GND** | GND | Masse |

#### 🖼️ Panneau LED RGB (Interface HUB75)
| Broche Panneau | Broche ESP32 | Fonction |
| :--- | :--- | :--- |
| **R1** | GPIO 25 | Données Rouge (Partie supérieure) |
| **G1** | GPIO 26 | Données Vert (Partie supérieure) |
| **B1** | GPIO 27 | Données Bleu (Partie supérieure) |
| **R2** | GPIO 14 | Données Rouge (Partie inférieure) |
| **G2** | GPIO 12 | Données Vert (Partie inférieure) |
| **B2** | GPIO 13 | Données Bleu (Partie inférieure) |
| **A** | GPIO 33 | Sélection de ligne A |
| **B** | GPIO 32 | Sélection de ligne B |
| **C** | GPIO 22 | Sélection de ligne C |
| **D** | GPIO 17 | Sélection de ligne D |
| **E** | GND | Masse |
| **CLK** | GPIO 16 | Clock |
| **LAT** | GPIO 4 | Latch |
| **OE** | GPIO 15 | Output Enable (Luminosité) |

#### 🕹️ Contrôles utilisateur (Physique et Infrarouge)
| Composant | Broche ESP32 | Fonction |
| :--- | :--- | :--- |
| **Bouton (PIN)** | GPIO 21 | **Multifonction :** Clic (Naviguer) / Pression longue (Confirmer - Allumage/Extinction). |
| **Bouton (GND)** | GND | Référence de masse. |
| **Récepteur IR (Data)** | GPIO 34 | Entrée du signal (Protocole NEC/etc). |
| **Récepteur IR (VCC)** | 3.3V | Alimentation du capteur. |
| **Récepteur IR (GND)** | GND | Référence de masse. |

<img width="769" height="716" alt="image" src="https://github.com/user-attachments/assets/11fef006-59f3-405f-b00a-a32c9bba7bc5" />

---

### 📂 Explorateur SD (FTP) — Détail

Cette fonction active un serveur de fichiers sans fil afin de faciliter la maintenance sans retirer la carte MicroSD.

> [!IMPORTANT]
> **Utilisation recommandée :** édition de `config.ini`, des fichiers de langue (`.json`), des playlists (`.txt`) et de petits fichiers. En raison des limitations de bande passante de l'ESP32, **il n'est pas recommandé de l'utiliser pour transférer des collections complètes de GIFs** — le processus serait très lent par rapport à un lecteur de carte mémoire.

**Activer le serveur FTP :**
1. `Menu OSD → Explorateur SD`.
2. Sélectionnez **Démarrer FTP**.
3. Le panneau stoppe la lecture des GIFs et affiche son **adresse IP** (ex. `192.168.1.109`).

**Configuration de la connexion (FileZilla) :**
- **Protocole :** FTP simple (non sécurisé).
- **Serveur/Hôte :** l'adresse IP affichée sur le panneau.
- **Type d'authentification :** Normal.
- **Utilisateur / Mot de passe :** `admin` / `admin`.
- **Port :** `21`.
- **Connexions simultanées :** limiter strictement à 1.

<img width="545" height="227" alt="image" src="https://github.com/user-attachments/assets/1b537615-3e39-48ba-9eb0-48b03931c5f9" />
<img width="544" height="193" alt="image" src="https://github.com/user-attachments/assets/ba4c85bc-920a-48c9-83d8-99b96ecbc57f" />

**Dans Édition → Options → Transferts :**
- Nombre maximal de transferts simultanés : 1.
- Limites de vitesse activées : 20 KiB/s en téléchargement et en envoi.

<img width="841" height="522" alt="image" src="https://github.com/user-attachments/assets/e90d3e84-9c93-45c0-b942-8b601db40041" />

**Alternative sans FileZilla (Explorateur Windows)** *(non recommandé — lors des tests, certains fichiers n'ont pas été transférés intégralement)* :
1. **Ce PC** → clic droit → **"Ajouter un emplacement réseau"**.
2. Adresse : `ftp://<IP_du_panneau>` (ex. `ftp://192.168.1.109`).
3. Décochez "Ouvrir une session anonyme", nom d'utilisateur `admin`.
4. Attribuez un nom explicite à l'emplacement réseau.

**Remarques de sécurité :**
- Le panneau ne lit aucun GIF tant que le serveur FTP est actif.
- Pour quitter : appuyez sur le bouton physique ou sur la touche "Valider" de la télécommande IR.
- Ne coupez pas l'alimentation pendant la modification d'un fichier via FTP sous peine de le corrompre.

---

## 🛠️ Feuille de route (Roadmap)

### ⚡ Optimisation et fonctionnalités

- 📂 Gestionnaire de fichiers dans la PWA : l'explorateur de base est déjà disponible dans la v3.1.9 ; il reste à ajouter le renommage/déplacement et la création de playlists via WiFi (sous réserve de stabilité et de vitesse satisfaisantes).

### 🎨 Esthétique et connectivité

- 🎮 Mini-jeux (Snake, Pong) contrôlés à l'aide de la télécommande IR.

---

## ⚖️ Licence et remerciements

Ce projet est publié sous la **Licence MIT**.

### 🙏 Remerciements

- **Bitbank2** pour l'excellente bibliothèque `AnimatedGIF`.
- **Mrfaptastic** pour le moteur DMA haute performance pour matrices.
- **Communauté Telegram DMDos**, où voir ce dont DMDos était capable m'a encouragé à développer **Retro Pixel LED**.
- **RpiTe@m** pour le partage du pack de 600 GIFs **gratuit** et de sa compilation de 11 000 GIFs, disponible [ici](https://www.neo-arcadia.com/forum/viewtopic.php?t=67065).
- **shan-aya** pour la traduction en français et son excellent logiciel pour créer des [GIFs](https://github.com/shan-aya/DMD_GIF_converter).
- **joseAveleira** pour l'effet de particules dans l'horloge. [GitHub](https://github.com/joseAveleira/RelojPixel/tree/main)

### 📚 Bibliothèques utilisées

| Bibliothèque | Auteur | Licence |
|---|---|---|
| [ESP32-HUB75-MatrixPanel-DMA](https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA) | mrcodetastic (Mrfaptastic) | MIT |
| [AnimatedGIF](https://github.com/bitbank2/AnimatedGIF) | Larry Bank (Bitbank2) | Apache 2.0 |
| [ArduinoJson](https://github.com/bblanchon/ArduinoJson) | Benoît Blanchon | MIT |
| [Arduino-IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote) | Armin Joachimsmeyer et contributeurs | MIT |
| [ESP32FtpServer](https://github.com/Annabel369/ESP32FTPServer) | Amauri Bueno (Annabel369) | LGPL 3.0 |
| [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library) | Adafruit | BSD |
| [Arduino core for the ESP32](https://github.com/espressif/arduino-esp32) (WiFi, HTTPClient, WebServer, SD, Preferences, ESPmDNS, Update…) | Espressif Systems | LGPL 2.1 |

Chaque bibliothèque conserve sa propre licence.

---

<p align="center">Fait avec ❤️ et de nombreux GIFs rétro. Si ce projet vous est utile, une ⭐ sur le dépôt aide également beaucoup !</p>
