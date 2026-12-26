# APRS LoRa+ tracker 5.5.13

Con el mismo número que el iGate / digipeater APRS LoRa+ 5.5.13. Nada cambia en el manejo.

> **Estado de pruebas:** compila en la CI y pasa las pruebas del repositorio en el PC (IL2P con las tramas de Dire Wolf,
> lector de tramas con los vectores comunes de `aprs-core`). **Nada de esta versión se ha probado en una placa ni en el
> aire.**

## IL2P con la corrección de errores al máximo

- Las tramas IL2P (FSK 9600 y la AFSK 1200 de la T-TWR) se emiten en el **nivel 1** («max FEC», el que Dire Wolf usa de
  fábrica): 16 bytes de control por bloque, que corrigen 8 bytes erróneos, en lugar de 2 a 8 según el tamaño.
- Medido en el PC con 200 tramas y ruido, leyendo con el decodificador de la RT-880G: en AFSK 1200 llegan 166 donde con
  el nivel anterior llegaban 80; en FSK 9600, 174 en lugar de 82. Cuesta de 8 a 14 bytes más en el aire.
- **Lo leen los equipos sin actualizar**: la cabecera dice el nivel, y el tracker, el iGate, la app, el DM-32 (WAVE-X+) y
  Dire Wolf leen los dos. Las 12 tramas de prueba salen idénticas byte a byte a las de Dire Wolf en ese nivel.
- Es un cambio común a todo el ecosistema (`aprs-core`), igual que en el iGate 5.5.13.

## Lectura de tramas al día con `aprs-core`

- Posiciones con el hemisferio en minúsculas (`3301.22n/11653.34w`), como las leen Dire Wolf, aprx y aprslib.
- Tramas de GPS en crudo (`$GPRMC`, `$GPGGA`): además de la posición, la velocidad, el rumbo y la altitud.

## Atención al actualizar

- La etiqueta de la release tiene que ser `v5.5.13`.
- La configuración se conserva.

## Instalación

Desde el [instalador web](https://aprsloraplus.com/install/) o desde la app Android. Después, la
[guía rápida](../GUIA_RAPIDA.md) y el [manual](../MANUAL_USUARIO.md).
