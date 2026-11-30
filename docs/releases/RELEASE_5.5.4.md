# APRS LoRa+ tracker 5.5.4

Versión del tracker alineada con el iGate / digipeater 5.5.4 y con la app Android 5.5.4. Es una versión de correcciones:
lleva al tracker lo aprendido al hacer el iGate (`EA7JRS/APRS-LoRa-Plus-I-Gateway`).

## Emergencias Mic-E

- El **estado Mic-E se lee del destino** de la trama según APRS 1.2 (capítulo 10): los caracteres `0`–`9` y `L` son bit 0,
  `P`–`Z` bit 1 estándar y `A`–`K` bit 1 personalizado. Antes la `L` (posición con ambigüedad) contaba como 1, así que una
  **emergencia enviada con ambigüedad de posición no se detectaba**: ni alarma ni aviso.
- Los estados personalizados salen como `Custom-0` … `Custom-6` y la mezcla de bits estándar y personalizados como
  `Unknown`, en vez de con el nombre de un estado estándar.

## Digipeater

- Una trama que ya lleva el indicativo del tracker en la ruta **no se repite otra vez** (algoritmo de digipeater de WB2OSZ).

## Instalador web

- Se quita la tarjeta «Placas y modos».

## Comprobado

- `tools/test_mice.cpp` (20 comprobaciones) en la CI, junto con el resto de pruebas y la compilación de las placas.
- **Sin probar en un equipo ni con tramas reales del aire.**
