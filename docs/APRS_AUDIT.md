# Auditoría APRS del tracker APRS LoRa+

*Copyright (C) 2026 Manuel - EA7JRS. Revisión del 2026-12-18 sobre `main` (posterior a la 5.5.10).*

Qué hace el firmware del tracker frente a la especificación APRS (APRS101, las ampliaciones 1.1 / 1.2 de aprs.org) y la
práctica de la red (algoritmo de digipeater New-N, recomendaciones de aprs.fi y aprsc). **Es una revisión del código, no
una prueba en el aire**: nada de esto se ha contrastado con capturas reales ni con aprs.fi. APRS no tiene certificación
oficial, así que «cumple» significa «el código hace lo que dice la especificación».

Alcance: baliza de posición, estado, mensajes, telemetría y digipeater del tracker en APRS LoRa / FSK. El iGate
(repositorio aparte) y el iGate móvil de la app no entran aquí. La biblioteca de tramas es APRSPacketLib de CA2RXU.

## Resumen

| | Cuántos |
|---|---|
| Cumple | 14 |
| Corregido en esta revisión | 7 |
| Se aparta de la norma o es mejorable (sin tocar) | 2 |
| Sin comprobar | 5 |

## 1. Cumple

| Punto | Qué hace | Dónde |
|---|---|---|
| Identificador de equipo | Destino `APLJRT`, asignado en el registro aprs-deviceid | `include/aprs_tocall.h` |
| Posición con mensajería | Indicador `=` (estación que admite mensajes), sin hora | APRSPacketLib, `generateBase91GPSBeaconPacket` |
| Posición comprimida | Base 91 con rumbo / velocidad o altitud en los bytes cs | `encodeGPSIntoBase91` |
| Mic-E | Posición, rumbo, velocidad y estado estándar; ambigüedad de posición | `generateMiceGPSBeaconPacket` |
| Tabla y símbolo | Las dos tablas (`/` y `\`) y superposición; símbolo por SSID | WebUI, `station_utils.cpp` |
| Ruta por defecto | `WIDE1-1`; se quita por encima de 200 km/h o 9000 m | `station_utils.cpp`, `sendBeacon` |
| Mensajes | Destinatario a 9 caracteres, `{nnn` con números de 1 a 999 | APRSPacketLib, `msg_utils.cpp` |
| Acuses | `ack` con el identificador recibido; reply-ack de APRS 1.2 (`{MM}AA`); cada copia recibida se confirma | `generateAckMessage`, `checkReceivedMessage` |
| Reintentos | 6 envíos: al momento y a los 30, 60, 120, 120 y 120 s; se paran con el acuse | `msg_utils.cpp` |
| Estado | Trama `>` cada 10 min como mucho, nunca pegada a otra emisión | `utils.cpp` |
| Telemetría | Base 91 en el comentario (`|…|`), secuencia 0 a 999, y `PARM.` / `UNIT.` / `EQNS.` como mensajes a uno mismo | `telemetry_utils.cpp` |
| Tramas de terceros | Las tramas `}` se leen con su cabecera | APRSPacketLib, decodificador |
| Digipeater: lo propio | No repite lo suyo, ni lo dirigido a él, ni lo que ya lleva su indicativo en la ruta | `msg_utils.cpp` |
| Ritmo de baliza | SmartBeaconing; intervalo fijo de 20 min como mínimo | `smartbeacon_utils.cpp`, `configuration.cpp` |

## 2. Corregido en esta revisión

| Punto | Qué pasaba | Qué hace ahora |
|---|---|---|
| **PHG / PHGR / DFS** | Se añadía detrás de una posición **comprimida**. Las extensiones de datos solo existen tras una posición sin comprimir (APRS101, cap. 7 y 9): ahí era texto del comentario y los mapas no dibujaban el alcance. | Con PHG / DFS activo la baliza va **sin comprimir** (`=DDMM.mmN/DDDMM.mmW#PHG5132`), y la altitud, si se envía, como `/A=nnnnnn`. Sin PHG nada cambia. |
| **Digipeater: primer salto** | Sustituía `WIDE1-1` estuviera donde estuviera en la ruta, también detrás de un salto aún sin usar (`EA7XXX,WIDE1-1`). | Solo actúa si `WIDE1-1` es el **primer salto sin usar**, como manda el algoritmo New-N. |
| **Ventana de duplicados** | 15 s. | 30 s, la habitual en los digipeaters APRS. |

| **Altura del PHG** | Con la altura a 0 se tomaba la altitud del GPS. El PHG pide la altura de la antena **sobre el terreno medio**, no sobre el mar: en una estación a 600 m de altitud el alcance salía muy exagerado. | Solo cuenta la altura escrita; con 0 se anuncian 10 pies. La WebUI lo explica. **Quien tuviera 0 debe escribir su altura real.** |
| **Respuesta automática `ping`** | Un mensaje que empezara por «ping» se contestaba solo con «pong, 73!». APRS desaconseja las respuestas automáticas por radio. | Es una opción (*Estación > Baliza (común) > Contestar «pong» a un «ping»*), **apagada de serie**. |
| **Boletines y grupos** | Solo se mostraban los mensajes dirigidos al indicativo propio. | `BLNn`, `ALL`, `QST`, `CQ`, `NWS…` y `SKY…` se muestran en pantalla y se guardan con el grupo delante (`[BLN1] texto`), sin acuse nunca; el mismo boletín, una vez cada 30 min. No en el modo tracker simplificado. |
| **Longitud del mensaje** | No había tope. | El cuerpo se recorta a los 67 caracteres de la especificación, sin partir una letra acentuada, y el registro avisa. |

Probado en el PC (`tools/test_aprs_rules.cpp`, 58 comprobaciones). Sin probar en placa ni en el aire.

## 3. Se aparta de la norma o es mejorable (sin tocar)

| Punto | Detalle | Propuesta |
|---|---|---|
| PHGR | El carácter de ritmo se añade tras `PHGphgd`. aprs.org lo describe como `PHGphgdr/`, con una barra final que aquí no se pone. | Confirmar con la referencia y con aprs.fi antes de tocarlo. |
| Consultas APRS | No contesta a `?APRSP`, `?APRSS`, `?APRST` ni `?PING?`. No es obligatorio. | Opcional. |

## 4. Sin comprobar

- **En el aire**: que aprs.fi y otros lean bien cada formato (Mic-E con cada estado, comprimida con altitud, PHG sin comprimir, telemetría).
- **Digipeater con FX.25 / IL2P** y con tramas de terceros: la sustitución de la ruta se ha leído, no probado.
- **Objetos e ítems** recibidos: la app los trata; en el tracker no se ha revisado qué se muestra.
- **Modo SAT / FM de la T-TWR** (ruta `ARISS`, AFSK 1200): fuera de esta revisión.
- **SSID del destino y rutas con SSID en Mic-E**: se usa lo que hace la biblioteca; no se ha contrastado con la especificación de Mic-E campo a campo.

## 5. LoRa APRS y la especificación

La especificación describe APRS sobre AX.25 a 1200 / 9600 baudios. El formato sobre LoRa (texto TNC2 con una cabecera de
3 bytes, `<\xff\x01`) no está en ella: es un estándar de hecho (OE5BPA, CA2RXU), el que usa la red LoRa-APRS. El tracker
lo sigue, así que es compatible con esa red; con FX.25 e IL2P la trama es AX.25 de verdad.
