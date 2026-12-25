# APRS LoRa+ tracker 5.5.12

Lectura de las tramas recibidas con el núcleo común `aprs-core`, correcciones de mensajes y de SmartBeaconing, y dos
novedades para la T-TWR Plus: APRS FSK 4800 y filtro de CW.

> **Estado de pruebas:** compila en la CI y pasa las pruebas del repositorio en el PC (reglas APRS, lector de tramas con
> los vectores comunes, localizador, giro de SmartBeaconing, Mic-E, módem G3RUH). **Nada de esta versión se ha probado en
> una placa ni en el aire.**

## Lo mismo en todos los equipos

El tracker lee ahora lo que recibe con `aprs-core` (`lib/aprs_core`, `src/aprs_rx.cpp`), el mismo lector que el DM-32
(WAVE-X+), y se comprueba con los mismos vectores APRS (`tools/aprs.tsv`). Lo que se emite lo sigue armando
APRSPacketLib.

## Qué cambia

| | Antes | Ahora |
|---|---|---|
| **Mensajes que empiezan por «ack»** o con `:!` / `:=` en el texto | Se perdían o se tomaban por otra cosa | Se guardan y se muestran |
| **Acuse incluido** (`{12}34`) | Se confirmaba «ack12}34» | Se confirma «12», y «34» confirma el nuestro |
| **Llaves en el texto** («llaves {raras} aqui») | Cortaban el mensaje y se confirmaba un número falso | Son texto |
| **Mensajes repetidos** | Solo se comparaba con el último guardado: un reintento con otro mensaje en medio se guardaba dos veces, y el mismo texto enviado de nuevo no se guardaba | Por remitente, número y texto durante una hora |
| **Posiciones** con hora y sin mensajería, Mic-E dañadas, minutos imposibles, GPS en crudo, ítems | Lectura distinta a la de otros equipos | Se leen o se rechazan igual que en los demás |
| **Estaciones meteorológicas** | El viento salía como rumbo y velocidad de la estación | Viento, nieve y datos sin medir bien leídos |
| **Comentario** | Arrastraba el rumbo, el PHG o el `!DAO!` | Limpio |
| **SmartBeaconing, giros** | Ángulo calculado con km/h: balizaba con giros menores | Con mph, como HamHUD y Dire Wolf (a 50 km/h con «APRS standard», 38° en vez de 34°) |
| **PHGR** | `PHG51324` | `PHG51324/`, con la barra que pide aprs.org; sin ella la tasa se leía como comentario |
| **Localizador** | `SJ00AA` en 180° E; en el borde de un cuadro podía salir el vecino | `AJ00AA`; divisores exactos (casos de la IARU) |
| **Mic-E** | «Emergency!» | «Emergency» |
| **Selector de modos** | «APRS FSK 9600» | «APRS FSK» |

## T-TWR Plus

- **APRS FSK 4800**: G3RUH a media velocidad, además de 9600. Se elige en el perfil FSK. Es el modo que usa el DM-32
  con WAVE-X+.
- **Filtro de CW y ZIN**: en la escucha de CW, un paso de banda centrado en el tono y la medida del tono recibido en Hz
  para centrar la sintonía. Las placas LoRa no lo llevan: reciben CW por nivel del chip, sin audio que filtrar.

## WebUI

- **Presets de frecuencia por región**: baliza CW, telegrafía, FT8 / FT4 / FST4W, RTTY y DAPNET / POCSAG ofrecen los
  canales de la región IARU en un desplegable; la entrada a mano sigue.
- **Baliza CW y telegrafía, separadas**: la baliza usa el segmento de balizas y la telegrafía la frecuencia de
  actividad. Antes la lista las mezclaba.

## Atención al actualizar

- **SmartBeaconing**: con los mismos ajustes el tracker baliza algo menos en los giros suaves. Es el comportamiento de
  referencia; si quieres el de antes, baja la pendiente de giro del perfil.
- **PHGR**: la baliza lleva un carácter más (la barra).

## Sin hacer

- **Consultas APRS** (`?APRSP`, `?PING?`…): el tracker no las contesta.
- La emisión sigue con APRSPacketLib; solo la lectura ha pasado a `aprs-core`.
