# POTAGIA

## 1. Présentation du projet

POTAGIA est un projet visant à faciliter et automatiser l’arrosage de la serre située sur le toit de l’ECE Paris.

L’objectif est de développer un système permettant de commander une pompe manuellement ou à distance, puis d’intégrer progressivement des capteurs et des automatismes afin d’optimiser l’utilisation de l’eau.

## 2. Architecture du système

Le projet repose sur trois éléments principaux :

- **Pompe et circuit d’eau :** assurent l’alimentation en eau de la serre.
- **ESP32 :** contrôle le relais de la pompe et communique en Wi-Fi.
- **Raspberry Pi 4 :** héberge Home Assistant et permet de gérer le système à distance.

L’ESP32 communique avec Home Assistant via le réseau Wi-Fi. Le Raspberry Pi sert donc de plateforme centrale de supervision et de commande.

## 3. Versions du projet

### V1 – Commande manuelle

- Pompe alimentée par une alimentation adaptée.
- Interrupteur pour commander manuellement la pompe.
- Vannes et tuyaux pour distribuer l’eau.

**État : installée et validée.**

### V2 – Commande à distance avec ESP32

- Installation d’un ESP32 dans la serre.
- Utilisation d’un relais pour commander la pompe.
- Connexion de l’ESP32 au réseau Wi-Fi.
- Communication avec Home Assistant.

**État : à finaliser et à tester.**

### V3 – Automatisation avec Home Assistant

- Installation de Home Assistant sur Raspberry Pi 4.
- Intégration de l’ESP32 avec ESPHome.
- Création d’une interface de commande.
- Mise en place de scénarios d’arrosage automatisés.

**État : évolution prévue.**

## 4. Matériel nécessaire

- ESP32 DevKit.
- Raspberry Pi 4.
- Carte microSD (ou SSD pour une meilleure fiabilité).
- Module relais adapté à la pompe.
- Pompe à eau.
- Alimentation adaptée à la pompe.
- Tuyaux et raccords.
- Vannes.
- Câbles de connexion.
- Capteurs à intégrer selon les évolutions du projet.

## 5. Logiciels et technologies

| Outil                    | Utilisation                               |
| ------------------------ | ----------------------------------------- |
| Arduino IDE / PlatformIO | Programmation de l’ESP32                  |
| ESPHome                  | Configuration et communication de l’ESP32 |
| Home Assistant           | Supervision et automatisation             |
| Wi-Fi 2,4 GHz            | Communication réseau                      |

## 6. Installation et prise en main

### Raspberry Pi

1. Installer Home Assistant OS sur le Raspberry Pi 4.
2. Connecter le Raspberry Pi au réseau.
3. Accéder à l’interface depuis un appareil connecté au même réseau : `http://homeassistant.local:8123`.
4. Configurer Home Assistant.

### ESP32

1. Connecter l’ESP32 à un ordinateur en USB.
2. Installer et configurer ESPHome.
3. Renseigner les paramètres Wi-Fi.
4. Configurer les GPIO utilisés pour le relais et les capteurs.
5. Téléverser le programme sur l’ESP32.
6. Vérifier sa connexion à Home Assistant.

## 7. Précautions importantes

- Ne jamais alimenter directement la pompe depuis une sortie GPIO de l’ESP32.
- Utiliser un relais adapté pour commander la pompe.
- Protéger les composants électroniques contre l’humidité.
- Couper l’alimentation avant toute intervention sur le câblage.
- Vérifier que la pompe ne fonctionne pas à sec.
- Conserver la possibilité d'utiliser la commande manuelle de la V1 indépendamment du système connecté.

## 8. Prochaines étapes

1. **Finaliser l’installation physique :** fixer les tuyaux, sécuriser les raccordements et protéger l’électronique.
2. **Finaliser la commande à distance :** installer l’ESP32 et le relais, les connecter à Home Assistant et tester la pompe.
3. **Améliorer l’automatisation :** ajouter des capteurs, programmer les horaires d’arrosage et éviter les arrosages inutiles.
4. **Renforcer la fiabilité :** effectuer des sauvegardes régulières de Home Assistant et envisager un SSD pour le Raspberry Pi.

## 9. Maintenance et dépannage

En cas de dysfonctionnement :

- Vérifier l’alimentation de la pompe et du système électronique.
- Vérifier les connexions électriques et le câblage du relais.
- Vérifier la connexion Wi-Fi de l’ESP32.
- Vérifier la communication entre ESPHome et Home Assistant.
- Tester la commande manuelle de la V1 pour isoler un éventuel problème lié à la commande à distance.

En cas de panne de la partie connectée, isoler celle-ci et vérifier que le système manuel fonctionne toujours.

---

**POTAGIA – Projet PPE | ECE Paris**

*Ce README constitue une base de reprise du projet. Les fonctionnalités indiquées comme prévues ou à finaliser ne doivent pas être considérées comme opérationnelles avant leur installation et leur validation.*
