# APRS LoRa+ tracker 5.5.13

Arregla un fallo de la 5.5.12 en el modo APRS FSK de las placas LoRa y trae IL2P con la corrección de errores al máximo.

> **Estado de pruebas:** compila en la CI y pasa las pruebas del repositorio en el PC. **Nada de esta versión se ha
> probado en una placa ni en el aire.**

## Si usas APRS FSK en una placa LoRa, actualiza

En la 5.5.12 el selector *Velocidad* del perfil FSK guardaba 9600 o 4800, y el firmware lee esa velocidad en kbit/s
(9.6 o 4.8). El chip LoRa rechaza el valor: **al elegir cualquiera de las dos opciones, el modo APRS FSK dejaba de
arrancar**. Quien no tocó el selector no lo notó. En la T-TWR Plus funcionaba.

Con la 5.5.13:

- El selector guarda 9.6 / 4.8.
- Al cargar la configuración, lo que esté en bit/s o en Hz se pasa a su unidad: **una configuración ya guardada con 9600
  o 4800 vuelve a funcionar al actualizar, sin tocar nada**.
- La desviación y el ancho de recepción del perfil FSK dicen kHz, que es en lo que están (decían Hz).

Con esto las placas LoRa pueden usar de verdad APRS FSK a 4800 baudios, además de 9600. Los dos extremos tienen que ir a
la misma velocidad.

## IL2P con la corrección de errores al máximo

IL2P se emite en el nivel 1 («max FEC»), el que Dire Wolf usa de fábrica: 16 bytes de control por bloque, que corrigen
8 bytes erróneos, en lugar de 2 a 8 según el tamaño.

- Medido en el PC con 200 tramas y ruido, leyendo con el decodificador de la RT-880G: en AFSK 1200 llegan 166 donde con
  el nivel anterior llegan 80; en FSK 9600, 174 en lugar de 82. El receptor del tracker no se ha medido.
- Cuesta de 8 a 14 bytes más por trama.
- **Lo leen todos los equipos sin actualizar**: la cabecera dice el nivel, y el tracker, el iGate, la app, el DM-32
  (WAVE-X+) y Dire Wolf leen los dos.

## Lectura de tramas

- Posiciones con el hemisferio en minúsculas (`3301.22n/11653.34w`), como las leen Dire Wolf, aprx y aprslib.
- GPS en crudo (`$GPRMC`, `$GPGGA`): además de la posición, la velocidad, el rumbo y la altitud.

## Documentación

- `docs/T_TWR.md`: el modo se llama «APRS FSK» y va a 9600 o a 4800.
