# Radio y normas: qué aplica a un equipo APRS LoRa+

Copyright (C) 2026 Manuel - EA7JRS · GPL-3.0-or-later · *English: [COMPLIANCE_EN.md](COMPLIANCE_EN.md)*

Esta página dice qué normas de radio tocan a un equipo con este firmware, qué límites ponen y cómo comprobar la emisión
con sus métodos de medida. **Es orientación técnica, no asesoramiento legal**: manda tu autorización de radioaficionado,
el reglamento de tu país y el plan de bandas vigente. Los límites del firmware son una red de seguridad, no un
certificado.

Las normas de ETSI son gratuitas: se descargan de `https://www.etsi.org/deliver/` (buscador en
`https://www.etsi.org/standards-search`).

## 1. La idea en tres líneas

- **Con licencia de radioaficionado** y en bandas de aficionado, el equipo trabaja bajo tu autorización: potencia, ancho
  e identificación los fijan el reglamento y el plan de bandas de la IARU.
- **Sin licencia**, el mismo módulo de radio solo puede emitir como dispositivo de corto alcance (SRD) en 433 u 868 MHz,
  con los límites de la norma EN 300 220-2: mucha menos potencia que la de serie y un ciclo de trabajo máximo.
- El firmware **exige indicativo** y sale de serie con potencias de aficionado: **no es un equipo SRD tal como viene**.

## 2. Qué norma toca a cada radio de la placa

| Radio | Qué hace en el firmware | Norma de referencia | Leída |
|---|---|---|---|
| SX126x / SX127x / LLCC68 (LoRa, FSK, CW, balizas) | 430–440 MHz como aficionado (902–928 MHz en la Región 2) | Uso de aficionado: reglamento nacional y plan IARU. Equipo de aficionado vendido montado: **EN 301 783**. Uso sin licencia: **EN 300 220-2** | Sí (2026-12-27) |
| SA868 (T-TWR Plus, FM 1 W) | 144–146 y 430–440 MHz | Las mismas que arriba para el uso de aficionado | Sí |
| ESP32 (WiFi y Bluetooth, 2,4 GHz) | WebUI, app, OTA | EN 300 328; la cubre la certificación del módulo del fabricante | No: de memoria |
| Receptor GNSS | Posición y hora | EN 303 413 | No: de memoria |
| Compatibilidad electromagnética | Todo el equipo | Serie EN 301 489 | No: de memoria |

Las tres últimas filas están puestas de memoria, sin leer la norma: sirven para saber dónde mirar, no para citar cifras.

## 3. Equipo de aficionado: EN 301 783

*ETSI EN 301 783 V2.1.1 (2016-01): equipos de radioaficionado disponibles comercialmente; norma armonizada para el
artículo 3.2 de la Directiva 2014/53/UE.*

- **A quién obliga:** a quien pone en el mercado un equipo de aficionado montado. La norma no habla de kits ni de
  equipos construidos o modificados por el propio aficionado. La Directiva deja fuera, en su anexo I, los equipos de
  radioaficionado que no se comercializan y los kits para aficionados (esto último está de memoria: compruébalo en la
  Directiva si vas a vender equipos).
- **Para qué nos sirve aunque no obligue:** dice qué medir y con qué ancho de referencia.

| Qué | Límite | Cómo se mide |
|---|---|---|
| Emisiones no deseadas del emisor, en la antena, por encima de 30 MHz | −(43 + 10·log P) dBc o −70 dBc, lo que sea menos exigente. Con las potencias de estas placas equivale a **−13 dBm** en valor absoluto | Ancho de referencia de 100 kHz de 30 MHz a 1 GHz y de 1 MHz por encima; no se mide a menos de 62,5 kHz de la portadora |
| Emisor en reposo y receptor | −57 dBm hasta 1 GHz, −47 dBm por encima | Los mismos anchos |
| Señal de prueba en modos digitales | La que declare el fabricante, a su velocidad, con la mayor potencia de pico | — |

La norma no pone límite al ancho ocupado ni a los chasquidos de manipulación: eso lo fija el plan de bandas (ver el
apartado 5).

## 4. Uso sin licencia: EN 300 220-2

*ETSI EN 300 220-2, dispositivos de corto alcance de 25 a 1000 MHz. Cifras leídas del **borrador final V3.3.1
(2025-01)**; comprueba la versión publicada antes de darlas por definitivas.*

### 4.1 Bandas y límites

| Banda | Frecuencias | Potencia máxima (p.r.a.) | Ciclo de trabajo | Ancho máximo |
|---|---|---|---|---|
| H | 433,050–434,790 MHz | 10 mW | ≤ 10 % | 1,74 MHz |
| I | 433,050–434,790 MHz | 1 mW (y −13 dBm / 10 kHz si el ancho pasa de 250 kHz) | sin límite | 1,74 MHz |
| J | 434,040–434,790 MHz | 10 mW | sin límite | 25 kHz |
| M | 868,000–868,600 MHz | 25 mW | ≤ 1 % o acceso educado | 600 kHz |
| N | 868,700–869,200 MHz | 25 mW | ≤ 0,1 % o acceso educado | 500 kHz |
| O | 869,400–869,650 MHz | 500 mW | ≤ 10 % o acceso educado | 250 kHz |
| V | 863–870 MHz, con saltos de frecuencia | 25 mW | ≤ 0,1 % | 100 kHz por canal, 47 canales como mínimo |

- **Ciclo de trabajo:** tiempo total emitiendo dentro de **una hora**, en toda la banda permitida. Un 10 % son 6 minutos
  por hora; un 1 %, 36 segundos.
- **«Acceso educado»:** escuchar antes de emitir con los tiempos de la norma, en lugar del ciclo de trabajo.
- **Saltos de frecuencia (banda V):** cada salto dura 400 ms como mucho. La norma no trae reglas de saltos para 433 MHz.

### 4.2 Lo que eso significa para este firmware

| | De serie en el firmware | Límite SRD en 433 MHz (banda H) |
|---|---|---|
| Potencia | 20 dBm (100 mW) en el perfil; hasta 22 dBm según la placa y 30 dBm en la T-Beam 1W | 10 dBm (10 mW) **radiados**, contando la antena |
| Ciclo de trabajo | El que salga de las balizas y del digipeater; el firmware lo calcula y lo muestra, no lo limita | 6 minutos por hora |
| Indicativo | Obligatorio | No existe |

- El canal de APRS LoRa de 433,775 MHz cae dentro de la banda SRD, pero **emitir ahí a 100 mW solo lo ampara la
  licencia**. El de 439,9125 MHz está fuera de la banda SRD: es solo de aficionado.
- En la Región 1 **868 MHz no es banda de aficionado**: ahí solo vale el régimen SRD, con sus 25 mW y su 1 %.
- En 433,050–434,790 MHz el aficionado comparte la banda con estos dispositivos y con las aplicaciones ICM, y tiene que
  aceptar su interferencia (en España, anexo I, 3.4 del reglamento; ver `LRFHSS_BALIZA.md`).

### 4.3 Límites de emisión de la norma

| Qué | Límite |
|---|---|
| Emisiones no esenciales, emitiendo | −36 dBm hasta 1 GHz (−54 dBm en 87,5–118, 174–230 y 470–694 MHz) y −30 dBm de 1 a 6 GHz |
| Emisiones no esenciales, en recepción o reposo | −57 dBm hasta 1 GHz, −47 dBm por encima |
| Potencia transitoria (lo que salpica al encender y apagar la portadora) | 0 dBm de pico a 400 kHz o menos de la frecuencia, −27 dBm más lejos, en 1 kHz de ancho de referencia |
| Canal adyacente (canales de 25 kHz o menos) | −15 dBm en el adyacente y −20 dBm en el siguiente |
| Fuera de banda (canales de más de 25 kHz) | Máscara de 0 dBm en el borde del canal a −36 dBm a 2,5 anchos de canal, en 1 kHz |
| Ancho ocupado | El que contiene el 99 % de la potencia; no puede pasar del máximo de la banda |
| Estabilidad de frecuencia | La señal entera tiene que quedar dentro del canal en todo el margen de temperatura y tensión |
| Bloqueo del receptor | Seguir recibiendo con una señal no deseada de −69 dBm a 2 MHz y de −44 dBm a 10 MHz |

Los módulos LoRa de las placas se venden certificados con esta norma **a la potencia y con la antena de su
certificado**; cambiar el firmware, la potencia o la antena deja ese certificado sin valor para el conjunto.

## 5. Cómo comprobar tu emisión

Con un receptor SDR y un atenuador (o una antena de prueba a distancia fija), siguiendo los métodos de las dos normas:

1. **Armónicos y espurias.** Mira 2f y 3f (867 y 1301 MHz para 433,775) y el entorno de la portadora. Referencia: −13 dBm
   como aficionado, −36 dBm como SRD. Un filtro paso bajo a la salida es lo que más ayuda en las placas de 1 W.
2. **Ancho ocupado (99 %).** LoRa a 125 kHz, FSK G3RUH a 9600 y 4800, LR-FHSS: compáralo con el del plan de bandas
   (125 kHz para datos tipo LoRa en la Región 1).
3. **Chasquidos de CW.** En *zero span* con retención de máximos, a unos kHz de la portadora, manipulando puntos. Desde
   la 5.5.14 la portadora sube y baja en 3,4 ms; antes lo hacía en 0,2 ms. Es la medida de «potencia transitoria».
4. **Estabilidad.** Frecuencia en frío y tras unos minutos emitiendo; el ajuste de ppm del firmware la corrige
   (`WSPR_CALIBRACION.md`).
5. **Ciclo de trabajo.** El tiempo en el aire de cada trama sale en la pantalla; súmalo por hora si
   piensas en digipeater, SSDV o balizas frecuentes.

Nada de esto se ha medido en laboratorio: son las referencias para que cada cual mida su equipo.

## 6. Qué hace ya el firmware

- **Indicativo validado** para emitir.
- **Plan de bandas por región IARU** en la WebUI: avisa de frecuencias fuera de la banda de aficionado y ofrece los
  canales del plan en cada modo.
- **T-TWR Plus:** la emisión está limitada a las bandas de aficionado de la región que da el GPS.
- **LR-FHSS:** no emite si la señal se sale de la banda y avisa por encima de 125 kHz de ancho.
- **Tiempo en el aire** calculado y mostrado por trama.
- **No limita** el ciclo de trabajo ni baja la potencia a valores SRD: eso es cosa del operador.

## 7. Fuentes

- ETSI EN 301 783 V2.1.1 (2016-01), leída el 2026-12-27.
- ETSI EN 300 220-2 V3.3.1, borrador final (2025-01), leído el 2026-12-27. La tabla de CEPT (`docdb.cept.org`) confirma
  las bandas 433,05–434,79 y 862–870 MHz para SRD no específicos.
- Reglamento español y plan IARU R1: los que ya cita `LRFHSS_BALIZA.md`.
- Sin leer para esta página: Directiva 2014/53/UE, EN 300 328, EN 303 413, EN 301 489.
