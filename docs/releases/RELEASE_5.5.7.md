# APRS LoRa+ tracker 5.5.7

Corrección de la 5.5.6: vuelve la plataforma a **espressif32 8.0.0** para recuperar el Bluetooth.

## Qué pasaba

La 5.5.6 subió la plataforma a espressif32 9.0.0 (Arduino core 4.0, ESP-IDF 6). Compilaba, pero **en hardware el
tracker no se anunciaba por Bluetooth y la app daba error de conexión**: el código BLE usa NimBLE-Arduino 2.6.0, que no
está adaptado al core 4 (que refactoriza todo el Bluetooth de Arduino), y el salto no se había probado en un equipo.

## Qué cambia

- **Plataforma de vuelta a espressif32 8.0.0**, la misma del resto del ecosistema. El BLE (enlace KISS, control,
  emparejamiento con PIN y actualización por BLE) y el Bluetooth clásico vuelven a funcionar.
- Se conservan el resto de mejoras de la 5.5.6: tema automático de la WebUI, iGate `APLJRG`, tabla AIS al montón,
  selección de cripto por plataforma (`crypto_compat.h`) y el pin del altavoz de la T-TWR.
- El salto a Arduino core 4 / ESP-IDF 6 queda para más adelante, como migración deliberada con NimBLE compatible y
  pruebas de BLE en la Supreme y la T-TWR.

## Cómo actualizar

Como el Bluetooth estaba caído en la 5.5.6, **la actualización OTA por la app no funciona**. Flashea por **USB con el
instalador web** (`https://aprsloraplus.com`, Chrome con Web Serial). Con la 5.5.7, el Bluetooth y el OTA por la app
vuelven a estar disponibles.

## Comprobado

- Compila en la CI para todas las placas, con sus pruebas (es la plataforma 8.0.0 de la 5.5.5, que funcionaba).
- Conviene confirmar en la Supreme el enlace BLE con la app (recepción, envío y ACK de mensajes).
