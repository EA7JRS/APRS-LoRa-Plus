# APRS LoRa+ tracker 5.5.6

Con el mismo número que el iGate / digipeater APRS LoRa+ 5.5.6. Nada cambia en el manejo.

## Plataforma espressif32 9.0.0

- **Arduino core 4.0 y ESP-IDF 6**, la misma plataforma que el iGate. Las T-Deck siguen en la 6.3.1.
- **Bluetooth clásico (SPP)**: el core 4 ya no da los eventos SPP en bruto; la conexión y la desconexión llegan por
  `onConnect` / `onDisconnect`. El camino anterior se conserva para las plataformas viejas.
- **SHA-256 y ECDSA** (actualización por BLE y desbloqueo de emisión de la T-TWR): por PSA Crypto, porque ESP-IDF 6 trae
  mbedTLS 4 sin las funciones directas. `include/crypto_compat.h` elige la interfaz según la plataforma.
- **Tabla AIS** (13 kB) al montón: en el ESP32 la memoria fija se quedaba corta por unos cientos de bytes.

## WebUI

- **Tema automático de serie**: claro de día y oscuro de noche por la salida y la puesta del sol en la posición del
  tracker (sin posición, de 8 a 20 h), como en el resto del ecosistema. Quien ya eligió otro tema lo conserva.
- **iGate APRS LoRa+**: el destino `APLJRG` sale como «APRS LoRa+ iGate» en la lista de oídas.

## Comprobado

- Compila en la CI para todas las placas, con sus pruebas.
- **Sin probar en un equipo**: conviene probar en la Supreme y en una placa ESP32 el Bluetooth clásico (KISS / NMEA y el
  rotor), el BLE (enlace, control y emparejamiento con PIN), la actualización de firmware por BLE y, en la T-TWR, el
  código de desbloqueo de emisión.
