esphome:
  name: arrosage
  friendly_name: Arrosage

esp32:
  board: esp32dev

logger:

api:
  encryption:
    key: "GARDE_TA_CLE_GENEREE"

ota:
  - platform: esphome
    password: "GARDE_TON_MOT_DE_PASSE_GENERE"

wifi:
  ssid: !secret wifi_ssid
  password: !secret wifi_password

# ---------- À PARTIR D'ICI : ce que tu ajoutes ----------

switch:
  - platform: gpio
    id: pompe
    name: "Pompe"
    pin:
      number: GPIO26        # <-- le GPIO de ton relais
      inverted: true        # <-- mets false si le relais fonctionne à l'envers
    restore_mode: ALWAYS_OFF
    on_turn_on:
      - script.execute: securite_pompe
    on_turn_off:
      - script.stop: securite_pompe

# Sécurité : coupe la pompe après 10 s, même sans Wi-Fi
script:
  - id: securite_pompe
    mode: restart
    then:
      - delay: 10s
      - switch.turn_off: pompe

button:
  - platform: template
    name: "Arroser"
    on_press:
      - switch.turn_on: pompe
      - delay: 5s
      - switch.turn_off: pompe