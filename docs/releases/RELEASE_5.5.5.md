# APRS LoRa+ tracker 5.5.5

Versión de mantenimiento, con el mismo número que el iGate / digipeater, la caja del rotor, APRS LoRa+ Display y la app
Android 5.5.5. Nada cambia en el manejo.

## Librerías

- Revisadas contra su última versión: suben **NimBLE-Arduino a 2.6.0**, **Adafruit GFX a 2.0.0** y **Adafruit SSD1306 a
  2.5.18**; el resto ya estaba al día.
- La plataforma se queda en espressif32 8.0.0: con la 9.0.0 (ESP-IDF 6) no compila el Bluetooth clásico (SPP) de las
  placas ESP32.

## TCXO

- La tensión del TCXO de cada placa va en el campo de configuración de RadioLib 8, que la aplica en `begin()`.

## Comprobado

- Compila en la CI para todas las placas, con sus pruebas.
- **Sin probar en un equipo**: el Bluetooth con NimBLE 2.6.0 y el arranque de la radio con TCXO conviene probarlos en la
  placa antes de dar la versión por buena.
