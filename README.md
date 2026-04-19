# 🐕  Robot Dog Autonome | MEC2105

Robot quadrupède autonome conçu pour naviguer un parcours prédéfini, déposer un jouet, clignoter des LEDs et agiter la queue. Projet intégrateur MEC2105.

---

## 📋 Table des matières

- [Description](#description)
- [Composants](#composants)
- [Schéma de câblage](#schéma-de-câblage)
- [Installation des librairies](#installation-des-librairies)
- [Calibration IMU](#calibration-imu)
- [Calibration des moteurs](#calibration-des-moteurs)
- [Flasher le code](#flasher-le-code)
- [Valeurs à ajuster](#valeurs-à-ajuster)
- [Procédure du parcours](#procédure-du-parcours)
- [Structure du repo](#structure-du-repo)

---

## Description

Le robot dog exécute un parcours autonome en 16 étapes après l'appui d'un bouton poussoir. Il utilise un gyroscope MPU6050 pour des virages précis et une correction de trajectoire en ligne droite.

---

## Composants

| Composant | Quantité | Description |
|-----------|----------|-------------|
| Arduino Uno | 1 | Microcontrôleur principal |
| L298N | 1 | Pilote de moteurs DC |
| JGA25-370 6VDC | 2 | Moteurs DC avec encodeurs Hall effect |
| MG996R | 1 | Servo haute puissance (cou/dépôt jouet) |
| SG90 | 1 | Micro servo (queue) |
| MPU6050 | 1 | Gyroscope/accéléromètre I2C |
| WS2812 NeoPixel (15 LEDs) | 1 | Anneau LED RGB |
| PSM-186 | 1 | Convertisseur boost (sortie 7.5V) |
| Batterie 18650 Li-ion | 1 | Source d'alimentation |
| BAT-H-18650 | 1 | Support de batterie |
| RS-210BK | 1 | Interrupteur à bascule ON/OFF |
| 44-491-0 | 1 | Bouton poussoir vert momentané (GO) |
| Condensateur 2200µF | 1 | Filtre entrée PSM |
| Condensateur 1000µF | 1 | Filtre sortie PSM |




---

## Schéma de câblage

### Alimentation
Batterie (+) → Interrupteur RS-210BK → PSM-186 IN+
Batterie (-) → PSM-186 IN−
PSM-186 OUT+ (7.5V) → L298N +12V
PSM-186 OUT+ (7.5V) → MG996R rouge
PSM-186 OUT− → Masse étoile (GND commun)
L298N 5V → Arduino VIN

### Masse étoile (tous les GND connectés ici)
PSM-186 OUT−
L298N GND
Arduino GND
MG996R marron
SG90 marron
NeoPixel GND
Encodeur gauche noir
Encodeur droit noir
MPU6050 GND

### Moteurs → L298N → Arduino
Moteur gauche rouge → OUT1
Moteur gauche blanc → OUT2
Moteur droit rouge  → OUT3
Moteur droit blanc  → OUT4
L298N ENA → Arduino pin 3
L298N IN1 → Arduino pin 8
L298N IN2 → Arduino pin 7
L298N IN3 → Arduino pin 4
L298N IN4 → Arduino pin 2
L298N ENB → Arduino pin 11

### Servos
MG996R rouge   → Rail 7.5V
MG996R marron  → GND
MG996R orange  → Arduino pin 6

SG90 rouge     → Arduino 5V
SG90 marron    → GND
SG90 orange    → Arduino pin 5

### NeoPixel
5V  → Arduino 5V
GND → GND
DIN → Arduino pin 13

### MPU6050
VCC → Arduino 5V
GND → GND
SDA → Arduino A4
SCL → Arduino A5
AD0 → GND
INT → non connecté

### Encodeurs (chaque moteur)
Bleu   → Arduino 5V
Noir   → GND
Jaune  → A0 (moteur gauche) / A1 (moteur droit)
Vert   → non utilisé

### Bouton GO
Une broche → Arduino pin 12
Autre broche → Arduino GND

---

## Installation des librairies

Ouvrir Arduino IDE → Sketch → Include Library → Manage Libraries

Installer les librairies suivantes :

| Librairie | Auteur |
|-----------|--------|
| Adafruit NeoPixel | Adafruit |
| MPU6050 | Electronic Cats |
| I2Cdev | Electronic Cats |
| Servo | Arduino (incluse) |
| Wire | Arduino (incluse) |

---

## Calibration IMU

**Important :** La calibration doit être refaite si le MPU6050 est repositionné physiquement.

1. Ouvrir `calibration/imu_calibration/imu_calibration.ino`
2. Brancher l'Arduino en USB
3. Placer le robot à plat et immobile sur une surface horizontale
4. Flasher le code
5. Ouvrir le Serial Monitor à **9600 baud**
6. Attendre ~5 minutes jusqu'à l'affichage de `-------------- DONE --------------`
7. Noter les 6 valeurs de la dernière ligne avant DONE :
  XAccel, YAccel, ZAccel, XGyro, YGyro, ZGyro
8. Mettre à jour ces valeurs dans `robot_dog.ino` :
```cpp
mpu.setXAccelOffset(VOTRE_VALEUR);
mpu.setYAccelOffset(VOTRE_VALEUR);
mpu.setZAccelOffset(VOTRE_VALEUR);
mpu.setXGyroOffset(VOTRE_VALEUR);
mpu.setYGyroOffset(VOTRE_VALEUR);
mpu.setZGyroOffset(VOTRE_VALEUR);
```

**Valeurs actuelles de notre robot :**
```cpp
mpu.setXAccelOffset(-7384);
mpu.setYAccelOffset(229);
mpu.setZAccelOffset(2647);
mpu.setXGyroOffset(54);
mpu.setYGyroOffset(-17);
mpu.setZGyroOffset(-5);
```

---

## Calibration des moteurs

### Vitesse en ligne droite (CM_PER_SEC)

1. Ouvrir `tests/test_motors/test_motors.ino`
2. Flasher et lancer le robot sur une surface plate
3. Mesurer la distance parcourue en 5 secondes
4. Calculer : `CM_PER_SEC = distance_cm / 5`
5. Mettre à jour dans `robot_dog.ino` :
```cpp
float CM_PER_SEC = VOTRE_VALEUR;
```

**Valeur actuelle : 11.03 cm/s**

### Correction de dérive (PWM_LEFT / PWM_RIGHT)

Si le robot dévie en ligne droite :
- Dérive à droite → augmenter `PWM_RIGHT`
- Dérive à gauche → diminuer `PWM_RIGHT`

```cpp
#define PWM_LEFT  100   // Ne pas dépasser 180
#define PWM_RIGHT 135   // Ajuster pour corriger la dérive
```

### Calibration des virages

Les virages utilisent le gyroscope IMU — pas besoin de calibration manuelle des degrés. Ajuster si nécessaire :

```cpp
#define TURN_SPEED_MAX    100  // Vitesse max de virage (PWM)
#define TURN_SPEED_MIN    35   // Vitesse min de virage (PWM)
#define TURN_SLOWDOWN_DEG 70   // Commence à ralentir à X degrés de la cible
```

---

## Calibration des servos

### Servo cou (MG996R) — pin 6

Flasher ce code pour trouver la position verticale :
```cpp
#include <Servo.h>
Servo s;
void setup() { s.attach(6); s.write(65); } // Ajuster 65
void loop() {}
```
Ajuster la valeur jusqu'à ce que le cou soit vertical, puis mettre à jour :
```cpp
#define NECK_HOME 65   // Position verticale (haut)
#define NECK_DROP 170  // Position de dépôt (bas)
```

### Servo queue (SG90) — pin 5

Flasher ce code pour centrer la queue :
```cpp
#include <Servo.h>
Servo s;
void setup() { s.attach(5); s.write(90); } // 90 = centre
void loop() {}
```
Installer le bras servo avec la queue pointant vers le haut à 90°. Ajuster si nécessaire :
```cpp
#define TAIL_CENTER 90   // Queue verticale
#define TAIL_LEFT   140  // Queue à gauche
#define TAIL_RIGHT  40   // Queue à droite
```

---

## Flasher le code

1. Brancher l'Arduino en USB
2. Ouvrir `robot_dog/robot_dog.ino` dans Arduino IDE
3. Sélectionner : Tools → Board → Arduino Uno
4. Sélectionner : Tools → Port → (votre port COM/cu.usbmodem)
5. Cliquer sur Upload (→)
6. Débrancher USB après upload
7. Allumer l'interrupteur principal

---

## Utilisation

1. **Allumer** l'interrupteur RS-210BK (position I)
2. **Attendre** le clignotement rouge (5 secondes d'initialisation)
3. **Attendre** le clignotement bleu (robot prêt, en attente)
4. **Positionner** le robot centré dans le carré de départ
5. **Appuyer** sur le bouton vert GO
6. Le robot exécute le parcours autonomement
7. LEDs éteintes = parcours terminé
8. **Éteindre** et rallumer pour recommencer

---

## Valeurs à ajuster

Toutes les valeurs critiques sont en haut de `robot_dog.ino` :

```cpp
// MOTEURS
#define PWM_LEFT  100      // Puissance moteur gauche
#define PWM_RIGHT 135      // Puissance moteur droit
float CM_PER_SEC = 11.03;  // Vitesse en cm/s
#define RAMP_TIME_MS 500   // Temps de rampe au démarrage

// IMU / VIRAGES
#define STRAIGHT_KP       0.4  // Correction dérive ligne droite
#define TURN_SPEED_MAX    100  // Vitesse max virage
#define TURN_SPEED_MIN    35   // Vitesse min virage
#define TURN_SLOWDOWN_DEG 70   // Début ralentissement virage

// SERVO COU
#define NECK_HOME 65   // Position haute (repos)
#define NECK_DROP 170  // Position basse (dépôt jouet)

// SERVO QUEUE
#define TAIL_CENTER 90   // Centre
#define TAIL_LEFT   140  // Gauche
#define TAIL_RIGHT  40   // Droite
```

---

## Procédure du parcours

| Étape | Action | Valeur |
|-------|--------|--------|
| 1 | Démarrage bouton poussoir | — |
| 2 | Avancer | 720 mm |
| 3 | Tourner à gauche | 45° |
| 4 | Avancer | 70 mm |
| 5 | Déposer le jouet | MG996R |
| 6 | Reculer | 150 mm |
| 7 | Tourner à gauche | 80° |
| 8 | Clignoter LED 3× | 1s ON / 1s OFF |
| 9 | Tourner à droite | 42° |
| 10 | Avancer | 1150 mm |
| 11 | Tourner à gauche | 130° |
| 12 | Agiter la queue | 3 cycles |
| 13 | Arrêt complet | 25 secondes |
| 14 | Tourner à droite | 45° |
| 15 | Avancer | 644.4 mm |
| 16 | Tourner à gauche | 450° |
| FIN | LEDs éteintes | — |

---

## Structure du repo
RP3-RobotDog/
├── README.md
├── robot_dog/
│   └── robot_dog.ino          ← Code principal compétition
├── tests/
│   ├── test_motors/
│   │   └── test_motors.ino    ← Test moteurs + calibration vitesse
│   ├── test_imu/
│   │   └── test_imu.ino       ← Test lecture gyroscope
│   ├── test_servos/
│   │   └── test_servos.ino    ← Test servos cou et queue
│   ├── test_leds/
│   │   └── test_leds.ino      ← Test anneau NeoPixel
│   └── test_encoders/
│       └── test_encoders.ino  ← Test encodeurs Hall effect
└── calibration/
└── imu_calibration/
└── imu_calibration.ino ← Calibration offsets MPU6050

---

## Équipe

Projet MEC2105 — Groupe RP3  
Lucas, Noah, Preter, Aymen, Audrey
