# Trieur de balles

Prototype firmware pour ESP32 destiné au contrôle et à la supervision d’un système de tri de balles. Le programme initialise un écran Grove LCD RGB 16×2, lit un potentiomètre analogique et affiche sa valeur localement ainsi que sur le moniteur série.

![Statut](https://img.shields.io/badge/statut-prototype-orange)
![Plateforme](https://img.shields.io/badge/plateforme-ESP32-blue)
![Framework](https://img.shields.io/badge/framework-Arduino-00979D)
![Build](https://img.shields.io/badge/build-PlatformIO-5C2D91)

> **État actuel :** cette première version est une base de test matériel. Le titre « Trieur de balles » est affiché sur l’écran LCD, mais les moteurs, capteurs et mécanismes de tri ne sont pas encore pilotés par le firmware.

## Sommaire

- [Présentation](#présentation)
- [Fonctionnalités](#fonctionnalités)
- [Matériel requis](#matériel-requis)
- [Câblage](#câblage)
- [Architecture logicielle](#architecture-logicielles)
- [Démarrage rapide](#démarrage-rapide)
- [Compilation et téléversement](#compilation-et-téléversement)
- [Utilisation](#utilisation)
- [Structure du projet](#structure-du-projet)
- [Configuration](#configuration)
- [Tests et dépannage](#tests-et-dépannage)
- [Améliorations possibles](#améliorations-possiibles)

## Présentation

Le projet utilise PlatformIO et le framework Arduino sur une carte ESP32. À chaque passage de la boucle principale, il :

1. lit la tension appliquée sur la broche analogique `33` ;
2. convertit cette tension en une valeur numérique comprise généralement entre `0` et `4095` sur ESP32 ;
3. affiche cette valeur sur l’écran LCD ;
4. transmet également la valeur sur le port série à `115200` bauds.

Le potentiomètre peut servir à tester une entrée analogique, à régler un seuil de tri ou à déterminer une position avant l’ajout des moteurs et des capteurs du mécanisme final.

## Fonctionnalités

- Initialisation de la liaison série à `115200` bauds
- Affichage sur un écran LCD Grove RGB 16×2
- Utilisation du deuxième bus I2C de l’ESP32
- Lecture du potentiomètre sur la broche `GPIO33`
- Mise à jour continue de l’affichage LCD
- Envoi des mesures analogiques dans le moniteur série
- Gestion des dépendances avec PlatformIO

## Matériel requis

### Indispensable

- Une carte compatible ESP32
- Un écran Grove LCD RGB Backlight 16×2
- Un potentiomètre rotatif ou un module potentiomètre Grove
- Des fils de raccordement
- Un câble USB permettant la programmation de l’ESP32
- Visual Studio Code avec l’extension PlatformIO IDE

### Dépendances logicielles

- PlatformIO
- Framework Arduino pour ESP32
- Bibliothèque Grove LCD RGB Backlight `1.0.2`

La bibliothèque est déclarée dans `platformio.ini` et peut être installée automatiquement par PlatformIO.

## Câblage

Le firmware utilise les broches suivantes :

| Élément | ESP32 | Rôle |
|---|---:|---|
| Potentiomètre | `GPIO33` | Entrée analogique |
| LCD — SDA | `GPIO15` | Données I2C sur `Wire1` |
| LCD — SCL | `GPIO5` | Horloge I2C sur `Wire1` |
| Grove LCD — alimentation | `3.3 V` | Alimentation de l’écran |
| Grove LCD — masse | `GND` | Référence électrique |

> Vérifiez la tension acceptée par votre écran Grove avant le branchement. Cette configuration utilise un ESP32 compatible avec une alimentation logique de `3.3 V`.

### Schéma logique

```text
Potentiomètre
┌────────────┐
│ VCC ───────┼── 3.3 V
│ Signal ────┼── GPIO33
│ GND ───────┼── GND
└────────────┘

Écran Grove LCD RGB
┌────────────┐
│ SDA ───────┼── GPIO15 / Wire1
│ SCL ───────┼── GPIO5  / Wire1
│ VCC ───────┼── 3.3 V
│ GND ───────┼── GND
└────────────┘
```

## Architecture logicielle

Le programme tient actuellement dans `src/main.cpp` et est composé de deux phases Arduino classiques.

### `setup()`

- ouvre la liaison série à `115200` bauds ;
- configure `GPIO15` comme SDA et `GPIO5` comme SCL pour `Wire1` ;
- initialise l’écran LCD en format 16×2 ;
- affiche `Trieur de balles` sur la première ligne.

### `loop()`

- lit la valeur analogique avec `analogRead(potPin)` ;
- affiche la valeur sur la seconde ligne du LCD ;
- envoie la même valeur sur la liaison série.

Il n’y a pas de délai dans la boucle. Sur l’ESP32, les lectures et les affichages peuvent donc être très fréquents. Ajouter un délai ou une temporisation peut être utile pour réduire la charge série et améliorer la lisibilité.

## Démarrage rapide

### 1. Installer les outils

1. Installer [Visual Studio Code](https://code.visualstudio.com/).
2. Installer l’extension **PlatformIO IDE**.
3. Cloner ou ouvrir le dossier du projet dans VS Code.

### 2. Connecter le matériel

1. Brancher l’écran Grove sur `GPIO15`, `GPIO5`, `3.3 V` et `GND`.
2. Brancher le potentiomètre sur `GPIO33`, `3.3 V` et `GND`.
3. Connecter l’ESP32 au PC avec le câble USB.

### 3. Ouvrir le moniteur série

Dans VS Code, utiliser les tâches PlatformIO ou ouvrir le terminal intégré avec la vitesse configurée à `115200` bauds.

## Compilation et téléversement

Depuis le terminal intégré dans le dossier du projet :

```powershell
pio run
```

Téléverser le firmware vers l’ESP32 :

```powershell
pio run --target upload
```

Ouvrir le moniteur série :

```powershell
pio device monitor
```

Nettoyer les fichiers de compilation :

```powershell
pio run --target clean
```

Le taux de surveillance série est défini dans `platformio.ini` avec `monitor_speed = 115200`.

## Utilisation

Après le téléversement :

- l’écran affiche `Trieur de balles` sur la première ligne ;
- la seconde ligne affiche `pot : xxxx` ;
- le moniteur série reçoit en continu `Analog : xxxx` ;
- tourner le potentiomètre fait varier la valeur affichée.

### Exemple de sortie série

```text
Analog :  0
Analog :  1024
Analog :  2048
Analog :  4095
```

La plage exacte peut varier selon l’alimentation, le potentiomètre, les réglages ADC et le modèle d’ESP32.

## Structure du projet

```text
trieur/
├── .pio/                 # Fichiers de compilation générés
├── include/              # En-têtes publics du projet
├── lib/                  # Bibliothèques locales
├── src/
│   └── main.cpp          # Programme Arduino principal
├── test/                 # Tests éventuels
├── .gitignore
├── platformio.ini        # Configuration PlatformIO et dépendances
└── README.md
```

## Configuration

La configuration principale se trouve dans `platformio.ini` :

```ini
[env:esp32dev]
platform = https://github.com/pioarduino/platform-espressif32/releases/download/55.03.39/platform-espressif32.zip
board = esp32dev
framework = arduino
monitor_speed = 115200
monitor_echo = true
lib_deps = https://github.com/Seeed-Studio/Grove_LCD_RGB_Backlight.git@1.0.2
```

Pour modifier le matériel :

| Élément | Constant à modifier |
|---|---|
| Broche du potentiomètre | `potPin` |
| Broche SDA | Première valeur dans `Wire1.setPins(15, 5)` |
| Broche SCL | Deuxième valeur dans `Wire1.setPins(15, 5)` |
| Taille de l’écran | `lcd.begin(16, 2, ...)` |

## Tests et dépannage

### Le port série ne s’affiche pas

- vérifier que le moniteur série utilise `115200` bauds ;
- débrancher puis reconnecter l’ESP32 ;
- vérifier que le bon port COM est sélectionné ;
- sélectionner la vitesse de surveillance dans PlatformIO.

### L’écran LCD reste vide

- vérifier l’alimentation `3.3 V` et la masse ;
- vérifier `GPIO15` pour SDA et `GPIO5` pour SCL ;
- confirmer que l’adresse I2C de l’écran est compatible avec la bibliothèque Grove ;
- relancer le téléversement après avoir vérifié les connexions.

### La valeur du potentiomètre reste à `0` ou `4095`

- vérifier la broche centrale du potentiomètre sur `GPIO33` ;
- vérifier les connexions `3.3 V` et `GND` ;
- remplacer le potentiomètre ou ses fils pour exclure un mauvais raccordement ;
- tester avec une tension fixe sur `GPIO33` si nécessaire.

### Erreurs liées à la bibliothèque LCD

- ouvrir PlatformIO : **Project Tasks > Clean**, puis compiler à nouveau ;
- vérifier que `lib_deps` correspond à la bibliothèque Grove attendue ;
- reconnecter à Internet si PlatformIO doit télécharger la dépendance.

### Erreur de téléversement

- vérifier que l’ESP32 est bien connecté au PC ;
- fermer les applications qui utilisent déjà le port série ;
- maintenir le bouton **BOOT** pendant le téléchargement si la carte le demande ;
- contrôler que la configuration correspond à une carte ESP32 compatible.

## Améliorations possibles

- Ajouter un bouton ou un mode de calibration pour régler les seuils
- Transformer la mesure analogique en pourcentage
- Ajouter des moteurs pas à pas ou des servomoteurs
- Ajouter des capteurs optiques ou de couleur
- Implémenter une machine à états pour le cycle de tri
- Afficher les états du système sur le LCD
- Journaliser les données via SPIFFS, LittleFS ou la liaison série
- Ajouter un mode Wi-Fi pour la supervision à distance
- Ajouter des tests unitaires pour les fonctions de traitement
- Ajouter des protections électriques et un connecteur adapté au mécanisme

## Licence

Aucune licence n’est actuellement définie dans ce dépôt. Avant une publication ou une redistribution publique, il est recommandé d’ajouter un fichier `LICENSE` précisant les droits d’utilisation du code et des documents associés.

## Auteur

Projet étudiant — Trieur de balles.
