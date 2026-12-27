# APRS LoRa+ tracker 5.5.16

Reglas de estación comunes con el resto del ecosistema y ancho de recepción según la velocidad APRS FSK.

> **Estado de pruebas:** compila en la CI y pasa las pruebas del repositorio en el PC. **Nada de esta versión se ha
> probado en una placa ni en el aire.**

## Indicativo y ruta: las mismas reglas en todos los equipos

El indicativo y la ruta se comprueban con las reglas de `aprs-core`, las mismas que el iGate, la DM-32 (WAVE-X+) y la
RT-880G.

- **WebUI, *Comprobar configuración*:** decide con una copia fiel de las reglas comunes y pasa sus mismos 102 casos de
  indicativo y ruta (`tools/rules.tsv`).
- **Firmware:** «se puede emitir con este indicativo» lo decide la función común.

Lo que cambia para el usuario:

- **N0CALL** cuenta como indicativo de fábrica igual que NOCALL, con cualquier SSID. Antes el arranque solo avisaba con
  «NOCALL-7» exacto.
- **La ruta** avisa además de TCPIP y las construcciones q de APRS-IS, de RELAY / WIDE / TRACE obsoletos, de WIDEn sin
  saltos, de más de 8 digipeaters y de WIDE1-N fuera del primer sitio.
- **Cada aviso dice el motivo concreto** en lugar de un texto general.

La app Android lleva su propia copia de estas comprobaciones y todavía no tiene las nuevas.

## APRS FSK: ancho de recepción según la velocidad

Al elegir la velocidad, además de la desviación (3 kHz a 9600 y 1,2 kHz a 4800, desde la 5.5.15), el perfil toma su
ancho de recepción:

| Velocidad | Desviación | Ancho de recepción |
|---|---|---|
| 9600 (G3RUH) | 3 kHz | 39 kHz |
| 4800 (DM-32, T-TWR Plus) | 1,2 kHz | 14,6 kHz |

- Vale tanto en la WebUI como con *FSK rate* desde el equipo.
- Antes a 4800 se quedaba en 39 kHz: funcionaba, pero dejaba pasar más ruido del necesario.
- Un ancho puesto a mano se respeta: solo cambia si estaba en el valor de la otra velocidad o sin poner.
- Son los mismos valores que pone el iGate 5.5.16.

Los 14,6 kHz son un cálculo (el ancho de la señal más margen para un portátil FM sin TCXO), **sin probar en el aire**.

## Actualizar

Instalador web por USB o, desde la app Android, por Bluetooth. La configuración se conserva; un perfil ya puesto a 4800
no cambia de ancho solo: vuelve a elegir la velocidad.
