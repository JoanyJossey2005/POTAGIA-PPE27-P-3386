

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
