# LoRa APRS Tracker V5.5.16 — Manual de usuario

**Placa de referencia:** LilyGO T-Beam S3 Supreme (ESP32-S3, SX1262, GPS u-blox M10, pantalla OLED 128×64)
**Base:** LoRa APRS Tracker V4.0.1 de CA2RXU, con las mejoras para T-Beam S3 Supreme y la interfaz de pantallas APRS de EA7JRS.
**Qué es APRS LoRa+:** una ampliación y mejora de los firmwares de CA2RXU. Añade diferentes modos de transmisión y mejoras que reúnen lo último de los estándares del protocolo APRS (FX.25, IL2P con CRC, PHG, PHGR, DFS y CAD mejorado), además de cálculos algorítmicos de base científica de Meteorología, Astrofísica, Física, Navegación Marítima y Navegación Astronómica.
**Novedades de la 5.5.16:** ver el apartado 58 (reglas comunes de indicativo y ruta, ancho de recepción FSK según la velocidad). **Novedades de la 5.5.15:** ver el apartado 57 (velocidad APRS FSK 9600/4800 desde el equipo, 432,500 como APRS FSK de R1, WSPR con la ppm de serie, CW lento más robusto). **Novedades de la 5.5.14:** ver el apartado 56 (telegrafía: emisión, recepción, manipulador con peso y búsqueda de centro). **Novedades de la 5.5.13:** ver el apartado 55 (arreglo del selector de velocidad FSK, IL2P con la corrección al máximo). **Novedades de la 5.5.12:** ver el apartado 54 (lectura con el núcleo APRS común, mensajes, SmartBeaconing; FSK 4800 y filtro de CW en la T-TWR). **Novedades de la 5.5.11:** ver el apartado 53 (correcciones de APRS: PHG, digipeater, boletines, mensajes; presión sin GPS). **Novedades de la 5.5.10:** ver el apartado 52 (WebUI nueva, intervalo de baliza por perfil con mínimo de 20 min, PHG / DFS). **Novedades de la 5.5.9:** ver el apartado 51 (vuelta de NimBLE-Arduino a la 2.5.2 para recuperar el Bluetooth). **Novedades de la 5.5.8:** ver el apartado 50 (el estado APRS anuncia la versión del firmware). **Novedades de la 5.5.7:** ver el apartado 49 (vuelta a espressif32 8.0.0 para recuperar el Bluetooth). **Novedades de la 5.5.6:** ver el apartado 48 (plataforma espressif32 9.0.0, tema automático de la WebUI, iGate `APLJRG`). **Novedades de la 5.5.5:** ver el apartado 47 (librerías al día, TCXO). **Novedades de la 5.5.4:** ver el apartado 46 (emergencias Mic-E con ambigüedad de posición, digipeater). **Novedades de la 5.5.3:** ver el apartado 45 (datos de las páginas para APRS LoRa+ Display, tramas enteras de los satélites, 9600 en el modo SAT de la T-TWR, APRS de la ISS en 437,825 MHz, ahorro de batería y mejoras de las balizas LR-FHSS, WSPR, CW y FT8 / FT4). **Novedades de la 5.5.1:** ver el apartado 44 (descarga a la app de la imagen SSDV recibida y MUF medida por ionosonda en la vista HF). **Novedades de la 5.5.0:** ver el apartado 43 (RadioLib 8, modos SSDV / RTTY / POCSAG, WebUI por la red local, decodificador CW adaptativo con macros y trainer, presets de frecuencia por modo con el plan de bandas IARU, suelo mínimo entre balizas). **Novedades de la 5.4.9:** ver el apartado 42 (estado propio una vez, modo de arranque por USB). **Novedades de la 5.4.8:** ver el apartado 41 (botón con la pantalla apagada, CLOCK > EME, Config check de la WebUI y `/api/status`). **Novedades de la 5.4.7:** ver el apartado 40 (SUN y MOON con datos de este instante y seguimiento con el rotor, SPACE WX con SSN, viento solar y el código de colores de NOAA, vista HF, pronóstico con el tiempo de internet, identificador APRS oficial `APLJRT`). **De la 5.4.6:** apartado 39 (pantallas TFT y OLED más aprovechadas, CLOCK > SUN y MOON, avisos oficiales enteros en el tracker, ventanas de mensaje y de alarma, baliza LR-FHSS arreglada, MAPRS). **De la 5.4.4:** pantallas a color (Heltec Wireless Tracker y T-Deck) a todo el ancho con los colores de la app, tema claro / oscuro / automático, bienvenida con el logo a color e iconos APRS a color; GPS > GNSS (constelaciones, bandas L1 / L5, PPS, cielo); SYSTEM > BATTERY (estado, tiempo que queda, ahorro automático); audio de FM más limpio en la T-TWR Rev2.1. **De la 5.4.3:** hora por NTP (`ntp.roa.es`) cuando no hay GPS y la luna en CLOCK (apartado 12), el rotor sigue el sol o la luna, fuerza Beaufort en TELEMETRY, la app distingue el firmware oficial de uno modificado (huella `elf` en el evento `info`), botón de donativo en *About* de la WebUI y grupo **Náutica** del instalador web (plotter e instrumento de viento). **De la 5.4.1:** apartado 37. **De la 5.4.0:** apartado 36. **De la 5.3.4 y la 5.3.5:** apartados 34 y 35. **Novedades de la 5.2.1:** LAST APRS muestra el icono del símbolo APRS de la estación; ALTIMETER marca velocidad vertical 0 con el tracker parado. **De la 5.2.0:** modo **WSPR beacon** (capítulo 22). **De la 5.1.0:** selector de modo al arrancar (APRS LoRa / APRS FSK 9600 / MORSE), FSK 9600 AX.25 G3RUH, plan de bandas IARU en la WebUI y modo MORSE con macros, manipulador, escucha CW y trainer (capítulos 19 a 21).
**Documentos relacionados:** `GUIA_RAPIDA.md` (una página), `releases/RELEASE_5.1.0.md` (novedades y cambios), `APRS_PANTALLAS_TRACKER.md` (notas técnicas y estado de pruebas).

> Las imágenes de este manual son **capturas simuladas** (se dibujan en un simulador de 128×64 con el mismo código de las pantallas, no son fotos de la placa real).

---

## 1. Introducción

Esta versión sustituye la pantalla de información del Tracker por una interfaz de **11 páginas** al estilo Meshtastic, pensada para manejarse con **un solo botón** y para ser legible en una OLED de 128×64. Todo lo que ya hacía el Tracker (balizas, SmartBeaconing, mensajes, digipeater, perfiles, AIS, menú de configuración) sigue funcionando igual; las pantallas lo muestran y añaden herramientas nuevas: lista de estaciones con GO TO, brújula con declinación WMM, altímetro con QNH, reloj con orto y ocaso, estado de radio, pronóstico meteorológico, alarmas de emergencia y baliza SOS.

**Qué necesitas:**
- Una placa con pantalla y botón de usuario. Las pantallas están activas en todas las placas con pantalla salvo `HELTEC_WSL_V3_TNC` (sin pantalla). Algunas funciones (SOS por botón) requieren `BUTTON_PIN`.
- Para algunas páginas hace falta hardware concreto: barómetro/humedad (BME280, BMP280 o BME680) para TELEMETRY y el QNH barométrico; magnetómetro e IMU para la brújula con la placa quieta; RTC para la hora sin GPS. Sin ellos la página lo indica (`---`, `no sensor`).

---

## 2. Manejo

### 2.1 El botón

![Cabecera y barra de iconos](img/marco.png)

| Gesto | Pantalla normal | Submenú abierto |
|---|---|---|
| **1P** — pulsación corta | Siguiente página | Siguiente opción del submenú |
| **LP** — pulsación larga | Abre el submenú de la página | Ejecuta la opción marcada |
| **2P** — doble pulsación | Menú clásico de configuración | Cierra el submenú |
| **3 o 4 pulsaciones** | Menú de WiFi AP (como en el Tracker original) | — |
| **5 cortas, o SOS en morse** | Baliza de emergencia (§9) | — |

Con un teclado (T-Deck, etc.) las flechas arriba/abajo hacen de página anterior/siguiente.

Reglas generales:
- Desde el **menú clásico**, 2P vuelve a las pantallas.
- Un submenú se cierra solo a los 10 s sin pulsar.
- En listas con cursor (MESSAGES y STATIONS en modo *Browse*): 1P mueve el cursor, LP abre/ejecuta, 2P sale.
- *Display off* (en MAIN) apaga la pantalla a mano; una pulsación vuelve a encenderla.

### 2.2 Cabecera y barra de iconos

- **Cabecera:** a la izquierda el **% de batería**; en el centro el **título** de la página; a la derecha una **etiqueta** según la página (modo de baliza, región LoRa, fuente de hora, tipo de fix…). Si hay una emergencia en curso, «SOS» parpadea ahí en todas las páginas.
- **Barra de iconos** (abajo): aparece al cambiar de página y se oculta sola a los 3 s. Resalta la página actual.
- **Avisos breves** (recuadro en el centro): confirmaciones como «Counters reset» o «SOS sent #1».

### 2.3 Pantalla de bienvenida y selector de modo

Al arrancar: logo «APRS LoRa+», **CA2RXU** arriba a la izquierda, la **versión** arriba a la derecha y debajo tu **indicativo sin SSID**.

Después aparece **SELECT MODE** (ver capítulo 19): *APRS LoRa*, *APRS FSK 9600*, *MORSE / CW* o *WSPR beacon*. Pulsación corta = siguiente, larga = aceptar; sin pulsar, a los 8 s arranca el último modo APRS usado.

### 2.4 Orden de las páginas

MAIN → MESSAGES → LAST APRS → STATIONS → GPS → COMPASS → ALTIMETER → TELEMETRY → CLOCK → LORA → SYSTEM → (vuelve a MAIN). Es el orden de los dos modos APRS. El modo MORSE tiene una única pantalla (capítulo 21).

### 2.5 Ajustes que se recuerdan

Se guardan en la memoria flash y sobreviven a un reinicio: unidades, formato de coordenadas, modo de rumbo, norte verdadero/magnético, declinación, zona horaria y formato de hora (`/pagesCfg.dat`); constelaciones GNSS (ahora en la sección GPS de la WebUI, ya no en `/gps_gnss.dat`); potencia de LoRa por perfil (`/loraPower.dat`); y el historial de mensajes (`/aprsMsgLog.txt`). La lista de estaciones oídas **no** se guarda (vive en RAM).

---

## 3. MAIN — pantalla principal

![MAIN](img/main.png)

| Fila | Contenido |
|---|---|
| 1 | Indicativo y símbolo; a la derecha la **cuenta atrás** de la próxima baliza (`TX 14m10s`; `<` = con SmartBeaconing puede salir antes; `TX manual`; `TX now`) |
| 2 | Fecha y hora UTC |
| 3 | Posición del GPS (`FIX` si hay fix, `~` si es la última conocida, `WAITING FOR GPS`, `GPS SLEEP`) |
| 4 | Locator Maidenhead de 6 caracteres, región LoRa (Eu, PL, UK, US, AIS) y satélites con calidad HDOP (`+` buena, `-` regular, `X` mala) |
| 5 | Última estación recibida y hace cuánto |
| 6 | `** NEW MSG: n **` si hay mensajes sin leer; si no, altitud, velocidad y rumbo |

**Etiqueta de la cabecera:** **A** = balizas automáticas, **S** = SmartBeaconing, **M** = manual.

**Submenú (LP):**
- **Send beacon** — transmite una baliza ahora.
- **Beacon mode** — alterna entre automático/SmartBeaconing y manual. En manual no sale ninguna baliza automática.
- **Next profile** — siguiente perfil de baliza (indicativo/SSID).
- **Send SOS** — inicia la cuenta atrás de la baliza de emergencia (§9). Durante una emergencia aparece **Cancel SOS** al principio.
- **Display off** — apaga la pantalla.
- **Config menu** — menú clásico de configuración.

---

## 4. MESSAGES — mensajes

![MESSAGES](img/messages.png)

Lista de mensajes **recibidos y enviados**, el más reciente arriba, con hora. Iconos: sobre = recibido; flecha = enviado; los enviados indican si fueron confirmados o `NO ACK`. Abajo: total y nuevos. El LED de mensaje se apaga al leer los que estaban pendientes.

**Submenú de la lista (5.2.12):** **Read / reply** (abre ya el mensaje recibido sin leer más reciente, o el último recibido), *Browse list* (cursor), *Mark all read*, *Delete all*. Abajo, la lista indica `N new  Hold: read`. **Para contestar:** LP (menú) → LP en *Read / reply* → LP (menú del mensaje) → *Quick reply* → 1P elige el texto → LP envía. Funciona igual en APRS LoRa y APRS FSK.
**En *Browse*:** 1P baja, LP abre el mensaje, 2P sale.
**Detalle del mensaje** (con texto en varias líneas): **Reply** (solo con teclado: abre la escritura con el destinatario puesto), **Quick reply**, **Delete**.

**Respuestas rápidas:** QSL, 73, TNX, WAIT, CALL ME, QSY CQ VHF, QSY CQ UHF, QSY RPT LOCAL. Se envían **pidiendo confirmación** y aparecen en la lista como enviados.

Cuando llega un mensaje se oye el pitido de mensaje (si está activado) y el LED parpadea hasta que lo lees.

---

## 5. LAST APRS — última estación oída

![LAST APRS](img/last_aprs.png)

Muestra la última estación recibida (se puede navegar hacia las anteriores). Tiene **dos vistas** (opción *Next view*):

- **Vista 1:** indicativo, antigüedad, tipo (MOBILE, FIXED, OBJECT, WX, DIGI, IGATE…), equipo (por el tocall o el sufijo Mic-E, según la lista oficial aprs-deviceid de Hessu OH7LZB, CC BY-SA 2.0: p. ej. *Yaesu FT5D*), distancia y rumbo desde ti, y a la derecha de las filas 3 a 6 el **icono APRS** del símbolo de la estación (28 px en las OLED, 40 px a color en las pantallas TFT) (tablas primaria y secundaria, con la letra o el dígito de superposición en el centro; si la estación no ha enviado símbolo se dibuja una mini brújula hacia ella), velocidad/rumbo/altitud si es móvil, S-meter (`S 8`, `S 9+10`), nº de paquetes y estado (en Mic-E: *In Service*, *Emergency!*…).
- **Vista 2:** indicativo, locator, coordenadas, comentario completo (con salto de línea) y el camino (`via WIDE1-1*`). Para estaciones meteorológicas muestra T, Hr, presión, viento y lluvia.

**Submenú:** *Next view*, *Older station*, *Newer station*, **GO TO** (§7), *Back*.

---

## 6. STATIONS — estaciones oídas

![STATIONS](img/stations.png)

Lista de hasta **20 estaciones** con una letra de tipo, indicativo, distancia y antigüedad. **Rumbo en grados** hacia cada estación (5.4.6): en las pantallas a color va en su propia columna, entre la distancia y la antigüedad; en las OLED de 128 px no cabe, así que la última columna alterna cada 3 s entre antigüedad y rumbo, y la fila de abajo indica cuál se ve (*AGE* o *BRG*). Sin posición propia o de la estación, el rumbo sale como `---`.

![STATIONS: antigüedad y rumbo alternos (OLED)](img/stations_brg.png) Letras: **M** móvil, **F** fija, **O** objeto, **W** meteorológica, **D** digipeater, **I** iGate, **m** solo mensajes, **s** estado, **t** telemetría. La cabecera indica el filtro activo y el número de estaciones; abajo el orden.

**Submenú:**
- **Browse** — cursor sobre la lista (1P baja, **LP = GO TO** a la estación marcada, 2P sale).
- **Sort** — *recent*, *nearest* (más cercana) o *by name*.
- **Filter** — *all*, *position* (solo con posición), *mobile*, *fixed*, *WX*, *digi*.
- **Clear list** — borra la lista.

Un paquete sin posición (un mensaje, un estado) **no** borra la última posición conocida de esa estación. Las estaciones sin posición se muestran con `---` en distancia.

---

## 7. GO TO — ir hacia una estación

GO TO abre **COMPASS** con la estación como destino. Se puede lanzar desde LAST APRS, desde STATIONS (modo *Browse*) y desde la pantalla de alarma de emergencia. La cabecera pasa a `TO <indicativo>` y la brújula muestra rumbo (`B055`), distancia y tiempo estimado de llegada. Al llegar a **menos de 50 m** suena un pitido; se rearma al alejarte de 80 m. Si la estación no tiene posición conocida, aparece «Station has no position».

---

## 8. GPS

![GPS](img/gps.png)

| Fila | Contenido |
|---|---|
| 1 | Latitud (en la formato elegido; **DD con 6 decimales** solo en esta página, 4 en el resto) |
| 2 | Longitud |
| 3 | Locator de 8 caracteres y altitud (`A=41m`, barométrica o GPS) |
| 4 | Satélites usados/vistos, HDOP, calidad según el HDOP (IDEAL, EXCEL, GOOD, MODER, FAIR, POOR) |
| 5 | Velocidad y rumbo con punto cardinal |
| 6 | Hora UTC, constelaciones activas (`GE+S` = GPS + Galileo + SBAS) y edad del fix |

La cabecera indica el tipo de fix (`3D`, `2D`, `NO FIX`).

**Submenú:**
- **GPS on/off** — enciende o apaga el receptor a mano (ahorra batería).
- **Coords** — formato: **DD** (37.389120N), **DDM** (37 23.347N) o **DMS** (37 23'20.8"N).
- **Units** — **metric**, **imperial** o **nautical**. Afecta a todas las páginas (distancias, velocidades, altitudes).
- **SBAS** — activa o desactiva SBAS (EGNOS).
- **Constellations** — GPS, Galileo, BeiDou, GLONASS, QZSS (cada una se activa/desactiva y se guarda).

> Cambiar de constelación reinicia el receptor: puedes perder el fix unos segundos. Funciones GNSS, SBAS y constelaciones disponibles en el u-blox M10 de la Supreme.

---

## 9. COMPASS — brújula

![COMPASS](img/compass.png)

Rosa de los vientos con el rumbo arriba. Sin destino muestra el rumbo propio; con destino (GO TO o *Target: on*) muestra además una flecha hacia la estación, el **rumbo (B)**, el **error de rumbo** respecto a tu dirección (`+123>` gira a la derecha, `-104<` a la izquierda), la distancia y el **ETA**. `ARRIVED` al llegar.

El rumbo se obtiene fusionando el **giroscopio**, el **magnetómetro** y el **rumbo GPS** (con velocidad suficiente). La etiqueta de la cabecera dice la fuente: `MAG`, `GPS`.

**Submenú:**
- **Target** — activa o desactiva el destino.
- **Next station** — cambia de estación destino.
- **Heading** — *auto* (fusión), *MAG* (solo magnetómetro) o *GPS* (solo rumbo GPS).
- **North** — norte **verdadero** (`T`) o **magnético** (`M`).
- **Declination** — abre un segundo nivel: modo **Auto** (modelo **WMM2025**, con tu posición y fecha) o manual, con ajustes de ±0,5° y ±5°.
- **Reset align** — olvida el desfase de alineación aprendido del magnetómetro («Alignment reset»).

La declinación automática usa el modelo WMM2025 (válido hasta ~2030). Si no hay posición o fecha, se usa la manual.

---

## 10. ALTIMETER — altímetro

![ALTIMETER](img/altimeter.png)

- **Altitud** grande, **velocidad vertical** (`VS -1.1m/m`; con el tracker parado más de 10 s, según el GPS (< 1,5 km/h) o el acelerómetro, marca `VS 0.0m/m` en lugar del ruido del barómetro o del GPS) y **QNH** en uso (con `*` si es manual).
- **Ascenso/descenso** acumulados (`+151 -122`) y máximo/mínimo (`H56 L-13` o `Max56 Min-7`).
- **Perfil de altitud**: gráfico de hasta varias horas en memoria fija (resolución decreciente).
- La cabecera indica la fuente: `BARO` (barómetro corregido con GPS) o `GPS`.

**Submenú:**
- **Span** — *full* (todo el perfil), *half* (última mitad) o *10 min*.
- **Reset profile** — borra el perfil de altitud y empieza de nuevo.
- **QNH** — segundo nivel: **Auto** (se aprende del GPS) o manual (±1 y ±0,1 hPa; sirve para fijarlo con un METAR o una estación cercana). Rango 900–1090 hPa.

---

## 11. TELEMETRY — meteorología y pronóstico

![TELEMETRY](img/telemetry_alarma.png)

Página de sensores (necesita **Telemetry** activada en la web de configuración y un BME280, BMP280 o BME680):

| Fila | Contenido |
|---|---|
| 1 | Temperatura, punto de rocío, humedad (`23.4°C 11.8°C 48%`, centrada) |
| 2 | Presión y **tendencia barométrica** de 3 h (RISING, FALLING…) |
| 3 | Gas e **IAQ** estimado: **solo aparece con BME680**; sin él la línea se oculta y las demás suben |
| 4 | **Pronóstico** (`Fcst: Clouding over`) |
| 5 | Motivo: cambio de presión en 3 h (`-3.4 hPa/3h`; `3h trend: wait` sin historia suficiente) |
| 6 | **Base de nubes** (Hennig, (T−Td)·125 m) y tipo de aire (`Cloud 750m Cumulus`); desde las 18:00 locales, si la mínima estimada es ≤ 0 °C, `FROST risk Tmin -1°C` |
| 7 | Sin BME680 y con descenso de presión y base < 600 m: `Fog/rain likely 80%` |

**Reglas añadidas (5.2.3):** matriz de decisión con presión, cambio en 3 h y T−Td (caída fuerte < −1,5 hPa con P < 1010 y T−Td ≤ 3 → *Severe storm*; caída fuerte con P > 1020 y T−Td > 8 → *Sudden change*; estable ±0,5 con P > 1016 y T−Td > 10 → *Fair, anticyc.*; subida fuerte > +1,5 con P < 1008 y T−Td ≤ 4 → *Passing showers*), base de nubes de Hennig, tipo de aire por T−Td (≤ 3 saturado; < 10 cúmulos; ≥ 12 seco) y helada nocturna `Tmin = T18 − 0,55·(T18 − Td18) − 2` con la muestra de las 18:00 locales (necesita hora válida y que el tracker esté encendido a esa hora; vale 16 h). No se implementa el índice Z de Zambretti: su tabla de condiciones no estaba disponible.

**Cómo se calcula el pronóstico:** reglas sencillas con la presión (reducida a nivel del mar cuando se conoce la altitud), la tendencia de 3 h, la humedad y la diferencia T−Td. Resultados posibles: *Fair, stable*, *Fair*, *Fair, improving*, *Improving*, *Clearing*, *Clearing, windy*, *Little change*, *Overcast, damp*, *Turning cloudy*, *Clouding over*, *Showers possible*, *Rain likely*, *Rain/wind soon*, *Storm/gale risk*, *Fog/dew likely*, *Unsettled*. Hasta que hay tendencia (1 h de datos) muestra `(trend wait)`.

> Es un pronóstico **local y orientativo**, no un modelo meteorológico: no sustituye al parte oficial ni al de un barco o montaña.

---

## 12. CLOCK — reloj

![CLOCK](img/clock.png)

Hora local grande, segundos, fecha con día de la semana, línea de **UTC y zona** (`UTC 00:30  CEST +2`) y **orto y ocaso** con la duración del día (`Sun 08:37-19:39 11h02`, calculado a partir de tu posición con el lugar preciso del sol en el momento del orto y del ocaso: menos de un segundo de error). Cada 4 s esa línea se alterna con la **luna**: iluminada, `+` creciente o `-` menguante, y horas locales de salida y puesta (`Moon 61%+ 10:07-21:30`; `--:--` si ese día no sale o no se pone), con las fórmulas del plotter (Meeus).

La cabecera indica la fuente de hora: `GPS`, `NTP`, `DAPNET`, `RTC` (con la antigüedad de la última sincronización) o `SYS`. Sin hora válida aparece `NO TIME`.

**De dónde sale la hora (5.4.3)**, con las mismas reglas que el resto de equipos APRS LoRa+: manda el **GPS**; sin GPS, **NTP** en cuanto el tracker tiene WiFi como cliente (KISS por TCP, salida NMEA por TCP, rotor por la red): `ntp.roa.es`, la hora oficial de España (Real Instituto y Observatorio de la Armada), con `hora.roa.es` y `pool.ntp.org` de reserva; después el **RTC** (T-Beam Supreme, que se pone al día con el GPS y con NTP) y la hora de **DAPNET**. El evento BLE `info` lo dice en `clk` (`src`, `age`, `ntp`). La T-Beam v0.7 va sin NTP (no le cabe el cliente SNTP en la IRAM).

**Submenú:**
- **Zone** — segundo nivel: *auto EU* (CET/CEST con cambio horario europeo automático), *UTC* o manual (±0,5 h).
- **Format** — 24 h o 12 h (AM/PM).
- **Sync from GPS** — pone el reloj con la hora del GPS; si el GPS aún no tiene hora válida avisa «No GPS time».

**SUN y MOON** (1P en CLOCK, otra 1P pasa de SUN a MOON; 2P vuelve): datos de este instante. SUN: azimut con el rumbo en 16 puntos, altura aparente (con la refracción) y si sube o baja, cuánto falta para la puesta o la salida, declinación, ecuación del tiempo y la **sombra** (largo de la sombra de un palo vertical, en veces su altura), con el arco del día y el sol en su sitio. MOON: fase, parte iluminada y si crece (`+`) o mengua (`-`), edad en días, azimut, altura y distancia en km; en la cabecera, la próxima salida (`R`) o puesta (`S`); el disco con su fase, mares y cráteres.

**Seguir al sol o a la luna con el rotor:** con el rotor activado (*WebUI > Rotor*), el submenú de SUN empieza por **Rotor to Sun** y el de MOON por **Rotor to Moon**: la antena sigue al astro (fuente 6 o 7 del rotor, la misma que *ROTOR > Follow* y la pestaña SAT > Rotor de la app) y en la cabecera sale el icono de la antena delante del título. La misma opción pasa a **Rotor: stop Sun / stop Moon**, que devuelve el rotor a la fuente que tenía antes. Con el astro bajo el horizonte la antena espera.

---

## 13. LORA — radio

![LORA](img/lora.png)

La cabecera muestra la **región/perfil** (EU/WORLD, POLAND, UK, US, CUSTOM o **AIS**, con frecuencia fija).

| Fila | Contenido |
|---|---|
| 1 | Frecuencia, factor de dispersión (SF) y **potencia** (`433.775MHz SF9 20dBm`) |
| 2 | Ancho de banda, code rate y **velocidad útil** calculada (`BW125 CR4/5 1.76kbps`) |
| 3 | Contadores `Rx n  Tx n` (y `Dig n` si el digipeater ha repetido algo) |
| 4 | **S-meter** + RSSI + SNR de la última estación (`S8 -99 SNR 5.0`) |
| 5 | Última estación recibida y hace cuánto |
| 6 | **Tiempo en el aire** de la última hora: `ToA T5.7s 0.16% R47s` (T = transmitido con su porcentaje, R = recibido) |

- **S-meter** (VHF/UHF): S9 = −93 dBm, 6 dB por punto (S1 = −141 dBm); por encima, `S9+dB`.
- **Tiempo en el aire:** se calcula con la fórmula de Semtech a partir de SF, BW, CR y la longitud real de cada trama enviada y recibida. El porcentaje de transmisión te permite vigilar el ciclo de trabajo.
- La **velocidad** es teórica (no medida).

**Submenú:**
- **Next profile** — siguiente perfil LoRa (EU/WORLD, POLAND, UK, US, CUSTOM). Bloqueado con aviso mientras el perfil de baliza AIS está activo.
- **Power** — segundo nivel con **+1 dBm** y **−1 dBm** dentro del rango válido de la placa. **Se guarda** por perfil y se aplica al arrancar.
- **Reset counters** — pone a cero Rx, Tx, Dig y el tiempo en el aire.
- **Heard list** — salta a STATIONS.

> La potencia elegida aquí manda sobre la del fichero de configuración para ese perfil. Si luego la cambias desde la web, no tendrá efecto mientras exista `/loraPower.dat` (bórralo o vuelve a ajustarla aquí).
>
> El estado de **Bluetooth y WiFi** se ve ahora en SYSTEM.

---

## 14. SYSTEM — estado del equipo

Medidores de **Heap**, **PSRAM** y **Flash** (porcentaje de uso del firmware en su partición), batería y **tiempo encendido** (`Bat 4.05V  Up 3h36m`; si la placa no tiene PSRAM activada, la fila PSRAM muestra `n/a` en lugar del porcentaje; `USB` si no hay batería) y el estado de **Bluetooth y WiFi** (`BT:on  WiFi:CON`; en BT, `CON` = móvil conectado; en WiFi, `CON` = unido a tu red con el KISS por WiFi activo, `..` = uniéndose, `AP` = punto de acceso de configuración).

- **1P** pasa a la **vista BATTERY** en las placas con batería: el porcentaje en la cabecera, la pila grande con el relleno por nivel (en color en las pantallas TFT), la tensión con el estado, el tiempo que queda o la tendencia, el cargador y el ahorro automático.
- **1P** (con Bluetooth o WiFi activos; después de BATTERY si la hay) alterna a la **vista LINK**, que no es una página aparte: muestra el Bluetooth (tipo, protocolo KISS/TNC2, nombre y si hay móvil conectado) y la WiFi (red, **IP**, puertos KISS, clientes conectados y señal). Otra pulsación sigue a la página siguiente; **2P** vuelve a SYSTEM.
- **LP** abre el submenú: **Bluetooth: ON/OFF** y **BT data: KISS/TNC2** (se guardan y la placa se reinicia) **WiFi KISS: ON/OFF** y **WiFi CAT: ON/OFF** (se aplican al momento; la red WiFi se escribe en la WebUI).

### 14.1 Conectar varios equipos a la vez (BLE y WiFi)

El **Bluetooth (BLE) del tracker admite un solo equipo conectado a la vez**: el enlace BLE es punto a punto. El tracker recuerda hasta **3 emparejamientos** (p. ej. el móvil, una pantalla o reloj y otra app) para no repetir el PIN, pero **solo uno está conectado**; al desconectarse ese, puede entrar otro. Por eso, para tener a la vez el móvil, una pantalla/reloj Waveshare y la caja del rotor, la vía eficiente es **repartir los datos por WiFi/TCP** (que sí admite varios lectores) y dejar el BLE para el mando. Dos formas, según tengas alimentación o vayas a batería:

- **Con alimentación (coche con toma, barco, estación fija) → todo por WiFi.** Enciende **WiFi KISS** (apartado 32): el tracker sirve el APRS por **KISS en TCP (puerto 8001)** y varios equipos lo leen a la vez (la app, la pantalla/reloj, el plotter…). La **caja del rotor** se maneja por su propio **TCP (rotctld 4533 / JSON 4534)**, que también acepta varios clientes, así que el móvil y la pantalla la controlan a la vez. Es lo que mejor escala.
- **A batería (portable) → un solo BLE en el móvil, que hace de concentrador.** Deja el **WiFi del tracker apagado** (ahorro de batería) y conecta solo el **móvil por BLE** (datos + control con PIN). La app **reparte por su servidor NMEA en TCP (puerto 10110)** a la pantalla/reloj por WiFi (tu punto de acceso del móvil). El rotor, por WiFi si hay red, o por su propio BLE si no la hay. Por esta vía la pantalla/reloj **ve** los datos; el **control completo** (órdenes con PIN) se queda en el móvil, porque el control es ese único enlace BLE.

La **caja del rotor es un equipo aparte** y **nunca compite por el BLE del tracker**: la mandan el móvil y/o la pantalla por su propio enlace (BLE o WiFi), y «seguir al tracker» lo alimenta la app. Resumen: **hasta 3 equipos emparejados, 1 conectado por BLE a la vez; para varios a la vez, WiFi/TCP.**

---

## 15. Alarmas de emergencia recibidas

![Alarma de emergencia](img/telemetry_alarma.png)

El Tracker vigila **todo lo que oye** y salta una alarma si detecta:
- una baliza **Mic-E con estado Emergency**;
- las palabras **SOS**, **EMERGENCY** o **MAYDAY** en un mensaje o comentario;
- las palabras **MOB** o **MAN OVERBOARD** (hombre al agua), con cualquier perfil activo, AIS incluido.

La detección es por **palabras completas** («MOBILE» no salta). El Tracker no decodifica mensajes AIS de radio marítima: reacciona a **mensajes APRS** que lleven esas palabras.

**Qué ocurre:** se enciende la pantalla; suena una sirena cada 2,5 s; el LED parpadea rápido; y aparece la **pantalla de alarma** con el título (`EMERGENCY` o `MAN OVERBOARD`, parpadeando), el indicativo grande, el texto del mensaje, **distancia y rumbo** (`7.42km 024 NNE`) y la antigüedad del mensaje y de la posición.

| Pulsación | Efecto |
|---|---|
| **1P** | Silencia el buzzer y el LED; una segunda 1P cierra la pantalla |
| **LP** | Silencia, cierra y hace **GO TO** hacia la estación |
| **2P** | Silencia y cierra |

- Si el mensaje no trae posición, se usa la **última posición conocida** de esa estación en STATIONS (con su antigüedad). Si no la hay, avisa «No position known» y no hay GO TO.
- La **misma estación no vuelve a sonar** hasta pasados 10 minutos desde su última alarma (sus datos se actualizan igualmente).
- El buzzer se calla solo a los 10 minutos.
- La alarma necesita **buzzer y LED de mensaje activados** en la configuración para sonar y parpadear.
- Si tienes abierto el menú clásico de configuración, la pantalla de alarma no aparece (el buzzer y el LED sí funcionan).

---

## 16. Baliza SOS propia

![SOS](img/sos.png)

**Activación:** **5 pulsaciones cortas** o **SOS en morse** (`···  −−−  ···`) con el botón. Pulsación corta = menos de 0,3 s; larga (raya) = entre 0,3 y 0,7 s; entre pulsaciones no más de 1,2 s. También desde MAIN → LP → **Send SOS**.

**Cuenta atrás:** pantalla «SOS BEACON» con un 5 grande y pitidos cada segundo. **Cualquier pulsación la cancela.** Si no, al llegar a 0 comienza la emergencia.

**Qué se transmite** (dos paquetes seguidos, con una pausa de 1,5 s):
1. un paquete **Mic-E con estado Emergency** (estándar APRS);
2. una baliza normal de posición con el comentario **«EMERGENCY SOS»**, para quien no interprete Mic-E.

**Repetición:** cada **30 s** hasta cancelar. Durante la emergencia el GPS se mantiene **encendido** y «SOS» parpadea en la cabecera de todas las páginas. Cada envío muestra «SOS sent #n». Si aún no hay ninguna posición conocida, muestra «SOS: waiting GPS fix» y reintenta cada 5 s.

**Cancelar:** repite el gesto (5 pulsaciones o SOS en morse) o MAIN → LP → **Cancel SOS**.

Los Trackers que reciban tu emergencia mostrarán la alarma de la §15 con GO TO hacia ti.

> Probado en PC, en simulación y en placa. Aun así, haz primero una prueba con otro equipo cerca, avisando a quien escuche, antes de fiarte de él.
>
> Si haces el gesto despacio, puede abrirse brevemente algún menú intermedio (por ejemplo el de WiFi AP con 3 o 4 pulsaciones); al reconocer el SOS todo vuelve a MAIN.

---

## 17. Solución de problemas

| Síntoma | Causa probable y solución |
|---|---|
| MAIN dice `WAITING FOR GPS` | Sin fix: cielo abierto y espera. Si pone `GPS SLEEP`, el GPS está apagado (modo eco o apagado a mano): GPS → LP → *GPS on/off*. |
| TELEMETRY: `Sensor: none/no data` | Activa *Telemetry* en la web de configuración y conecta el sensor. |
| Pronóstico «trend wait» | Faltan datos de tendencia (una hora como mínimo, tres para la tendencia completa). |
| La brújula no da rumbo (`no heading`) | Placa plana; con la placa quieta se usa el magnetómetro, en marcha el rumbo GPS. *Reset align* si arrastra un desfase. |
| Declinación incorrecta | Comprueba que *Declination* está en Auto y que tienes posición y fecha; si no, se usa el valor manual. |
| LORA: no me deja cambiar de perfil | El perfil de baliza activo es **AIS**, que fija su propio perfil LoRa. Cambia de perfil de baliza primero. |
| Cambié la potencia por la web y no se aplica | La potencia guardada desde las pantallas (`/loraPower.dat`) manda. Ajusta desde LORA → Power. |
| No suena la alarma | Buzzer y LED de mensaje activados en la configuración; la pantalla de alarma no aparece con el menú clásico abierto. |
| El reloj dice `NO TIME` | Sin GPS ni RTC con hora válida. Espera al fix o revisa la pila del RTC. |
| Constelaciones: pierdo el fix al cambiarlas | Es normal: el receptor se reinicia al cambiar de constelación. |
| WSPR: «NO GPS TIME» / «WAIT GPS POSITION» | Sin hora o sin posición GPS: cielo abierto. Con un locator fijo en la WebUI no hace falta posición, pero la hora sigue viniendo del GPS. |
| WSPR: nadie me decodifica | Calibra la frecuencia (22.4), comprueba dial 432,300 MHz USB, el filtro paso bajo y la antena. |

---

## 18. Limitaciones conocidas y estado de verificación

- **Compilado con PlatformIO en la CI y probado en placa** (también el FSK, el selector de modo y el modo MORSE de la 5.1.0). Además, con pruebas en PC: la lógica pura (lista de estaciones, perfil de altitud, tendencia, rumbo, formatos, WMM, tiempo en el aire, S-meter, pronóstico, detección de alarmas, gestos SOS) con pruebas en PC; las pantallas en un simulador 128×64; y la sintaxis de `pages_utils.cpp` con `-Wall -Wextra` contra stubs.
- `gps_utils.cpp` (constelaciones, SBAS, satélites) **no se pudo compilar** en el entorno de desarrollo.
- Pendiente en la placa real: navegación con el botón y SOS por gestos, refresco de la brújula, el cambio de constelaciones del u-blox, los pitidos y el LED, el guardado en SPIFFS y la potencia de LoRa.
- Las pantallas TFT (Heltec Wireless Tracker, T-Deck) solo pasaron una comprobación de sintaxis.
- La placa `HELTEC_WSL_V3_TNC` no tiene pantalla.
- La lista de estaciones no se guarda al reiniciar; las posiciones de **objetos** APRS no se muestran (la biblioteca las pone a cero); los códigos de equipo Yaesu/Kenwood se tomaron de memoria.
- El etiquetado FIXED/MOBILE se deduce de la velocidad y el símbolo.
- La pantalla de alarma, una vez cerrada, no se puede reabrir.
- La estimación de precisión GPS es una regla (HDOP × 2,5 m), no un valor medido.

---

## 19. Selector de modo

Tras la bienvenida aparece **SELECT MODE**. Una opción solo se ofrece si la radio la soporta (FSK no existe en LLCC68; MORSE exige SX1262/SX1268, como la T-Beam S3 Supreme) **y si la placa lleva ese modo** (ver la nota de modos mínimos).

> **Modos mínimos en placas de hasta 4 MB.** Las placas de **4 MB o menos** (todas las ESP32 clásicas, las ESP32-C3 y la S3 de 4 MB) se quedan solo con **APRS LoRa, APRS FSK y CW**; SSDV, RTTY, POCSAG/DAPNET, WSPR, FT8/FT4/FST4W, LR-FHSS y SAT no se incluyen, para liberar flash y evitar los buffers de RAM que en un ESP32 sin PSRAM comprometen la memoria. Las placas de **más de 4 MB** (8/16 MB: Supreme, T-TWR, T-Deck, Heltec V3…) conservan todos los modos que su radio soporte. Esto depende del tamaño de flash de la placa; no se configura.

| Modo | Modulación | Pantallas | Balizas |
|---|---|---|---|
| **APRS LoRa** | LoRa (como siempre) | las 11 de este manual | automáticas |
| **APRS FSK 9600** | FSK G3RUH con tramas AX.25 (el perfil AIS sigue en LoRa) | las mismas 11 | automáticas |
| **MORSE / CW** | LoRa en reposo; CW por portadora | solo **MORSE** (sin barra de iconos) | solo manuales |
| **WSPR beacon** | portadora con 4 tonos (4-FSK, 1,46 baudios) | solo **WSPR** (sin barra de iconos) | balizas WSPR automáticas; APRS en manual |

- **Pulsación corta** = siguiente opción; **larga** = aceptar. A los 8 s sin pulsar arranca el último modo APRS usado.
- MORSE y WSPR **nunca se guardan ni arrancan solos**: hay que elegirlos en cada arranque. Los modos APRS nunca muestran sus pantallas.
- Para cambiar de modo: MAIN → LP → **Change mode** (o, en MORSE y WSPR, LP → *Change mode*). La placa se reinicia y vuelve a preguntar.
- Si la placa no tiene botón de usuario, se arranca el último modo guardado.

> **Cada modo emite solo lo suyo.** En MORSE/CW, WSPR y LR-FHSS el tracker no transmite paquetes APRS: ni la baliza SOS (el gesto de emergencia muestra «SOS: APRS modes only»), ni mensajes, ACK, digipeater, telemetría o paquetes de Bluetooth. Para emitir APRS, reinicia y elige un modo APRS.

### 19.1 Qué decodifica el tracker (RX) y alcance

No todo lo que el tracker **emite** lo **recibe**. El chip **SX1262/SX1268** solo tiene dos demoduladores por hardware (**LoRa** y **(G)FSK**): todo lo que decodifica va montado sobre uno de esos dos, y el *framing* (G3RUH, POCSAG, la envolvente de CW, el troceo de SSDV) lo hace el software. El **SA868** de la T-TWR aporta su propio bloque FM (M17, AIS, FM voz).

| Modo | Función | ¿Lo decodifica el tracker? |
|---|---|---|
| APRS LoRa | TX + RX | sí |
| APRS FSK 9600 / AFSK 1200 | TX + RX | sí (G3RUH/AX.25; FX.25, IL2P) |
| CW / Morse | TX + RX | sí (envolvente RSSI + decodificador; evento `cwrx`) |
| DAPNET (POCSAG) | solo RX | sí |
| SSDV (imágenes) | TX + RX | sí (reconstruye el JPEG) |
| M17 · AIS · FM voz | TX+RX / RX / TX+RX | sí (solo en la T-TWR con SA868) |
| WSPR · FT8 · FT4 · FST4W | **solo TX** | **no**: su decodificación la hace la **app Android** o WSJT-X/SDR |
| RTTY | **solo TX** | **no** |
| LR-FHSS | **solo TX** | **no**: el chip solo lo emite; se recibe con un **RTL-SDR** desde la app |

**Alcance (orientativo, tracker a 20 dBm, antena −2 dBi, estación omni 3 dBi; ver `ESTUDIO_COBERTURA.md`):** LoRa SF12 ~5 km en ciudad y ≥20 km en campo abierto (≥120 km desde una cima); LoRa SF9 un ~61 % de eso; LR-FHSS como LoRa SF12; APRS FSK 9600 mucho menos (~0,8 km ciudad, ~5 km campo). Los modos de señal débil (CW, WSPR, FST4W, FT8/FT4) llegan ≥20 km incluso en ciudad hacia una estación de señal débil, pero en WSPR/FT8/FST4W es **solo emisión**. AIS/M17/FM (SA868, VHF FM, ~1 W) van por **línea de vista**: ~20–40 mn para AIS hacia una estación costera bien situada. La matriz completa y los números por escenario están en [`MODOS.md`](MODOS.md) y [`ESTUDIO_COBERTURA.md`](ESTUDIO_COBERTURA.md).

## 20. Modo APRS FSK 9600 (AX.25 G3RUH) y plan de bandas IARU

### 20.1 Qué se transmite
Las balizas se convierten a tramas **AX.25 UI** (PID 0xF0) con FCS CRC-16, HDLC con bit-stuffing, NRZI y scrambler **G3RUH** (x^17 + x^12 + 1), a 9,6 kbps, GFSK BT 0,5 y desviación de 3 kHz. No se envía la cabecera LoRa APRS `<\xff\x01`; al recibir se repone internamente. El perfil AIS sigue siendo LoRa.

### 20.2 Compatibilidad
Lo oyen receptores de packet 9600 baudios G3RUH (TNC y radios con puerto de datos 9600). **No** lo oyen los equipos APRS analógicos de 1200 baudios (AFSK).

### 20.2b FX.25 e IL2P (5.3.1)
El selector **Packet protocol (TX)** de cada perfil FSK elige cómo se emite la trama: **AX.25** (normal), **FX.25** (la misma trama dentro de un bloque con corrección de errores Reed-Solomon, con 16, 32 o 64 bytes de control; las estaciones que no lo conocen siguen leyendo la trama) o **IL2P** (compacto, con corrección de errores, pero solo lo oyen estaciones IL2P como Dire Wolf 1.7). La recepción entiende los tres formatos a la vez. FX.25 es la opción recomendada; las tramas que no caben en 255 bytes se emiten como AX.25 normal. Desde la versión siguiente a la 5.5.12, IL2P se emite con su corrección al máximo (16 bytes de control por bloque, como Dire Wolf de fábrica): aguanta bastante más ruido a cambio de unos bytes más, y lo leen también los equipos sin actualizar. Detalles y límites en `docs/FSK_G3RUH.md`. Probado en radio (FX.25 e IL2P).

### 20.3 Parámetros (WebUI, por perfil)
Velocidad (9,6 kbps), desviación (3,0 kHz) y ancho de banda de recepción (39 kHz). SF, CR y BW solo valen para LoRa.

### 20.4 Plan de bandas IARU en la WebUI
Cada perfil tiene **IARU region** (1, 2, 3) y **IARU band plan channel** con los canales digitales de 70 cm del plan IARU R1 / WIA y las frecuencias LoRa APRS habituales. La WebUI avisa en rojo si la frecuencia queda fuera de la asignación de aficionados de la región (R1 430–440 MHz; R2 420–450 y 902–928 MHz; R3 430–450 MHz). Las normas nacionales prevalecen: el aviso es informativo y no impide guardar.

**Presets por modo (5.5.0).** Cada frecuencia de modo lleva también su desplegable **IARU band plan channel** con el canal del plan de bandas de la región: **FT8** 432,174 MHz (las tres regiones), **WSPR** 432,300 MHz (fija), **DAPNET** 439,9875 / 144,8625 MHz y **M17** 433,475 / 144,875 MHz (R1). La región sale del GPS (región IARU detectada) o de la del modo. Debajo del campo, un aviso del plan de bandas avisa si la frecuencia cae en un **segmento de balizas** (432,400–432,490 R1, 432,300–432,400 R2: *no emitir*), en el **segmento de satélite** (435–438 MHz: evitar emisión terrestre) o **fuera de banda**. Los modos sin canal fijo en ningún plan (**FT4, FST4W, SSDV, RTTY, LR-FHSS**) se dejan a mano, solo con ese aviso. La app Android muestra el mismo aviso en su *Config check*. Valores contrastados con la lista de frecuencias de WSJT-X y el plan de 70 cm de la IARU R1 / RSGB.

### 20.5 Limitaciones
- El chip solo mueve bloques de 255 bytes: preámbulo máximo ~50 ms y tramas de hasta ~150 bytes.
- La recepción decodifica por software bloques de 255 bytes sin sincronismo de chip. **Es experimental y no está comprobada en hardware real.**
- No hay escucha previa (CAD) en FSK.
- Los q-constructs (`qAR`…) y las minúsculas en indicativos no existen en AX.25 y se transmiten en mayúsculas.

### Región IARU automática
La región IARU (1, 2 o 3) se puede elegir sola según la posición GPS: **WebUI > Transmission mode > IARU region (auto)**. Apagada por defecto. Pone la región, el canal del plan de bandas y la frecuencia de todos los perfiles (LoRa, FSK, FT8 / FT4 / FST4W y los dos de CW).
- **Cuándo:** *Al arrancar y bajo petición* (con la región estable unos 20 s) o *también en marcha* (al cruzar un límite, tras 60 s en la región nueva para no oscilar junto a una frontera). Bajo petición: botón **Detect now** de la WebUI o **SYSTEM > IARU: detect now** en la pantalla del tracker. Hace falta fix GPS.
- **Cómo:** con *Ask on the tracker screen* se abre una ventana **IARU region N** con **Apply** / **Keep current** (1P cambia de opción, LP acepta; si no contestas en 30 s, se queda como está). Sin él, la frecuencia se cambia directamente. Si solo cambian las etiquetas de región y ninguna frecuencia, se aplica sin preguntar.
- **Frecuencias:** un canal del plan pasa al canal equivalente de la región nueva (o al canal por defecto de esa región si no hay equivalente: 433,775 MHz en LoRa y FSK, 432,050 MHz en telegrafía). Una frecuencia **Custom** se respeta si cabe en la banda de aficionados de la región nueva; si no, se sustituye por el canal por defecto. Las de FT4 y FST4W fuera de la banda nueva se vacían (no emiten hasta que se rellenen). WSPR, LR-FHSS, DAPNET y el perfil nautico AIS no se tocan.
- **Límites:** los de la UIT simplificados (líneas A y C y la frontera R1/R3 por tierra); junto a las fronteras terrestres entre R1 y R3 pueden fallar decenas de km. Con el modo automático activo, la región que pongas a mano se sustituye en la siguiente detección. **Las normas nacionales prevalecen siempre.**

## 21. Modo MORSE / CW

![Pantalla MORSE: inicio, siguiente página (se queda en MORSE) y submenú](img/morse_modo.png)

### 21.1 La pantalla MORSE
Muestra el **texto decodificado** de lo que manipulas, escuchas o envías (lo enviado lleva `>` delante), la letra en curso en puntos y rayas y, en la cabecera, el tipo y la velocidad del manipulador (`KEY`, `IA`, `IB` + WPM). Es la única pantalla del modo: 1P no cambia de página.

### 21.2 Submenú (LP)
**1–5** envían la macro correspondiente · **Listen CW (RF)** · **Trainer: listen** · **Trainer: keying** · **CW beacon: ON/OFF** · **Clear text** · **Change mode** · **Back**.

### 21.3 Macros
Cinco mensajes editables en la WebUI (LoRa → CW / Morse), con `{CALL}` sustituido por tu indicativo. Por defecto: «CQ CQ DE {CALL} {CALL} K», «{CALL} 73 SK», «TEST DE {CALL}», «VVV DE {CALL}», «QRZ DE {CALL} K». Se emite una portadora continua del SX1262/SX1268 manipulada todo/nada (A1A) en la frecuencia y potencia del perfil activo; con un receptor en CW/SSB se oye el tono. El botón aborta. Mientras dura, el resto del Tracker está en pausa. La velocidad (5–40 WPM) se fija en la WebUI.

### 21.4 Manipulador en jack de 3,5 mm
En la WebUI define los pines: punta = *Key / dit GPIO*, anillo = *Dah GPIO*, malla = GND (−1 = sin manipulador). Son entradas con pull-up (el contacto va a masa); usa GPIO libres de tu placa.
- **Straight key** (vertical): solo punta; decodificador adaptativo (el WPM configurado debe estar cerca del tuyo).
- **Iambic A / B**: punta = punto, anillo = raya, con memoria de paletas. *Swap paddles* para zurdos.
- *Key the RF carrier*: el manipulador emite la portadora RF en directo. *Sidetone*: tono de 700 Hz en el zumbador (hay que tenerlo activado); suena con el manipulador, las macros (a mano o con el teclado FH-2), el entrenador y el mando remoto, no con la baliza autónoma.
- Al accionar el manipulador con la pantalla MORSE abierta empieza una sesión que termina a los 2,5 s sin actividad o con el botón.

### 21.5 Escucha CW por RF
Submenú → **Listen CW (RF)**. El chip pasa a FSK de banda estrecha (4,8 kHz) en la frecuencia del perfil y se lee el RSSI instantáneo (~1 kHz). Un detector de envolvente con umbral adaptativo y un decodificador adaptativo lo convierten en texto (cabecera `RX <wpm>`). La **primera línea** muestra el **S-meter** (VHF/UHF, IARU: S9 = −93 dBm, 6 dB por punto, S9+10, +20…), el nivel en dBm y el SNR; debajo, las tres últimas líneas de texto y la letra en curso. La última línea muestra el **squelch**: **pulsación corta** = siguiente valor (OFF, −120 … −70 dBm en pasos de 5), **pulsación larga (0,7 s)** = salir y restaurar el modem. Por debajo del squelch no se decodifica ni se pinta nada (histéresis de 3 dB). También se ajusta en el submenú (*CW squelch*) y en la WebUI (LoRa → CW / Morse → *CW RX squelch*).
- Pensado para portadora manipulada (A1A) a ±2 kHz de la frecuencia del perfil. No es un demodulador de audio.
- Necesita ≥ 6 dB entre portadora y ruido; con señal débil o QSB fuerte decodifica mal.
- Durante la escucha no hay recepción APRS ni balizas.

### 21.6 Baliza CW autónoma
WebUI → CW / Morse: **CW beacon every (min)** (0 = off) y **CW beacon text** con `{CALL}`, `{LOC}` (locator de 6 caracteres si hay fix) y `{VBAT}` (voltios). Por defecto `DE {CALL}/B {LOC} V{VBAT}` → `DE EA7JRS/B IM77AJ V4.1`. Con el intervalo > 0, en modo MORSE emite a los 10 s del arranque y luego cada intervalo. Submenú → **CW beacon: ON/OFF** para activarla o pararla. El botón aborta la emisión en curso. La placa no entra en sueño profundo entre balizas.

**Rayas de potencia escalonada (5.5.3).** *Stepped-power dashes after the beacon text* (apagadas de serie; solo SX1262/SX1268): tras el texto, la baliza emite 2, 3 o 4 rayas de 1 s, cada una 10 dB por debajo de la anterior (nunca por debajo de −9 dBm), como las balizas del IBP. Quien la escucha sabe con qué margen llega según cuántas rayas distingue.

**Pantalla CW BEACON (5.2.11).** En modo MORSE hay dos pantallas, que se alternan con pulsación corta: **MORSE** (manipulador, escucha y trainer) y **CW BEACON**, dedicada a la baliza como en WSPR y LR-FHSS. Muestra el indicativo, la velocidad (WPM), la potencia, la frecuencia del perfil CW Beacon con el intervalo, el texto de la baliza ya expandido (`{CALL}`, `{LOC}`, `{VBAT}`), el estado (`Beacon OFF`, cuenta atrás `Next TX mm:ss`, `Sent #n` o `Aborted` durante 8 s) y el número de balizas enviadas. Pulsación larga → **Beacon: ON/OFF**, **Send now** (emite ya, sin esperar), **Tune carrier** (portadora de 30 s para medir la frecuencia, capítulo 25), **Change mode** y **Back**. Durante la emisión se ve la pantalla «CW TX» con el texto y la barra de progreso; el botón la aborta. *Probado en placa.*

### 21.7 Trainer (método Koch)
No emiten RF. En la WebUI se ajustan el **nivel Koch** (2–41; orden K M R S U A P T L O W I . N J E F 0 Y , V G 5 / Q 9 Z H 3 8 B ? 4 2 7 C 1 D 6 X) y la **velocidad Farnsworth** de los espacios (0 = sin Farnsworth); la velocidad de los caracteres es el WPM general.
- **Trainer: listen** (zumbador activo): suena un grupo de 5 caracteres, la pantalla muestra `?????`; a los 1,5 s se revela el grupo y a los 3 s empieza el siguiente. Lo identificas de oído y lo comparas con lo revelado; no cuenta aciertos. El botón sale y muestra cuántos grupos has hecho.
- **Trainer: keying** (GPIO de manipulador definido): se muestra un carácter grande y su código; lo tecleas, el decodificador lo lee y se indica OK o lo que tecleaste. Arriba a la derecha, aciertos/intentos. El botón sale.

### 21.8 Límites
Solo SX1262/SX1268 emiten (sin ellos se puede decodificar y oír el sidetone). Temporización PARIS, keyer y decodificador comprobados en PC; **probado con manipulador real (vertical e iambico)**.

## 22. Modo WSPR beacon

![Pantalla WSPR: cuenta atrás, submenú y transmisión](img/wspr.png)

Baliza WSPR autónoma sincronizada por GPS. Se elige en **SELECT MODE → WSPR beacon** (solo SX1262/SX1268) y, como MORSE, no se guarda. Su única pantalla es **WSPR**. Ficha técnica en `WSPR.md`.

### 22.1 Qué emite
Por defecto, mensaje WSPR **tipo 1**: tu indicativo (sin SSID; máximo 6 caracteres), **locator de 4 caracteres** y potencia, codificado a 162 símbolos 4-FSK a 1,4648 baudios con 1,4648 Hz entre tonos. Dura 110,6 s y empieza 1 s después del minuto par. La hora la da el GPS (sin hora válida no se emite). El locator sale de la posición GPS en cada emisión (baliza «tracker»), o es el fijo que pongas en la WebUI.

### 22.2 Configuración (WebUI → CW / Morse → WSPR beacon)
| Campo | Significado |
|---|---|
| Fixed centre (Hz) | **Fija** e inmodificable: dial 432,300 MHz USB + 1500 Hz = `432301500` |
| Frequency offset (Hz) | Corrección medida del oscilador (ver 22.4) |
| Power | 0, 3, 7, 10, 13, 17 o 20 dBm: es la potencia del mensaje y de la radio (por defecto 10 dBm) |
| Transmit | Una emisión cada 2, 4, 6, 10, 12, 20, 30 o 60 min; el desplazamiento dentro del ciclo depende del indicativo |
| Fixed locator | 4 o 6 caracteres; vacío = el del GPS |
| WSPR callsign *(5.5.3)* | Indicativo del mensaje si ha de ser distinto del de la baliza. Admite compuestos: prefijo de 1 a 3 caracteres (`EA8/EA7JRS`) o sufijo de una letra o cifra o de dos cifras (`EA7JRS/P`, `EA7JRS/12`). Sale como mensaje tipo 2 (sin locator) alternado con el tipo 3 |
| 6-character locator *(5.5.3)* | Alterna el mensaje normal con un tipo 3 (hash del indicativo + locator de 6). Quien lo recibe solo ve el indicativo del tipo 3 si antes oyó el otro mensaje. Cada dato tarda el doble en salir. Detalle en `WSPR.md` |
| Fine tone spacing | Cada símbolo en dos tramos (dos pasos vecinos del PLL de 0,954 Hz, un solo cambio a mitad del símbolo) para aproximar la separación de 1,4648 Hz. Activado por defecto |
| Screen off while transmitting | Apaga la pantalla durante la emisión (menos consumo y calor junto al TCXO). Desactivado por defecto |
| Drift compensation (0,1 Hz/min) | Rampa de frecuencia durante la emisión, centrada en la mitad (no cambia el centro calibrado). Positivo = la frecuencia sube. Para anular un drift de −4 Hz/min de WSJT-X: `+40`. 0 = desactivada (por defecto). Ver `WSPR_CALIBRACION.md` |
| Per-power calibration table | Si se activa, el offset y la compensación de deriva se toman de una tabla con una fila por potencia (0, 3, 7, 10, 13, 17 y 20 dBm) y los dos campos generales dejan de usarse. Cada fila se calibra una vez con esa potencia. Sin tabla guardada, las filas parten de los valores generales |

### 22.3 La pantalla
Indicativo, locator y potencia; frecuencia y desplazamiento; hora UTC y satélites; **cuenta atrás** hasta la próxima emisión (o `TX n/162` con barra de progreso); intervalo y emisiones enviadas. **LP** abre el submenú: **Beacon: ON/OFF**, **Tune carrier**, **Change mode**, **Back**. El botón aborta una emisión (o un Tune) y deja la baliza en OFF. Mientras emite, el resto del Tracker está en pausa.

### 22.4 Calibración de frecuencia (imprescindible)
WSPR solo decodifica si la señal queda a ±100 Hz del centro (±0,23 ppm a 432 MHz). El TCXO del SX1262 tiene una tolerancia típica de ±1 a ±2 ppm (cientos de Hz) y deriva con la temperatura, así que **hay que calibrar**:
1. Submenú → **Tune carrier** (30 s de portadora sin modular en la frecuencia central).
2. Mide la frecuencia con un SDR y calcula `desplazamiento = nominal − medida` en Hz.
3. Escríbelo en *Frequency offset* y repite con la placa a temperatura de trabajo.
Aun así, la deriva térmica puede sacar la señal de la ventana: un ΔF grande en los spots de wsprnet.org lo indica.

### 22.5 Hardware y seguridad
- La portadora está activa el 92 % del tiempo (110,6 s de cada 120 s): empieza con poca potencia y vigila la temperatura del SX1262.
- Los armónicos del SX1262 requieren un **filtro paso bajo de 70 cm** antes de la antena.
- Solo en bandas de aficionado y con tu licencia; las normas nacionales prevalecen.

### 22.6 Límites
Solo mensajes tipo 1 (sin prefijos/sufijos ni locator de 6 caracteres). Precisión de hora ≈ ±0,3 s (suficiente para WSPR). Sin sueño profundo entre emisiones. El codificador está verificado en PC contra una implementación de referencia; **la emisión real, el cambio de tono en transmisión y la deriva de frecuencia no se han probado en hardware**.

---

## 23. WebUI reorganizada (5.2.11)

> Desde la 5.5.10 la WebUI es otra: ver el apartado 52. Lo que sigue describe la anterior.

El menú **CONFIGURATION** de la WebUI queda: Beaconing, Station, **GPS**, **Transmission mode**, Connectivity, Hardware, Telemetry, Administration y About.

### 23.1 Beaconing
El bloque «Beacon» pasa a llamarse **Beacon User Profile** (perfil de usuario por indicativo: SSID, símbolo, comentario, SmartBeacon y perfil LoRa).

**Minimum beacon interval (anti‑flood) (5.5.0).** Suelo global de intervalo entre balizas de posición automáticas: **30 s por defecto** (0 = sin suelo). Ninguna baliza de posición sale antes de ese tiempo desde la anterior, **por encima** del perfil SmartBeacon, de la tasa fija y del *corner‑pegging*. Es la garantía de que el tracker nunca satura el canal LoRa ni APRS‑IS por balizas seguidas, pase lo que pase en la configuración (un perfil agresivo, giros continuos o una tasa fija baja). Una **baliza de emergencia (SOS) no se retiene**. Con 30 s se acotan también los perfiles rápidos (MEDIUM y FAST, que por *corner‑pegging* pueden balizar hasta cada 12–15 s): menos tráfico. Súbelo para aún menos, o bájalo (hasta 0) si quieres balizas más rápidas. El tracker ya evitaba balizas continuas en cada mecanismo (mínimo entre giros, baliza de parado cada *Standing Update Time*, distancia mínima); este suelo las cubre todas.

### 23.2 GPS
Se aplica al arrancar (guardar reinicia el equipo). El tipo de módulo se detecta solo.

| Ajuste | u-blox M10 | L76K |
|---|---|---|
| Constelaciones GPS, Galileo, BeiDou, GLONASS, QZSS, SBAS | Sí (SBAS y QZSS necesitan GPS; BeiDou y GLONASS no a la vez; al menos una de GPS/Galileo/BeiDou/GLONASS) | Solo GPS, BeiDou y GLONASS (QZSS siempre activo, sin Galileo) |
| Opciones SBAS (correcciones diferenciales, ranging, integridad) | Sí | No |
| AssistNow Autonomous (A-GPS sin conexión) | Sí | No |
| Modelo dinámico, elevación mínima, static hold | Sí | No |
| Tasa de actualización | 0,1–2 Hz | 1, 2, 4 o 5 Hz (máximo del módulo) |
| Salida PPS (frecuencia, anchura, flanco, retardos de cable y de usuario) | Sí | No |

En otras placas la sección indica «Not configurable». Los comandos del L76K (CASIC `$PCAS`) proceden de la documentación del fabricante y **no están verificados en hardware**. *Disable GPS* sigue en Station. Las constelaciones ya no se guardan en `/gps_gnss.dat`, sino en la configuración.

**Funciones propias del Quectel L76K (CASIC, chip AT6558R)** — se activan solas cuando el módulo habla NMEA pero no responde a UBX:

- **Constelaciones** (`$PCAS04`): GPS, BeiDou y GLONASS en cualquier combinación (también BeiDou + GLONASS, que el M10 no admite). Tiene máscara propia (`cnMask`), por lo que cambiar de módulo no pisa la del M10. QZSS siempre activo; el L76K no soporta Galileo ni SBAS.
- **Tasa** (`$PCAS02`): 1, 2, 4 o 5 Hz. Por encima de 1 Hz el puerto serie sube solo de 9600 a 115200 baudios (`$PCAS01`) y solo se conserva si llegan tramas válidas; si no, vuelve a la velocidad anterior.
- **Salida NMEA reducida** (`$PCAS03`, casilla *Reduced NMEA output*, activada por defecto): solo GGA, RMC, GSV y estado de antena; la GSV baja de frecuencia por encima de 1 Hz. Menos tráfico y menos carga de CPU.
- **Estado de la antena** (`$GPTXT … ANTENNA OK/OPEN/SHORT`): se avisa en el log solo cuando cambia y se muestra en la sección GPS de la WebUI (sin antena, o antena en cortocircuito).
- **Modo eco**: si la alimentación del receptor se corta en reposo, al despertarlo se detecta la velocidad y se vuelve a configurar.
- Satélites a la vista: se cuentan también las frases `BDGSV` de BeiDou.
- No hay equivalentes verificados de modelo dinámico, static hold, AssistNow ni configuración de PPS (el pulso es fijo, de 100 ms, flanco de subida): esos ajustes quedan atenuados.
- Para un receptor sin static hold por hardware (L76K y otros GPS básicos), la opción **«Congelar la posición de la baliza con el equipo parado»** (`gps.posHold` en la WebUI, apagada de serie) hace lo mismo por software: estando parado la baliza emite una posición fija en vez del fix que baila; al moverse de verdad sigue el fix en vivo. Con un u-blox no hace falta (lo hace su static hold).
- En la pantalla GPS del equipo, Galileo, SBAS y QZSS avisan de que no se pueden cambiar en el L76K.

La prueba en PC cubre los comandos con los ejemplos del fabricante (suma de verificación) y la lectura de `GPTXT` y `BDGSV` con la librería TinyGPS++. Falta la prueba en una placa real.

### 23.3 Transmission mode
«LoRa» pasa a llamarse **Transmission mode**, con un grupo por modo:
- **APRS LoRa:** 4 perfiles regionales (EU/WORLD, Polonia, UK, US) más el perfil nautico AIS (frecuencia editable; SF 9 y CR 4/5 fijos). Región IARU, canal, frecuencia, SF, CR, BW y potencia. La opción **Listen before transmitting** (antes CAD): ver 23.4.
- **APRS FSK:** al ser un modo analógico cada perfil (1 y 2) tiene su **propia** región IARU, canal, frecuencia y potencia, más velocidad, desviación y ancho de recepción.
- **CW Beacon:** dos perfiles de radio, cada uno con región IARU, canal, frecuencia y potencia: **1) CW Beacon** (baliza autónoma) y **2) Telegrafía** (manipulador, mensajes, trainer y escucha CW). El equipo cambia de uno a otro automáticamente.
- **WSPR Beacon:** la frecuencia es **fija** (432 301 500 Hz) y no se puede modificar; se ajustan el offset, la potencia, el intervalo, el locator y las opciones de calibración.
- **LR-FHSS Beacon (experimental):** grupo **reservado**. El código transmisor está en el firmware pero desactivado hasta que se autorice su uso (ver `LRFHSS_BALIZA.md`).

### 23.4 Listen before transmitting (CAD)
- **LoRa:** CAD; se espera a que el canal quede libre durante 2 ranuras (DIFS) y luego un backoff aleatorio. Si el canal está ocupado la ventana se duplica (4, 8, 16, 32 ranuras).
- **FSK:** detección de portadora por RSSI (SX1262/SX1268); el canal está ocupado por encima de **FSK busy above** (−95 dBm por defecto).
- **Max wait for a free channel:** 1–60 s (10 por defecto); pasado el tiempo se transmite igualmente. Un error del chip cuenta como canal libre.

## 24. Campanas APRS en zumbador pasivo (5.2.11)

Con un zumbador pasivo (por ejemplo **KY-006**) el Tracker puede reproducir melodías de «campana APRS» inspiradas en la tabla *List of APRS Bell Rings* del manual APRS del Yaesu FTM-400DR: *ding* = nota aguda, *dong* = nota grave. Se activa en la WebUI → Notification → **APRS bell rings** (por defecto activado; requiere tener el buzzer activo). Si se desactiva, vuelven los pitidos de siempre.

| Evento | Melodía | Dónde se dispara |
|---|---|---|
| Boletín (BLN/NWS) recibido | ding ding ding ding ding dong | mensaje de otra estación con destino BLN o NWS |
| Mensaje para mi indicativo | ding ding ding dong | mensaje recibido dirigido a mí |
| REJ recibido | ding (más grave) | respuesta `rej` a un mensaje mío |
| ACK recibido | ding | respuesta `ack` a un mensaje mío |
| Baliza recibida | ding dong | estación escuchada |
| Mensaje de otra estación | ding | mensaje con otro destinatario |
| Mensaje duplicado | ding ding (corcheas) | mismo mensaje en los últimos 15 s |
| Baliza duplicada | ding (corchea) | misma baliza en los últimos 15 s |
| Baliza o mensaje enviado | ding | transmisión propia |

- Si dos melodías coinciden suena la de mayor prioridad (orden de la tabla); una igual o menos importante no pisa a la que está sonando.
- La reproducción **no bloquea** el programa: la pantalla y la radio siguen funcionando mientras suena.
- Los duplicados solo suenan si «station beep» está activado.
- **Las alturas son aproximadas**: el manual de Yaesu da solo notación musical, no frecuencias. Se pueden afinar en `include/bell_rings.h` (tabla `BELL_TABLE`).
- Conexión del KY-006: S → pin de tono del buzzer, centro → pin Vcc del buzzer (el programa lo activa solo mientras suena), − → GND. Los pines se configuran en la sección Notification. Si el módulo lleva un transistor y necesita 5 V, usa el pin de alimentación adecuado de tu placa.
- **Probado en placa** (y el reproductor de notas, en PC).

## 25. Calibración de frecuencia global (5.2.11)

El oscilador del SX1262 (TCXO o cristal) se equivoca una cantidad **proporcional a la frecuencia** (ppm), igual en todos los modos. Un solo ajuste lo corrige: WebUI → Transmission mode → **Frequency calibration** → **Correction (ppm)** (−50 a +50, **tres decimales**; ppm positivo = la frecuencia emitida sube). Se aplica a la **emisión y a la recepción** de APRS LoRa, APRS FSK, CW/Morse (incluida la escucha) y LR-FHSS (reservado).

**Cómo calibrar**
1. Pon la corrección en 0 y guarda. Enciende el tracker y espera 10 minutos con la caja cerrada.
2. Emite una portadora: **Tune carrier** en el submenú de la pantalla **CW BEACON** (frecuencia del perfil CW Beacon + corrección actual) o de **WSPR**. Dura 30 s o hasta pulsar el botón.
3. Mide la frecuencia con un SDR con referencia fiable (GPSDO), como en `docs/WSPR_CALIBRACION.md`. Error = medida − esperada (Hz).
4. En la WebUI escribe en «Measured at (MHz)» la frecuencia de la medida y en «Error (Hz)» el error, y pulsa **Apply to ppm**: suma `−error / frecuencia` (Hz ÷ MHz = ppm). Guarda. Repite tres veces y usa la media.
5. Verifica con otra portadora: debe quedar en menos de unos 20 Hz a 433 MHz.

**WSPR.** Mantiene su propio offset en hercios (precisión de 1 Hz). Si activas «Use the global frequency correction (ppm)», WSPR usa los ppm globales en lugar de ese offset (resolución de 0,001 ppm ≈ 0,4 Hz a 432 MHz; en WSPR se redondea a hercios enteros); la tabla por potencia, si está activada, tiene prioridad. Para WSPR a ±2 Hz es mejor seguir con el offset en hercios.

**Límites.** El tracker no puede medir su propio error: hace falta un SDR. La deriva térmica no se corrige. Desde 5.2.12 la frecuencia se programa en el SX1262/SX1268 con la palabra exacta del PLL (paso de 0,954 Hz), así que la corrección fina en ppm se aplica de verdad; antes pasaba por un `float` de ≈ 30 Hz de resolución y las correcciones pequeñas se perdían. En SX127x el paso es de ≈ 61 Hz. Con TCXO el efecto es pequeño (decenas a cientos de hercios); en placas con cristal es de kilohercios. *Probado en placa.*

## 26. DAPNET: receptor de buscapersonas POCSAG (5.2.11)

Modo **solo recepción** para la red de radioaficionados DAPNET (*Decentralized Amateur Paging Network*, hampager.de). El tracker **nunca emite** en este modo: no hay balizas APRS, SOS ni mensajes. Se elige en el arranque: **SELECT MODE → DAPNET pager** (no se guarda como modo predeterminado, como MORSE y WSPR).

**Cómo funciona.** El SX1262 se configura en FSK a 1200 baudios (también 512 y 2400), en recepción continua y sin sincronismo hardware, y entrega el flujo de bits en bruto. El decodificador POCSAG (`include/pocsag.h`) busca en software el preámbulo y la palabra de sincronismo `0x7CD215D8`, aplica la corrección BCH(31,21) de hasta 2 bits por palabra, detecta la polaridad invertida y extrae las direcciones (RIC = dirección × 8 + trama), el tipo de función y el texto (alfanumérico de 7 bits o numérico BCD). Es el mismo método que ya usa APRS FSK 9600.

**Pantalla DAPNET** (cabecera: `RX` escuchando, `SYNC` al detectar una transmisión, `MSG` durante 6 s tras un mensaje nuevo):
- Fila 0: frecuencia y velocidad. Sin mensajes: estado del filtro (RIC propios, modo monitor), «Listening…» y la última hora recibida (`Time … (clock)` si ajustó el reloj).
- Con mensajes: `*1/3 1234560 F3 12s` = mensaje 1 de 3, `*` propio (`#` ajeno), RIC, función, antigüedad; debajo hasta 3 líneas de texto (63 caracteres visibles).
- Última fila: RSSI, lotes recibidos (B), mensajes (M) y `T` si ha llegado una hora.
- Submenú (pulsación larga): **Older message**, **Newer message**, **Clear list**, **Monitor all: ON/OFF**, **Change mode**, **Back**. Se guardan los últimos 10 mensajes (solo en RAM).

**Ajustes (WebUI → Transmission mode → DAPNET Pager)**
- *Frequency*: 439,9875 MHz por defecto (frecuencia habitual de DAPNET en Europa, también en España). El SX1262 cubre 150–960 MHz: la banda de 2 m (144,8625 MHz) no es posible.
- *Baud rate*: 1200 (DAPNET); *Deviation*: ±4,5 kHz; *Receiver bandwidth*: 14,6 kHz (con margen para el error del oscilador; usa la calibración ppm del capítulo 25).
- *My RICs*: hasta 8 direcciones (0–2097151) separadas por comas. Sin RIC propios solo se ven los mensajes de los RIC del sistema (RIC 8 = identificación del transmisor, y los RIC de hora).
- *Monitor mode*: lista todos los mensajes oídos, no solo los propios.
- *Time sync*: ajusta el reloj con los mensajes de hora **UTC** de DAPNET (Skyper 2504, AlphaPOC 216, Swissphone 200, Birdy 2000), solo si el GPS no tiene hora válida.
- *Character set*: ASCII o ISO 646 alemán (DIN 66003: `[ \ ] { | } ~` → Ä Ö Ü ä ö ü ß).

**Avisos.** Los mensajes **propios** suenan con la melodía «mensaje para mí» (capítulo 24) y encienden la pantalla.

**Pendiente de confirmar** (la documentación de DAPNET no se pudo leer completa; si me pasas el documento lo ajusto): desviación exacta de los transmisores, juego de caracteres por defecto, correspondencia RIC ↔ indicativo y formato exacto de los mensajes de hora (se aceptan `HHMMSS DDMMAA`, `AAMMDDhhmmss` y 14 dígitos). **Probado en el aire** con el SX1262; la lógica POCSAG está además verificada en PC con un codificador sintético (sincronismo, corrección de errores, polaridad, varios mensajes, ruido).

## 27. GFSK / GMSK por perfil FSK y cabecera de la WebUI (5.2.12)

> Desde la 5.5.10 la WebUI es otra: ver el apartado 52. Lo que sigue describe la anterior.

**Filtro gaussiano del transmisor FSK.** Cada perfil FSK tiene ahora el selector **Modulation / Gaussian filter (TX)** (WebUI → Transmission mode → perfiles FSK): *GFSK BT 0,5* (por defecto, el de G3RUH, igual que hasta ahora), *GMSK BT 0,3*, *GFSK BT 0,7*, *GFSK BT 1,0* o *FSK sin filtro*. Se aplica al emisor del SX126x (`setDataShaping`) al configurar el módem FSK y al volver al perfil. **El receptor no depende de este ajuste.** Para GMSK propiamente dicho (modulación MSK con filtro gaussiano) pon la **desviación = velocidad / 4** (2,4 kHz a 9,6 kbps); con la desviación estándar de G3RUH (3 kHz) la señal es GFSK. Si cambias el filtro, el otro extremo debe usar la misma modulación y un ancho de banda de recepción suficiente. DAPNET (solo recepción) no usa filtro. *Probado en el aire; al cambiar de filtro conviene comprobar el espectro con un SDR.*

**WebUI.** El bloque del receptor **Quectel L76K** (salida NMEA reducida, estado de antena) pasa al **final de la sección GPS**, tras Navigation y PPS, de modo que los grupos del u-blox M10 quedan seguidos; sigue oculto salvo que se detecte un L76K. La cabecera muestra **APRS LoRa+** y debajo `Tracker <versión>`; el apartado **About** conserva toda la información original (incluida la atribución a CA2RXU) y añade una línea entre la información de compilación y la de CA2RXU: `APRS LoRa+ · © 2026 Manuel - EA7JRS`. La versión de la cabecera se lee del firmware (`/version`), así que no puede quedar desfasada.

## 28. Compatibilidad con las placas del proyecto (5.2.12)

Todo lo nuevo de 5.2.11 y 5.2.12 es parte del firmware común y se compila para **todas** las placas de `variants/`; lo que depende del chip o de la placa se desactiva solo, sin cambiar nada en las demás.

| Función | SX1262 / SX1268 | SX1276 / SX1278 | LLCC68 (E220) | SA868 (T-TWR Plus) |
|---|---|---|---|---|
| APRS LoRa, calibración ppm | sí | sí | sí | no (APRS AFSK 1200) |
| Campanas APRS, mensajería | sí | sí | sí | sí |
| APRS FSK 9600 (G3RUH) | sí | sí | no (solo LoRa) | sí |
| GFSK / GMSK (filtro gaussiano) | BT 0,3 · 0,5 · 0,7 · 1,0 · sin filtro | BT 0,3 · 0,5 · 1,0 · sin filtro (BT 0,7 usa 0,5) | no | no |
| MORSE / CW | sí | no | no | sí |
| WSPR, FT8, FT4, FST4W (portadora) | sí | no | no | no |
| DAPNET (recepción POCSAG) | sí | no | no | sí |
| LR-FHSS | sí | no | no | no |
| M17, FM de voz, receptor AIS (con el módulo de VHF) | no | no | no | sí |

- **El selector de modo** (SELECT MODE) solo ofrece los modos que el chip de la placa puede hacer: en una T-Beam con SX1278 verás *APRS LoRa* y *APRS FSK 9600*; en una con SX1262/SX1268 todos, y *LR-FHSS* solo si se activa en la WebUI. La WebUI muestra todos los grupos en todas las placas, pero los de CW, WSPR, DAPNET y LR-FHSS no hacen nada en chips que no los soportan (lo indican sus textos).
- **Placas sin botón** (ESP32-C3 SuperMini DIY y heltec_ht-ct62): no hay selector de arranque; arrancan siempre en el último modo APRS guardado.
- **Placas sin pantalla APRS** (Heltec Wireless Stick Lite V3 TNC y las que definen `NO_APRS_PAGES`): no tienen las pantallas ni la mensajería en pantalla; el resto de funciones de radio y la WebUI funcionan igual.
- **Pantallas distintas:** las pantallas nuevas (CW BEACON, DAPNET, lista de mensajes) se dibujan en el lienzo lógico de 128×64 que ya usa el resto, así que sirven igual en OLED 128×64, en el Heltec Wireless Tracker (160×80) y en el T-Deck (ampliadas ×2).
- **Zumbador:** las campanas APRS suenan en las placas con zumbador pasivo configurado; en las demás no hacen nada.
- **Memoria:** DAPNET añade unos 3 KB de RAM estática (decodificador 220 B + 10 mensajes) y el código nuevo unas decenas de KB de flash; todas las placas usan `huge_app.csv`. Al compilar, comprueba el uso de flash de las placas con menos memoria.
- **Pruebas:** compilado en la CI para todas las placas y probado en placa (T-Beam Supreme, T-Beam v1.2, T-TWR Plus).

## 29. FT8 / FT4 / FST4W beacon y LR-FHSS activable (5.3.0)

**FT8 beacon / FT4 beacon / FST4W beacon.** Se eligen en SELECT MODE (solo SX1262/SX1268) y, como WSPR, no se guardan. Solo transmiten; su única pantalla es la de la baliza (cuenta atrás, hora UTC, satélites). Mensaje «CQ INDICATIVO LOCATOR» o texto libre de hasta 35 caracteres. Un indicativo compuesto o no estándar (`CQ EA8/EA7JRS`, `CQ EG7XYZAB`) sale como hace WSJT-X, sin locator; `/P` y `/R` conservan el locator. Un texto que no sea un mensaje FT8 ni quepa como texto libre (13 caracteres) no se emite («Msg not FT8»). La ranura sale de la hora GPS (FT8 15 s, FT4 7,5 s) y la emisión dura 12,64 s (FT8) o 5,04 s (FT4). La frecuencia es la de **dial**: el tono 0 sale 1500 Hz por encima. FT8 trae 432,174 MHz (lista de WSJT-X); **FT4 no tiene frecuencia por defecto y no emite hasta que se escribe una**. Elige siempre un canal que permita el plan IARU de tu región y la norma nacional: la WebUI avisa si el segmento es de balizas, repetidores o voz digital. La pantalla no se redibuja durante la emisión; el botón la aborta. **FST4W** envía el mensaje de 50 bits de WSPR (indicativo, locator de 4 caracteres y potencia; la potencia se redondea a 0, 3, 7, 10, 13, 17 o 20 dBm) en periodos de 120 s (emisión de 109 s) o 300 s (287 s, experimental), empezando 1 s después del comienzo del periodo. Tampoco tiene frecuencia por defecto. Configuración: WebUI → tarjeta «FT8 / FT4 / FST4W Beacon». Sin pruebas en placa.

**LR-FHSS beacon.** Se activa con el interruptor de su tarjeta en la WebUI (apagado por defecto); entonces aparece en SELECT MODE. Desde la 5.5.3 cada indicativo usa su propia secuencia de saltos, y se pueden elegir las copias de la cabecera (1 a 4) y la potencia escalonada (balizas sucesivas 10 dB más abajo, con la potencia real en el mensaje). Ver `LRFHSS_BALIZA.md`. Experimental; el titular responde de la autorización que exijan las normas nacionales.

Estudio de cobertura de todos los modos: `ESTUDIO_COBERTURA.pdf`. D-Star/DPRS: previsto para 5.4.

## 30. Instalar y actualizar el firmware (5.3.1)

**Por USB (todas las placas).** Abre el instalador web (`https://aprsloraplus.com/install/`) en Chrome o Edge, conecta la placa, pulsa *Detectar placa* (lee placa y versión instalada) y después *Instalar*. La configuración se conserva. Si la placa no aparece, mantén BOOT al conectarla.

**Desde la WebUI (solo placas con dos copias de firmware: T-Beam S3 Supreme y T-Beam 1W).** Administración > *Firmware update*: arriba verás placa, versión y si admite actualización web.
- *Archivo*: elige el `.bin` de tu placa y pulsa *Upload and install*. Si es de otra placa, se rechaza.
- *Por internet o Bluetooth*: **lo hace la app Android APRS LoRa+** (pestaña *Firmware*): busca la versión publicada, la descarga con el internet del móvil, comprueba tamaño y SHA-256 y la envía a la placa por Bluetooth. La placa no descarga nada por sí misma (ya no lleva cliente HTTPS: libera unos KB de flash) y no hay actualización automática al arrancar.

Las placas ESP32 clásicas, ESP32-C3, Heltec S3 y T3S3 no tienen sitio para dos copias: se actualizan por USB. Si una actualización dejase la placa sin arrancar, reinstala por USB.

## 31. Vigilancia de grupo y emergencia remota (5.3.2)

Solo en los modos **APRS LoRa** y **APRS FSK 9600**. Ambas funciones están apagadas por defecto (WebUI → Station → *Group watch & remote emergency*).

**Vigilancia de grupo (estilo ARTS del FT-270E).** Escribe hasta 5 indicativos (sin SSID vale cualquier SSID). La página **GROUP** muestra cada estación con *IN* (oída hace menos de *OUT after* minutos y, si lo has puesto, a menos de *Max km*) u *OUT*, y su distancia o el tiempo desde que se oyó. Al entrar o salir de alcance aparece «IN RNG / OUT RNG indicativo» y suena el zumbador. Tras el arranque se espera ese tiempo antes de dar a nadie por perdido.
- **Sondeo opcional:** con *Poll* ≥ 60 s se envía un mensaje «ping» a quien no se ha oído en ese tiempo; un tracker con este firmware responde «pong» y cuenta como oído. Usa intervalos largos (el canal es compartido y en FSK no hay escucha previa).

**Manejo de la página GROUP (estilo Group Monitor «GM» del FT5DE).** Pulsación larga abre el submenú:
- **Browse**: un cursor recorre los miembros (1P siguiente, 2P salir). Abajo se ve el rumbo, el punto cardinal y la distancia del marcado. Pulsación larga: **GO TO** (abre la brújula apuntando a esa estación), **Quick msg** (respuesta rápida solo a ese miembro) o **Ping**.
- **Radar**: vista tipo APL con tu posición en el centro, norte arriba y cada miembro numerado según su rumbo y distancia (círculo relleno = IN, hueco = OUT o fuera de escala). La escala es automática (se ve «A») o fija de 1 a 500 km: 1P la cambia; *Auto scale* la restablece.
- **Quick msg: all** envía la respuesta rápida (QSL, 73, TNX…) a todos los miembros que están IN, como «SEND to ALL» de Yaesu; **Ping all** pregunta a todos.
- Los miembros aparecen en el radar y en GO TO cuando se ha recibido su posición. Probado en placa.

**Emergencia remota (estilo EAI).** Indica quién puede activarla y un código de 4–12 caracteres. Desde un cliente APRS, enviando un mensaje al tracker: `EAI <código>` inicia la baliza SOS (la misma de la emergencia local, cada 30 s, con posición GPS) durante *Duration* minutos, con alarma sonora y sin cuenta atrás; `EAI STOP <código>` la termina. El tracker contesta «EAI ON n min» o «EAI OFF». Un remitente no autorizado o un código erróneo se ignoran sin respuesta. El gesto del botón la cancela.
- El código viaja sin cifrar: evita errores, no es seguridad. Cada usuario debe asegurarse de que el control remoto está permitido por su normativa.
- Probado en placa.

## 32. KISS por WiFi (5.3.2)

La placa puede ser un **TNC KISS por WiFi** para programas como **APRSdroid** (probado en Android: en *Connection protocol* elige la opción de TNC por TCP/IP), Xastir o YAAC. Solo en **APRS LoRa** y **APRS FSK 9600**, y en placas **ESP32-S3 / C3** (T-Beam S3 Supreme, etc.); las ESP32 clásicas y la T-Deck no lo incluyen.

1. En la WebUI, Administración → *Firmware update*, escribe la **WiFi** (SSID y contraseña) de tu casa o del **punto de acceso del móvil**; es la que usan el KISS por WiFi, el CAT, el rotor y la descarga de satélites.
2. Connectivity → **KISS over WiFi**: activa el interruptor (apagado por defecto), elige el **puerto TCP** (8001 por defecto) y, si quieres, un **puerto UDP** (0 = sin UDP). *Allowed addresses* limita quién puede conectar: direcciones separadas por comas, o un prefijo acabado en punto (`192.168.1.` = toda esa red); vacío = cualquiera de la red.
3. Guarda y reinicia. Al unirse a la WiFi la pantalla muestra durante unos segundos la **IP** y los puertos; también responde como `aprs-lora-plus.local`. En APRSDroid escribe esa IP y el puerto.

- En FSK las tramas que envía el cliente deben ser AX.25 válidas y de un tamaño que quepa en el paquete FSK (si no, se descartan y queda anotado en el registro); lo que se oye por FSK se entrega igual que por LoRa.
- Hasta 3 clientes TCP a la vez. Reciben las tramas oídas por radio y las balizas que emite el propio tracker; lo que envían se transmite por LoRa (los comandos de ajuste KISS se aceptan y se ignoran). UDP: cada datagrama lleva tramas KISS completas y la placa responde a la última dirección que le escribió.
- **Consumo:** la WiFi queda encendida y la placa no entra en sueño profundo.
- **Seguridad:** KISS no tiene contraseña; cualquiera permitido puede transmitir con tu indicativo. Úsalo en redes de confianza y con la lista de direcciones.
- Con el punto de acceso del móvil, la IP puede cambiar entre sesiones: mira la pantalla o usa `aprs-lora-plus.local` si tu aplicación lo resuelve. Probado con APRSdroid en Android por TCP en **LoRa y en FSK**; UDP sin probar. El nombre `.local` (mDNS) lo resuelven bien Windows, macOS y Linux, pero **muchas aplicaciones de Android no**: allí usa la IP que muestra la vista LINK de SYSTEM. El nombre de equipo en la red es `aprs-lora-plus` (se aplica al reiniciar).
- **Estado por HTTP** (5.4.8): con el KISS por WiFi activo, `http://<IP>/api/status` (puerto 80) devuelve en JSON el estado del equipo: indicativo, versión, placa, modo, perfil, frecuencia y parámetros LoRa, batería, digipetidor, SmartBeacon y clientes KISS. Es de solo lectura y respeta la lista de direcciones permitidas. Lo usa S.A.T.-APRS+ (Radio · APRS LoRa+). En el modo de configuración (WiFi AP) la WebUI responde en la misma dirección.

### Comprobación de la configuración (WebUI)

La sección **Config check** de la WebUI revisa la configuración antes de guardarla, además de los límites que ya aplica el firmware:

- **Errores** (detienen *Save* hasta corregirlos o pulsar *Save anyway*): indicativo NOCALL o con formato no válido, ruta mal escrita, contraseña del WiFi AP de fábrica (`1234567890`) o de menos de 8 caracteres.
- **Avisos:** ruta con más de dos saltos, frecuencia LoRa fuera de la banda de aficionados de la región del perfil o fuera de los canales digitales del plan de la Región 1, PIN de control Bluetooth de fábrica (`123456`), KISS por Bluetooth y por WiFi activos a la vez, KISS por WiFi abierto a cualquier dirección.
- **Notas:** perfil en 433,775 MHz con parámetros distintos de SF12 / 125 kHz / CR 4/5.

Los botones de **corrección segura** (ruta `WIDE1-1`, 433,775 MHz, contraseña o PIN aleatorios) solo cambian el campo indicado; nada se guarda hasta pulsar *Save*. La contraseña y el PIN nuevos se muestran para apuntarlos. El número de la barra lateral y el del botón *Save* indican lo pendiente. *Check before every Save* se recuerda en el navegador.

## 33. CAT por WiFi (Hamlib) (5.3.3)

La placa puede hablar el protocolo **NET rigctl** de Hamlib (el de `rigctld`), así que programas como GPredict, `rigctl` o scripts de Hamlib la ven como una radio: leen la **frecuencia**, el **modo** (APRS LoRa o APRS FSK 9600), el **RSSI** y la **potencia**. **No es una radio de audio**: WSJT-X y fldigi no pueden decodificar ni modular a través de ella; solo pueden seguir la frecuencia o, con *PTT = baliza*, hacer que el tracker emita su baliza APRS. Solo en APRS LoRa y APRS FSK, en placas ESP32-S3 / C3.

1. Pon la WiFi en Administración → *Firmware update* (la misma que usa KISS por WiFi); el apartado se llama así por historia.
2. Connectivity → **CAT (Hamlib) over WiFi**: activa el interruptor (apagado por defecto), elige el **puerto TCP** (4532), la **ventana de sintonía** en kHz (0 = el programa no puede cambiar la frecuencia) y, si quieres, las **direcciones permitidas**. *PTT sends an APRS beacon* hace que una orden PTT de Hamlib emita una baliza (apagado por defecto).
3. Guarda y reinicia (o usa **WiFi CAT: ON/OFF** en el submenú de SYSTEM, que se aplica al momento). KISS y CAT comparten el mismo enlace WiFi y pueden estar activos a la vez.
4. Desde el ordenador: `rigctl -m 2 -r aprs-lora-plus.local:4532 f` (modelo 2 = *NET rigctl*).

- Hasta 2 clientes. Sin contraseña: usa redes de confianza y la lista de direcciones.
- **Por USB:** el mismo protocolo por el puerto serie de la placa (115200 baudios). Activa *CAT over the USB serial port* en Connectivity > CAT (apagado por defecto; aplica al reiniciar). Con él activo, el log de ese puerto solo muestra errores. Hamlib no trae modelo serie para este protocolo: usa el backend de `tools/hamlib_backend` (modelo «APRS LoRa+ tracker (USB)», DTR y RTS apagados para no reiniciar la placa) o habla con el puerto directamente. No funciona con la placa en sueño profundo.
- Un cambio de frecuencia pedido por CAT solo vive en RAM: no se guarda y se descarta al cambiar de perfil. El perfil AIS tiene la frecuencia fija.
- El modo no cambia en caliente (se elige al arrancar).
- Protocolo completo para quien quiera hacer su propio cliente o un *backend* de Hamlib: `docs/CAT_HAMLIB.md`. Probado en PC con `rigctl` 4.6.5 y en placa.

## 34. Control por Bluetooth LE, CW por RF y región IARU automática (5.3.4)

- **Control por BLE para la app Android** (APRS LoRa+): segundo servicio BLE junto al KISS (que no cambia). Estado, sensores, GNSS, DAPNET, NMEA, cambio de modo y de perfil, baliza, mensajes, texto CW y manipulador remoto. **Exige emparejar con PIN** (WebUI → Bluetooth → *Control PIN*, por defecto 123456: cámbialo; al cambiarlo se olvidan los móviles emparejados). Detalle: `docs/BLE_CONTROL.md`.
- **CW por RF, escucha:** la primera línea muestra S-meter (S9 = −93 dBm), dBm y SNR; **squelch** ajustable (OFF, −120 a −70 dBm). En la escucha, pulsación corta = siguiente squelch y larga (0,7 s) = salir. El zumbador suena con macros, FH-2, manipulador, entrenador y mando remoto.
- **Región IARU automática:** deduce la región 1/2/3 del GPS y ajusta región, canal y frecuencia de los perfiles LoRa, FSK, FT8 / FT4 / FST4W y CW. Apagada por defecto (WebUI → Transmission mode → *IARU region (auto)*); al arrancar, bajo petición o en marcha, con confirmación *Apply / Keep current* o directa.
- **BLE KISS:** el tracker vuelve a anunciar su nombre y guarda hasta 4 tramas del móvil en cola.
- Probado en placa.

## 35. Modo SAT, rotor, app Android y menos flash (5.3.5)

- **Modo SAT** (*Satellites 70cm*, SELECT MODE o BLE): lista de satélites (70 cm, LoRa / LR-FHSS / TinyGS e Inmarsat), azimut, elevación, distancia, próximo paso y Doppler. Recepción con Doppler (CW, FSK / GMSK, LoRa), emisión con precompensación (apagada por defecto, solo a petición y con indicativo real) y secuenciador de preamplificador / PA / PTT. El archivo de satélites (`sats.txt`) lo envía la **app Android** por BLE; el tracker ya no lo descarga. Detalle: `docs/SAT_MODE.md`.
- **Rotor:** cliente `rotctld` (TCP), GS-232 por Bluetooth SPP y evento BLE para la app. Sigue un satélite, la estación de GO TO, un objetivo fijo (hasta 8), **la última estación APRS oída con posición** (LoRa o FSK, con filtro de indicativos y estimación por velocidad y rumbo) , **la última baliza CW con locator**, el **sol** o la **luna** (ruido solar, rebote lunar; fuentes 6 y 7, con las fórmulas del plotter). Acimut y elevación se calculan desde el GPS del tracker. WebUI → *Antenna rotor*. El servidor `rotctld` del tracker atiende a GPredict.
- **App Android:** controla todas las funciones por BLE y muestra todos los datos. El **firmware se actualiza desde la app** (internet del móvil y BLE, placas con segunda ranura): el tracker ya no lleva cliente HTTPS ni actualización por WiFi. La WebUI conserva la subida de un archivo `.bin`. Escucha CW (`cwrx`), A-GPS para el u-blox M10 y rotor desde la app.
- **GPS u-blox M10:** el puerto del receptor sube a 115200 baudios al arrancar (vuelve a 9600 si no llegan frases válidas).
- **LED verde de recepción** activo de fábrica para balizas y CW (solo si el pin está asignado; en la Supreme, IO21).
- **Pantalla de bienvenida** con el nuevo logo (pin con L+ y tres ondas).
- **Menos flash:** la configuración se lee y se escribe con una tabla de campos y la WebUI es más ligera (Bootstrap recortado, ayudas más cortas). La T-Beam Supreme pasa del 91,1 % al 85,2 % de su partición de aplicación.
- **Instalador web** con lanzadores de Tracker, Rotor y Gateway (`#rotor`, `#gateway`), todos con la misma versión.
- Probado en placa.

## 36. T-TWR Plus, satélites por grupos, AIS y tiempo de internet (5.4.0)

- **LilyGO T-TWR Plus** (entorno `lilygo_t_twr_plus`, Rev2.0 y Rev2.1): la radio es el transceptor FM **SA868** (1 W) y el módem lo hace el ESP32-S3. Modos: **APRS AFSK 1200** (modo 0), **M17** (modo 10: APRS en paquetes M17 y SMS), **FM de voz** (modo 11: VFO con el encoder, 32 memorias, CTCSS / DCS, escaneo, ARTS, EAI, balizas APRS y QSY), DAPNET (144,8625 MHz), CW A1A / MCW, calibración (*Tune carrier*) y GPS L76K. Detalles en `T_TWR.md`.
- **Límites de emisión de la T-TWR:** recepción 136–174 / 400–480 MHz. Emisión solo en las bandas de aficionado de la región IARU según el GPS: Europa (R1) 144–146 y 430–440 MHz, América (R2) 144–148 y 430–450 MHz, R3 144–148 y 430–440 MHz; sin posición, 144–146 / 430–440 MHz. Fijo en el firmware, sin ajuste en la WebUI; fuera de banda el PTT avisa «No TX: out of band». Solo se amplía con un código de desbloqueo firmado para ese equipo (MAC).
- **Satélites por grupos y favoritos:** nuevo archivo `sats_all.txt` con todas las bandas, grupos de CelesTrak y CTCSS. La app (o la WebUI, descargando en el navegador) lo filtra por grupos y favoritos hasta lo que cabe en la placa (900 kB en la T-TWR). Favoritos y categorías desde el menú SAT. En la T-TWR el VFO de FM sigue al satélite con Doppler y tono, y se puede mandar un mensaje o la posición por APRS vía satélite (ISS 145,825 MHz, camino `ARISS`). Ver `SAT_MODE.md`.
- **Receptor AIS** (modo 12 *AIS receiver*): canal A 161,975 / B 162,025 MHz o alternando con el SA868 de la T-TWR; **módulo AIS externo** por UART (dAISy, Quark-elec...) en cualquier placa; o lo que oye el RTL-SDR de la app. Página **AIS** con la lista por distancia, detalle, GO TO, **alarma de colisión** (CPA / TCPA y zona de guardia) y de **socorro** (AIS-SART, MOB, EPIRB), y reenvío !AIVDM a la salida NMEA. Ver `AIS.md`.
- **Tiempo de internet** (lo baja la app de OpenWeatherMap y / o IQAir con las claves del usuario): página **TELEMETRY** (con «NET», y el viento con su fuerza **Beaufort**: `F4 24km/h WSW G40`), *Update from phone*; la presión es el **QNH del altímetro** cuando no hay QNH manual ni uno aprendido del GPS en los últimos 20 min («QNH 1015N»). Nunca en las balizas de meteorología. La caja del rotor lo usa para aparcar con viento fuerte.
- **Radio comercial por I2C** (cualquier placa con pantalla): RDA5807M, Si4703 o Si4735 (este también en onda media, corta y larga), página **BCAST** con RDS.
- **IL2P a 9600** sin scrambler G3RUH, compatible con Dire Wolf y la NinoTNC.
- **Cielo GNSS** para la app (satélites, elevación, azimut, SNR, DOP y error: evento BLE `sky`).
- **WebUI e instalador web** con el icono de la app Android en la cabecera.
- Probado en placa.

## 37. Nombres, WebUI y alertas para la app (5.4.1)

> Desde la 5.5.10 la WebUI es otra: ver el apartado 52. Lo que sigue describe la anterior.

- **Nombres nuevos:** el Bluetooth y el punto de acceso WiFi de configuración se llaman **APRSLoRa+tracker** (antes LoRaTracker y LoRaTracker-AP); el de la salida NMEA, **APRSLoRa+tracker-NMEA**. Un nombre Bluetooth guardado como «LoRaTracker» pasa solo al nuevo.
- **WebUI:** tiempo de internet en *Telemetry > Internet weather* (claves de OpenWeatherMap e IQAir; lo descarga el navegador en la posición del tracker); tema *System* / *Automatic* (por el sol) / *Light* / *Dark* / *Night*; cabecera con los colores del logo; en la T-TWR solo los bloques de su radio y los planes de su banda.
- **Pronóstico con el tiempo de internet:** sin barómetro o sin higrómetro, TELEMETRY pronostica con la presión, su tendencia de 3 h, la temperatura y la humedad de internet.
- **T-TWR Plus:** arranque de la PMU como el de LilyGO (USB hasta 2 A, corte de VBUS a 3,88 V, apagado a 2,6 V); el modo elegido al arrancar se queda en su página; *FM voice* es el modo de serie.
- **Motivo del último reinicio:** tras un fallo (CRASH), el vigilante (WDT) o tensión baja (LOW VOLTAGE) se muestra 2,5 s al arrancar y llega a la app.
- **App Android:** el dial de la banda A muestra la frecuencia y la modulación del modo en curso; luces TX / RX / MSG / EMG; ventanas de emergencia (baliza o mensaje APRS, socorro y colisión AIS, EAI propia y hombre caído) con *SILENCE ALARM* (calla también el tracker), *STOP EAI* e *I'M OK*. En Android Auto las alertas se leen en voz alta y los remitentes llevan su símbolo APRS. Mapa con el radar nacional de AEMET. Protocolo en `BLE_CONTROL.md` (eventos `status` `f`/`mod`, `rf`, `led`, `eai`; órdenes `alarm`, `eai`).
- Probado en placa.

## 38. APRS LoRa+ MAPRS transponder (sin publicar)

Transpondedor AIS **de clase B** por APRS LoRa en la **LilyGO T3 v1.6.1** (LoRa32 V2.1, SX1278 de 433 MHz, GPS y OLED). Entorno `ttgo-lora32-v21_MAPRS` del instalador web; el resto del firmware es el del tracker.

- **No es AIS de VHF:** emite balizas APRS LoRa del perfil náutico AIS en 433,775 MHz (SF9, CR 4/5), banda de aficionados. Lo reciben los equipos APRS LoRa+ con ese perfil; un tracker con el perfil regional (SF12) no lo oye. Los barcos con AIS de verdad no lo ven.
- **Primer arranque:** perfil de baliza náutico AIS con los dos tipos de clase B del perfil: **velero de recreo** (clase B «CS») y **lancha de recreo** (clase B «SO»); en la WebUI y en el plotter solo salen esos dos, y los de clase A no se admiten, escucha antes de emitir (CAD), Bluetooth BLE encendido y SmartBeacon AIS de clase B. Sin indicativo, abre la WebUI en el punto de acceso **MAPRSLoRa+**: indicativo, MMSI, **distintivo marítimo** (el de la licencia de la estación de barco que va con el MMSI; AIS lo manda en los datos estáticos; vacío = el indicativo APRS), nombre, eslora, manga y calado en *Beacons*. El distintivo marítimo **solo se emite comprobado**: con *Check in MarineTraffic* (la clave de su API, de pago, en *MarineTraffic API key*; el transponder pregunta por la WiFi de *Connectivity > WiFi*; MarineTraffic solo conoce barcos que ha recibido por AIS de verdad), **sin clave** con *Look up in MarineTraffic* (abre la ficha pública del barco; si el distintivo coincide, marcar *Confirmed in MarineTraffic*), confirmándolo a mano en el **MARS de la UIT** (*Open ITU MARS*, el registro oficial MMSI ↔ distintivo, y marcar *Confirmed in the ITU MARS*), o desde el plotter. Con *Send it even if not verified* se emite igualmente, con aviso. Si cambias el MMSI o el distintivo, hay que volver a comprobarlo. La cabecera de la WebUI dice «MAPRS transponder» y *Beacons* solo enseña el perfil náutico AIS (el 4.º): es el único perfil del transponder; los otros tres no se usan, ni el botón ni la app pueden cambiar a ellos.
- **Etiqueta legible:** cada 6 minutos (y en la primera baliza) el comentario lleva `AIS B-CS: SEA BREEZE, MMSI 224123456, call EBXY, 12x4 m, draft 1.8 m, sailing;` (`call` solo con distintivo marítimo), que aprs.fi enseña tal cual. Los trackers leen también la forma compacta anterior (`AIS:C224123456,12x4x1.8,37,SEA BREEZE;`). En aprs.fi sale como estación APRS (símbolo de velero o barco, rumbo y velocidad), no como barco AIS: el feed AIS de aprs.fi es solo para receptores AIS de verdad.
- **En los trackers que lo oyen:** el barco entra en su **tabla AIS** (página AIS, pestaña AIS de la app, CPA y alarma de colisión) con su MMSI, nombre, clase y dimensiones, por el canal «L» («APRS LoRa»). Antes de la primera etiqueta, con el MMSI ficticio 8 224 nnnnn del indicativo, que se sustituye al llegar la etiqueta. Con salida NMEA (Supreme, MAPRS) sale además como `!AIVDM`.
- **En el plotter o la app (NMEA):** el barco propio como **`!AIVDO`** (posición cada 10 s con fix, datos estáticos cada 6 min y al cambiar) y las estaciones APRS oídas como blancos AIS (`!AIVDM`). Las estaciones **sin perfil AIS** (solo indicativo y posición) salen como **ayuda virtual a la navegación (AtoN, mensaje 21)** con el indicativo por nombre: el plotter las pinta como marcas de ayuda y no da alarma de colisión con ellas, igual que la pasarela NMEA 2000. Las que traen etiqueta `AIS:` siguen saliendo como clase B. Se puede volver a clase B para todas (en el código, `NMEA_OUT_AIS_ATON 0`). Por **BLE** (servicio de control con el PIN; el plotter APRS LoRa+ y la app) o por **Bluetooth clásico** con *Bluetooth > Protocol > NMEA (BT Classic)* (OpenCPN y plotters con SPP). El ESP32 no puede tener BLE y Bluetooth clásico a la vez: se elige uno en *Bluetooth Type*. Sin NMEA por USB (es la consola).
- **Datos del barco desde el plotter:** el plotter APRS LoRa+ (Ajustes > Embarcación) manda la orden `vessel` al enlazarse y al guardar; el transponder los guarda en su perfil náutico. Si el plotter no tiene datos, toma los del transponder. La baliza siguiente lleva la etiqueta nueva.
- **WebUI propia** (2026-11-15): cabecera «APRS LoRa+ / MAPRS» y solo lo que usa el transponder: **My vessel** (indicativo, nombre, MMSI, distintivo marítimo con MarineTraffic y el MARS de la UIT, tipo de clase B, eslora, manga, calado, comentario), **GPS**, **MAPRS radio** (APRS LoRa con el perfil náutico AIS, 433,775 MHz con SF9 y CR 4/5, CAD encendido y cadencia de clase B, todo fijo; solo se cambia la potencia), **Connectivity** (Bluetooth, KISS por WiFi, CAT, salida NMEA, punto de acceso), **Display** (pantalla OLED) y **Administration**. Sin Station, Beaconing, Telemetry, ni Battery / Notifications / PTT. El firmware no muestra el menú de modos al arrancar (siempre APRS LoRa) y deja el CAD encendido aunque se apague en la configuración.
- Probado en placa.

## 39. Novedades de la 5.4.6

- **Pantallas a color (Heltec Wireless Tracker, T-Deck):** filas cada 10 px, datos desde la fila bajo la cabecera, dibujos más grandes (cielo GNSS y rosa de COMPASS de 28 px, icono de LAST APRS de 40 px, perfil del ALTIMETER de 24 px, radar de GROUP de 26 px) y STATIONS con el rumbo hacia cada estación.
- **Pantallas OLED de 128×64 (T-Beam Supreme y demás), como las de color:** BATTERY con la pila arriba, casi el doble de alta, y la tensión con el estado debajo (el porcentaje en la cabecera); MOON con el disco del tamaño y en el sitio de la rosa de COMPASS; cielo GNSS del mismo tamaño; CLOCK con la luna o el sol a la derecha; LAST APRS con el icono de 28 px; STATIONS alternando el rumbo y la antigüedad.
- **CLOCK > SUN y CLOCK > MOON** (1P en CLOCK): SUN con duración del día o de la noche, orto y ocaso con su azimut, mediodía solar con la altura, crepúsculo civil y el recorrido del sol; MOON con la fase dibujada (al revés en el hemisferio sur), nombre, parte iluminada, edad, salida y puesta.
- **Sol con precisión de almanaque** (0,1′) y **salida y puesta exactas** (menos de un segundo; antes de 2 a 3 min en España y hasta 11 min a 66°): las mismas fórmulas que el plotter, la app, el rotor y la pantalla. El punto de rocío también usa las mismas constantes en todos.
- **Avisos oficiales** (meteorológicos de AEMET, MeteoAlarm y NWS, tsunamis, terremotos y tiempo espacial): los descarga la app y los manda por BLE; el tracker abre una ventana del color del nivel. LP en la ventana o en TELEMETRY > ALERTS abre el aviso entero (tipo, zona, vigencia, texto, instrucciones, posición). En la T-TWR Plus, además, **SAME** de la NOAA Weather Radio en WX1–WX7.
- **Ventanas emergentes nuevas:** mensaje recibido (1P lo abre, 2P cierra) y alarmas (emergencia APRS, hombre al agua, AIS DISTRESS, riesgo de colisión) con distancia y rumbo.
- **Baliza LR-FHSS arreglada** («LRF error -12» en todas las placas) y comprobada con una grabación real; la app Android la recibe (ver `LRFHSS_BALIZA.md`).
- **MAPRS** (transponder AIS por APRS LoRa en la LilyGO T3, apartado 38), barco propio como `!AIVDO`, estaciones APRS sin perfil AIS como ayudas a la navegación (AtoN), etiqueta AIS legible en aprs.fi, distintivo marítimo del MMSI comprobado, orden BLE `vessel` y NMEA por Bluetooth clásico.
- **T-TWR Plus:** LED RGB, todos los botones con función (encoder, PTT lateral, DOWN), audio del altavoz más limpio, sin datos de LoRa en la pantalla.
- **Heltec Wireless Tracker:** constelaciones del UC6580 desde la WebUI (en L1 y L5) y pines de los accesorios; la configuración ya se guarda con el SPIFFS casi lleno.
- **Configuración más segura:** copia temporal comprobada, primer arranque sin SPIFFS sin pantalla negra, registro de arranque visible en el instalador web y salida del punto de acceso manteniendo el botón 2 s.

**También en la 5.4.6** (los .zip de la release se rehicieron el mismo día): distintivo marítimo comprobado en MarineTraffic **sin clave** (*Look up in MarineTraffic* + *Confirmed in MarineTraffic*); más pantallas OLED como las de color; WebUI propia del MAPRS.

## 40. Novedades de la 5.4.7

- **STATIONS** (OLED) con más hueco entre el indicativo, la distancia y el tiempo o rumbo.
- **TELEMETRY:** el pronóstico usa también el tiempo de internet que manda la app (viento, nubes, lluvia y la tendencia de la presión de internet cuando no hay sensor).
- **CLOCK:** las líneas de abajo vuelven a su sitio en la OLED (la luna o el sol de la derecha solo en pantallas de más de 128 px).
- **SUN y MOON** con datos de este instante (apartado 12), un decimal más y, en SUN, arco de 24 px y sol de 3 px; MOON con mares y cráteres. **Rotor to Sun / Rotor to Moon** en su submenú.
- **SPACE WX:** número de manchas solares (**SSN**) y viento solar en tiempo real (velocidad, Bz y Bt) además de SFI, rayos X y Kp; la app los manda por BLE (`spacewx` con `sn`).
- **TELEMETRY > HF** (nueva vista tras SPACE WX): MUF, frecuencia óptima de trabajo (FOT = 85 % de la MUF) y LUF estimadas con el flujo solar, la altura del sol aquí y los rayos X, y el estado de cada banda de 160 a 10 m (*open*, *fair*, *shut*, *abs* absorbida, *poor* con tormenta), con las fórmulas de sat-aprs. La absorción por rayos X solo cuenta de día y crece con la altura del sol, como el modelo D-RAP de SWPC. Es una estimación, no una medida de ionosonda.
- **Terremotos de ShakeNet** (Raspberry Shake) entre los avisos oficiales, además de USGS y EMSC (los descarga la app).
- **SPACE WX en color con el código de NOAA:** G / R / S y la clase de rayos X en un recuadro amarillo (1), naranja claro (2), naranja (3), rojo (4) o rojo oscuro (5) con la letra en negro; el nivel 0 sin color; barras de Kp verdes por debajo de Kp 5 y luego con el color de G1 a G5.
- **Identificador APRS oficial:** las tramas del tracker salen con el destino **`APLJRT`**, asignado por el registro aprs-deviceid el 2026-11-16 (antes `APZLRT`, experimental); la app usa `APLJRA`. Hay sitio para el sufijo Mic-E propio cuando el registro lo asigne.
- **iGate de la app:** el evento BLE `rf` de cada trama recibida lleva el modem (LoRa APRS, AX.25 o M17), la velocidad, la frecuencia y una huella de la trama; la app los manda a APRS-IS como metadatos de recepción (`#is2-meta` de aprsc).
- Probado en placa (T-Beam Supreme).

## Apéndice A — Mapa de pulsaciones por página

| Página | LP abre | Opciones |
|---|---|---|
| MAIN | submenú | Send beacon, Beacon mode, Next profile, Send SOS / Cancel SOS, Display off, Config menu, Back |
| MESSAGES | submenú | Read / reply, Browse list, Mark all read, Delete all, Back (detalle: Reply, Quick reply, Delete, Back) |
| LAST APRS | submenú | Next view, Older station, Newer station, GO TO, Back |
| STATIONS | submenú | Browse, Sort, Filter, Clear list, Back |
| GPS | submenú | GPS on/off, Coords, Units, SBAS, Constellations, Back |
| COMPASS | submenú | Target, Next station, Heading, North, Declination, Reset align, Back |
| ALTIMETER | submenú | Span, Reset profile, QNH, Back |
| TELEMETRY | — | (solo lectura) |
| CLOCK | submenú | Zone, Format, Sync from GPS, Back (en SUN / MOON con rotor, antes: Rotor to Sun / Rotor to Moon) |
| LORA | submenú | Next profile, Power, Reset counters, Heard list, Back |
| GROUP | submenú | Browse, Radar, Quick msg: all, Ping all, Back (con cursor: GO TO, Quick msg, Ping, Back) |
| SYSTEM | submenú | Bluetooth: ON/OFF, BT data: KISS/TNC2, WiFi KISS: ON/OFF, WiFi CAT: ON/OFF, Back (1P alterna a la vista LINK si hay conexiones activas) |
| WSPR (solo modo WSPR) | submenú | Beacon ON/OFF, Tune carrier, Change mode, Back |
| FT8 / FT4 / FST4W (solo esos modos) | submenú | Beacon ON/OFF, Change mode, Back |
| MORSE (solo modo MORSE) | submenú | 1–5 (macros), Listen CW (RF), Trainer: listen, Trainer: keying, CW beacon ON/OFF, Clear text, Change mode, Back |
| CW BEACON (solo modo MORSE) | submenú | Beacon ON/OFF, Send now, Tune carrier, Change mode, Back |
| DAPNET (solo modo DAPNET) | submenú | Older message, Newer message, Clear list, Monitor all ON/OFF, Change mode, Back |

## Apéndice B — Archivos nuevos y modificados

**Nuevos (5.1.0):** `include/ax25_g3ruh.h`, `src/ax25_g3ruh.cpp`, `include/cw_morse.h`, `src/cw_morse.cpp`, `docs/MODOS.md`, `docs/FSK_G3RUH.md`, `docs/CW_MORSE.md`.
**Nuevos (5.3.0):** `include/ft_beacon.h`, `src/ft_beacon.cpp`, `lib/ft8lib/`, `docs/ESTUDIO_COBERTURA.md/.pdf`; modificados `configuration`, `web_utils`, `sleep_utils`, `pages_utils`, WebUI.
**Modificados (5.2.12):** `configuration`, `lora_utils`, `web_utils`, `LoRa_APRS_Tracker.cpp` y la WebUI (GFSK/GMSK, bloque L76K, cabecera y About).
**Nuevos (5.2.11, DAPNET):** `include/pocsag.h`, `include/dapnet_utils.h`, `src/dapnet_utils.cpp`, `tools/test_pocsag.cpp`; modificados `configuration`, `lora_utils`, `pages_utils`, `web_utils` y la WebUI.
**Nuevos (5.2.11):** `tools/test_lrfhss.cpp`, `include/lrfhss.h`, `src/lrfhss.cpp`, `docs/LRFHSS_BALIZA.md` (restaurados); modificados `configuration`, `gps_utils`, `lora_utils`, `pages_utils`, `web_utils`, `LoRa_APRS_Tracker.cpp` y la WebUI.
**Nuevos (5.2.10):** `tools/test_wspr_tones.cpp`; modificados `configuration`, `lora_utils`, `pages_utils`, `web_utils`, `wspr` y la WebUI.
**Nuevos (5.2.1):** `include/aprs_icons.h` (iconos APRS 24×24 de 1 bit, generados con `tools/gen_aprs_icons.py` a partir de las hojas aprs-symbols del iGate); `pages_core` y `pages_utils` modificados.
**Nuevos (5.2.0):** `include/wspr.h`, `src/wspr.cpp`, `docs/WSPR.md`; modificados `configuration`, `lora_utils`, `pages_utils`, `web_utils`, `LoRa_APRS_Tracker.cpp` y la WebUI.
**Nuevos (pantallas):** `include/pages_core.h`, `include/pages_utils.h`, `include/wmm.h`, `include/wmm_coeffs.h`, `src/pages_core.cpp`, `src/pages_utils.cpp`, `src/wmm.cpp`, `tools/wmm_cof_to_header.py`, `docs/`.
**Modificados:** `LoRa_APRS_Tracker.cpp`, `baro_utils`, `button_utils`, `display`, `gps_utils`, `keyboard_utils`, `lora_utils`, `mag_utils`, `menu_utils`, `msg_utils`, `notification_utils`, `power_utils`, `sleep_utils`, `station_utils`, `wx_utils` (cada uno en `src/` e `include/`) y `variants/ttgo_t_beam_s3_SUPREME_v3/board_pinout.h`.
**Modificados además en 5.1.0:** `configuration`, `lora_utils`, `notification_utils`, `pages_utils`, `web_utils`, `data_embed/index.html`, `data_embed/script.js`.
**Ficheros de datos en flash:** `/pagesCfg.dat`, `/loraPower.dat`, `/aprsMsgLog.txt`.

## Apéndice C — Herramientas

`tools/wmm_cof_to_header.py` convierte el fichero oficial `WMM.COF` en `wmm_coeffs.h` (coeficientes WMM2025, época 2025.0). Cuando salga un modelo nuevo, ejecuta el script con el nuevo `.COF` y recompila.

## 41. Novedades de la 5.4.8

- **Botón con la pantalla apagada** (modo ECO o ahorro de batería): la pantalla se enciende en cuanto se aprieta y se redibuja al momento; esa pulsación solo enciende (con un doble clic rápido, la segunda pasa de página). Cada pulsación reinicia la cuenta del apagado: antes la pantalla se apagaba a los 4 s de encenderla aunque se pasaran páginas.
- **CLOCK > EME** (1P desde MOON): rebote lunar en la frecuencia en uso desde la posición propia: `Loss` (pérdida del trayecto de ida y vuelta), `Echo` (retardo del eco), `Doppler` del propio eco y la altura y la distancia de la Luna; del Sol, distancia en UA, irradiancia fuera de la atmósfera e índice UV de cielo despejado. Son datos para la estación: el tracker no tiene potencia para el rebote lunar.
- **WebUI > Config check:** comprobación de la configuración antes de guardar (apartado 32).
- **Estado por HTTP** (`/api/status`) con el KISS por WiFi activo (apartado 32), para S.A.T.-APRS+.
- **SmartBeacon «APRS standard»** (ajuste 6 de cada baliza, WebUI): 30 min por debajo de 5 km/h, 90 s desde 100 km/h, giro de 30° + 240 / velocidad en mph, 15 s como mínimo entre balizas. Gasta mucho menos canal que los ajustes de corredor, bici y coche.
- **Remote de la app:** ◀ ▶ y *Back* hacen de botón del equipo (vistas de cada página incluidas) y las opciones de GNSS, zona, potencia, QNH y declinación salen una a una.
- **HF y SPACE WX con el Hp30** de GFZ (media hora) cuando la app lo manda; si no, el Kp.
- Probado en placa.

## 42. Novedades de la 5.4.9

- **Estado propio una vez.** Con el campo *Status* del perfil vacío, el tracker manda una sola vez por versión e indicativo el estado «APRS LoRa+ 5.4.9», unos 10 minutos después de arrancar. Las webs como aprs.fi conservan para siempre el último estado recibido: en estaciones que venían de otro firmware seguía saliendo el enlace a aquel proyecto. Si escribes tu propio *Status*, se manda el tuyo y este no.
- **Modo de arranque por USB:** `MODE LORA` o `MODE FSK` por el puerto serie (115200) deja ese modo APRS como el de arranque y reinicia. El menú de modos apunta en el registro lo que vio («Mode menu: saved 1, button GPIO 38 idle, 0 clicks…»).
- **Registro limpio** en las T-Beam v0.7 / v1.x y la Hydra: ya no sale «gpio_pullup_en: GPIO number error» por el botón.

## 43. Novedades de la 5.5.0

Versión que unifica todo el ecosistema APRS LoRa+ (tracker, app, rotor, Display, plotter, pasarela NMEA 2000 y OBD-II). Detalles en `releases/RELEASE_5.5.0.md`.

- **RadioLib 8.0.0.** El control de la radio pasa a la API nueva de RadioLib (frecuencias y velocidades en Hz / bps). APRS no cambia. **Sin probar aún en la T-Beam Supreme.**
- **Modos nuevos.** **SSDV** (imágenes JPEG en paquetes UKHAS por LoRa o FSK con Reed-Solomon; origen: patrón de prueba, URL por WiFi, subida por BLE desde la app o cámara OV2640), **RTTY** (baliza UKHAS `$$INDICATIVO,contador,…` o texto, Baudot ITA2 o ASCII) y **POCSAG** (emisión de un aviso a un RIC, 512 / 1200 / 2400 bps). En las placas de radio FM (SA868 / T-TWR) y el MAPRS no se incluyen.
- **WebUI por la red local** (`wifiAP.webMode`): además del punto de acceso propio, el equipo puede unirse a tu WiFi y servir la WebUI (mDNS `aprs-lora-plus.local`), a demanda o siempre.
- **CW / Morse:** decodificador adaptativo (umbral punto/raya según el ritmo real), macros `{RST}` `{CNT}` `{GRID}` con número de serie de concurso, y trainer Koch adaptativo.
- **Presets de frecuencia por modo** con el canal del plan de bandas IARU de la región y aviso de segmento de balizas / satélite / fuera de banda (apartado de MODES). **Suelo mínimo entre balizas** (anti-flood, 30 s por defecto) que ninguna baliza de posición automática salta, salvo una de emergencia.

## 44. Novedades de la 5.5.1

Versión del tracker alineada con la app Android 5.5.1 (el resto del ecosistema sigue en la 5.5.0). Detalles en `releases/RELEASE_5.5.1.md`.

- **SSDV: descarga a la app de la imagen recibida.** El tracker guarda una copia de la **última imagen SSDV recibida completa** y la sirve por BLE a trozos (orden `ssdvrx`), para que la app Android la **vea, guarde y comparta** (WhatsApp, Telegram…). No transmite; solo en las placas con modo SSDV.
- **MUF medida por ionosonda en la vista HF.** La app Android baja la ionosonda GIRO más cercana (servicio KC2G) y le manda al tracker la **foF2 y la MUF(3000) medidas** en la orden `spacewx` (campos `fo` / `mu`). Con una medida de menos de 2 h, **TELEMETRY > HF usa esa MUF real** en vez de la estimada a partir del flujo solar, así que la frecuencia máxima utilizable y el estado de las bandas son más fiables. El nombre de la ionosonda no se guarda ni se muestra.

## 45. Novedades de la 5.5.3

Versión del tracker alineada con la app Android 5.5.3 y con APRS LoRa+ Display 5.5.3 (la 5.5.2 no se publicó). Detalles en `releases/RELEASE_5.5.3.md`.

- **Datos de las páginas para APRS LoRa+ Display.** Orden `view` (`caps.view`): las pantallas Waveshare pequeñas dibujan ellas las páginas del tracker con sus datos (baliza, última estación, brújula, altímetro, pronóstico, rotor y el monitor de grupo **GM**). La orden `goto` hace GO TO a una estación desde la pantalla.
- **Tramas enteras de los satélites.** En el modo SAT el tracker guarda las 12 últimas tramas recibidas en bruto (orden `satfr`) para que la Display y la app decodifiquen la telemetría; antes solo llegaba una línea de texto.
- **T-TWR: satélites de datos a 9600.** En el modo SAT, *Listen* sobre un transmisor FSK / GFSK / GMSK de 9600 baudios de la banda del módulo pasa el SA868 a audio plano y al demodulador G3RUH sin reiniciar (en 70 cm CroCube, GRBBeta, KOSTKA, LASARsat, Marina…; en 2 m el APRS de KNACKSAT-2). Solo recepción.
- **ISS en 437,825 MHz.** El archivo de satélites trae el APRS actual de la ISS (RS0ISS, AFSK 1200) y el digipetidor de IO-86; ARICA-2 e IO-86 salen en el grupo de aficionados.
- **Batería.** Eco de pantalla y de GPS encendidos de serie en la configuración nueva o de fábrica, *modem sleep* de la WiFi con los servidores NMEA / KISS por TCP y NTP cada 6 h.
- **Balizas.** LR-FHSS: secuencia de saltos por indicativo (cambia con los ajustes de serie; el receptor la lee de la cabecera), copias de la cabecera y potencia escalonada. WSPR: indicativos compuestos y locator de 6 caracteres (mensajes tipo 2 y 3; apartado 22.2). CW: rayas de potencia escalonada tras el texto (21.6). FT8 / FT4: el «CQ» de un indicativo no estándar sale legible y un texto que no es un mensaje FT8 ya no se emite («Msg not FT8»). Las opciones nuevas vienen apagadas. Comprobado en PC; **sin probar en el aire**.

## 46. Novedades de la 5.5.4

Versión de correcciones, alineada con el iGate / digipeater 5.5.4 y la app Android 5.5.4. Detalles en `releases/RELEASE_5.5.4.md`.

- **Emergencias Mic-E.** El estado Mic-E se lee del destino de la trama según la norma: una emergencia enviada con ambigüedad de posición ahora sí se detecta (alarma y aviso). Los estados personalizados salen como `Custom-n` y la mezcla de estándar y personalizado como `Unknown`.
- **Digipeater.** No repite otra vez una trama que ya lleva su indicativo en la ruta.

## 47. Novedades de la 5.5.5

Versión de mantenimiento, con el mismo número que el iGate / digipeater, la caja del rotor, la Display y la app Android. Detalles en `releases/RELEASE_5.5.5.md`.

- **Librerías al día.** NimBLE-Arduino 2.6.0, Adafruit GFX 2.0.0 y Adafruit SSD1306 2.5.18.
- **TCXO.** La tensión del TCXO de cada placa va en la configuración de RadioLib 8, que la aplica al arrancar la radio.
- Nada cambia en el manejo.

## 48. Novedades de la 5.5.6

Con el mismo número que el iGate / digipeater 5.5.6. Detalles en `releases/RELEASE_5.5.6.md`.

- **Plataforma espressif32 9.0.0** (Arduino core 4.0, ESP-IDF 6), la misma que el iGate. Las T-Deck siguen en la 6.3.1.
- **WebUI con el tema automático de serie**: claro de día y oscuro de noche según la salida y la puesta del sol en la posición del tracker. Si ya habías elegido otro tema en el navegador, se conserva.
- **iGate APRS LoRa+**: las estaciones con el destino `APLJRG` salen como «APRS LoRa+ iGate» en la lista de oídas.
- Nada cambia en el manejo.

## 49. Novedades de la 5.5.7

Corrección de la 5.5.6. Detalles en `releases/RELEASE_5.5.7.md`.

- **Vuelta a la plataforma espressif32 8.0.0**: con la 9.0.0 (Arduino core 4.0) el tracker dejaba de verse por Bluetooth y la app daba error de conexión. Se conservan el resto de mejoras de la 5.5.6.
- **Actualiza por USB** con el instalador web: como el Bluetooth estaba caído, el OTA por la app no funcionaba.
- Nada cambia en el manejo.

## 50. Novedades de la 5.5.8

- **El estado APRS muestra la versión del firmware**: con el campo Status vacío, el tracker anuncia «APRS LoRa+ <versión>» y lo re-anuncia cada 6 horas, para que en aprs.fi se vea el firmware que lleva instalado. Si tienes un Status propio escrito, la versión se anuncia al menos una vez por versión y el resto del tiempo sale tu Status.
- Al actualizar el firmware se vuelve a anunciar la versión nueva. Detalles en `releases/RELEASE_5.5.8.md`.

## 51. Novedades de la 5.5.9

- **Bluetooth arreglado**: desde la 5.5.5 el tracker no aparecía en el escaneo Bluetooth del móvil ni de la app. La causa era la biblioteca NimBLE-Arduino 2.6.0, que cambió cómo monta el anuncio BLE: con el nombre del equipo y el UUID de servicio de 128 bits, el anuncio pasaba de 31 bytes y no llegaba a emitirse, así que el móvil no veía el equipo. Se vuelve a la **NimBLE-Arduino 2.5.2**, la del resto del ecosistema y la última con la que el Bluetooth se confirmó en placa (5.4.7); el código Bluetooth no cambia.
- **Cómo actualizar**: como el Bluetooth estaba caído, la actualización OTA por la app no sirve; flashea por **USB con el instalador web** (`https://aprsloraplus.com`, Chrome con Web Serial). Con la 5.5.9 vuelven el Bluetooth y el OTA por la app. Detalles en `releases/RELEASE_5.5.9.md`.

## 52. Novedades de la 5.5.10

**WebUI nueva.** La página de configuración se ha rehecho; sustituye a la descrita en los apartados 23, 27 y 37. Se abre igual (punto de acceso del tracker o su dirección en la red local).

![WebUI: Panel](img/webui_panel.png)

![WebUI: Estación: perfiles y símbolo](img/webui_estacion.png)

![WebUI: Radio y formatos](img/webui_radio.png)

![WebUI: Comprobar](img/webui_comprobar.png)

- **Cabecera**: idioma (ES / EN), tema (automático, del sistema, claro, oscuro, noche) y **Guardar**. Al guardar, el equipo se reinicia.
- **Panel**: indicativo, firmware y placa, LoRa en uso, ruta, KISS y memoria libre; botón para enviar una baliza.
- **Estación**: los 3 perfiles APRS y el perfil náutico AIS. Cada perfil APRS tiene su indicativo-SSID, símbolo (automático según el SSID o elegido, con iconos a color), estado Mic-E, comentario, y SmartBeacon o **intervalo fijo propio (mínimo 20 minutos)**. Comunes: ruta, altitud, y **PHG / PHGR / DFS** (potencia, altura, ganancia y directividad de la antena, o intensidad de señal; solo sale en perfiles con intervalo fijo; altura 0 = la del GPS).
- **Radio y formatos**: perfiles LoRa / FSK con los canales de su región IARU, región automática («Detectar ahora»), calibración de frecuencia y CAD.
- **Modos y balizas**: CW (manipulador, teclado FH-2 con «Leer tecla»), WSPR, FT8 / FT4 / FST4W, LR-FHSS, SSDV, RTTY, POCSAG, satélites (grupos, descarga de la lista, secuenciador), rotor, receptor AIS, FM de la T-TWR (VFO y memorias) y radio comercial (presintonías). Solo aparecen los que tiene la placa.
- **GNSS y sensores**: los ajustes del receptor GNSS que lleva la placa, batería y telemetría, tiempo de internet, DAPNET, LEDs y zumbador (con sus pines).
- **Equipo y red**: Bluetooth, WiFi, KISS y CAT por red, NMEA por UART, pantalla, arranque y PTT, grupo y EAI, y firmware (copia de la configuración, actualización, reinicio).
- **Comprobar**: lista de errores y avisos de la configuración. Con errores no se puede guardar.
- **Pines**: bajo cada campo de pin se indica si está libre u ocupado. En la T-Beam S3 Supreme la guía muestra el conector de expansión con sus etiquetas y el botón «Usar los pines sugeridos».
- **Ya no están en la WebUI**: el distintivo marítimo del perfil AIS y su comprobación (plotter o app), las estaciones oídas y los mensajes (pantalla del equipo y app).
- La WebUI nueva **no se ha probado en una placa**; si diera problemas, la 5.5.9 lleva la anterior. Detalles en `releases/RELEASE_5.5.10.md`.

## 53. Novedades de la 5.5.11

Versión de correcciones, tras revisar el tracker frente a la especificación APRS (`APRS_AUDIT.md`).

- **PHG / PHGR / DFS**: con la extensión activa la baliza se envía con la posición **sin comprimir**, que es la única tras la que una extensión de datos es válida; antes iba detrás de una comprimida y los mapas no dibujaban el alcance. La altura es la de la antena **sobre el terreno medio**: ya no se toma la altitud del GPS, y con 0 se anuncian 10 pies. **Si usas PHG con la altura a 0, escribe la tuya** (*Estación > PHG / DFS*).
- **Digipeater**: solo repite cuando `WIDE1-1` es el primer salto sin usar de la ruta, y no repite dos veces la misma trama en 30 s (antes 15).
- **Boletines y grupos**: los mensajes a `BLNn`, `ALL`, `QST`, `CQ`, `NWS…` y `SKY…` salen en pantalla y se guardan con el grupo delante (`[BLN1] texto`), sin acuse. El mismo boletín, una vez cada 30 min. No en el modo tracker simplificado.
- **Mensajes**: el cuerpo se recorta a 67 caracteres, el límite de APRS. Lo que sobra no se envía.
- **«ping»**: el tracker ya no contesta «pong» por su cuenta. Se puede volver a encender en *Estación > Baliza (común) > Contestar «pong» a un «ping»*.
- **Presión sin GPS**: una altitud guardada imposible ya no dispara la presión (se llegó a ver 1967 hPa). Sin GPS ni QNH y con una altitud guardada dudosa se muestra la presión medida, sin reducir al nivel del mar.
- **T-Beam S3 Supreme**: arreglado un reinicio en bucle al arrancar cuando fallaba una lectura de los sensores. Si el sensor ambiental arranca al segundo o tercer intento, el registro lo dice.
- **WebUI**: el nombre de la placa cabe en su casilla del Panel.
- Nada de esto **se ha probado en una placa ni en el aire**: está comprobado en el PC y compila en la CI. Detalles en `releases/RELEASE_5.5.11.md`.

## 54. Novedades de la 5.5.12

El tracker lee lo que recibe con el mismo núcleo APRS que el resto de equipos (`aprs-core`), y la T-TWR Plus gana FSK 4800 y filtro de CW.

- **Mensajes**: un mensaje que empieza por «ack» o que lleva llaves en el texto se muestra entero. Los que traen el acuse incluido (`{12}34`) se confirman con su número. Un mensaje repetido se reconoce por remitente, número y texto durante una hora: los reintentos no se guardan dos veces y el mismo texto enviado de nuevo sí se guarda.
- **Estaciones**: las meteorológicas ya no muestran el viento como rumbo y velocidad, y el comentario sale sin el rumbo, el PHG ni el `!DAO!`.
- **SmartBeaconing**: el giro que hace balizar se calcula con la velocidad en mph, como en HamHUD y Dire Wolf. Con «APRS standard» a 50 km/h son 38° (antes 34°): baliza algo menos en los giros suaves.
- **PHGR**: la baliza lleva la barra tras la tasa (`PHG51324/`).
- **Localizador**: corregido en 180° E y en los bordes de cuadro.
- **Mic-E**: el estado se escribe «Emergency», sin exclamación.
- **Selector de modos**: «APRS FSK 9600» pasa a «APRS FSK».
- **T-TWR Plus, APRS FSK 4800**: en el perfil FSK, *velocidad* 9600 o 4800. La de 4800 es la que usa el DM-32 con WAVE-X+.
- **T-TWR Plus, filtro de CW y ZIN**: la escucha de CW filtra el tono y muestra su frecuencia en Hz para centrar la sintonía.
- **WebUI, presets de frecuencia**: baliza CW, telegrafía, FT8 / FT4 / FST4W, RTTY y DAPNET / POCSAG tienen un desplegable con los canales de tu región IARU; se puede seguir escribiendo la frecuencia a mano. La baliza CW y la telegrafía tienen listas distintas.
- Nada de esto **se ha probado en una placa ni en el aire**: está comprobado en el PC y compila en la CI. Detalles en `releases/RELEASE_5.5.12.md`.

## 55. Novedades de la 5.5.13

- **APRS FSK, arreglo del selector de velocidad**: en la 5.5.12, elegir 9600 o 4800 en *Velocidad* dejaba el modo APRS FSK sin arrancar en las placas LoRa (en la T-TWR funcionaba). Ya no pasa, y una configuración guardada así vuelve a valer al actualizar, sin tocar nada.
- **APRS FSK a 4800 en las placas LoRa**: con el arreglo, el selector sirve también en ellas. Los dos extremos tienen que ir a la misma velocidad.
- **Desviación y ancho de recepción en kHz**: los dos campos del perfil FSK decían Hz y están en kHz (3 y 39 de serie).
- **IL2P con la corrección al máximo**: se emite en el nivel 1 («max FEC»), el de Dire Wolf de fábrica, que corrige 8 bytes erróneos por bloque. Son de 8 a 14 bytes más por trama. Lo leen todos los equipos sin actualizar.
- **Lectura de tramas**: posiciones con el hemisferio en minúsculas y GPS en crudo (`$GPRMC`, `$GPGGA`) con velocidad, rumbo y altitud.
- Nada de esto **se ha probado en una placa ni en el aire**. Detalles en `releases/RELEASE_5.5.13.md`.

## 56. Novedades de la 5.5.14

- **CW, emisión más limpia** (placas con SX126x): la portadora sube y baja en 3,4 ms en lugar de 0,2 ms (menos chasquidos) y el oscilador sigue encendido entre elementos (menos gorjeo).
- **CW, recepción más robusta**: el detector promedia el nivel antes de decidir y el decodificador clasifica puntos y rayas al acabar la letra: acierta desde la primera aunque la estación vaya a otra velocidad, y una portadora sostenida no escribe letras. También en la CW de satélites y en la T-TWR.
- **Manipulador yámbico común**: el mismo de la DM-32 y la RT-880G. Ajustes nuevos en *WebUI > CW*: **Peso** (raya : punto, 2,5 a 4,5; 3,0 de serie) y **Espaciado automático entre letras** (apagado de serie). El tacto con las palas puede variar algo respecto al anterior.
- **Búsqueda de centro** (placas LoRa; *WebUI > CW > Escucha: buscar estaciones a ±6 kHz*, apagado de serie): tras 15 s sin señal, la escucha recorre ±6 kHz y se queda en la estación que encuentre. La pantalla muestra `SRCH` mientras busca y el desplazamiento (`+4.5k`) cuando se queda. Solo mueve la recepción; mientras busca puede perder el principio de una llamada en la frecuencia.
- **WebUI**: el modo se llama «APRS FSK (G3RUH)» (admite 9600 y 4800 bd).
- Nada de esto **se ha probado en una placa ni en el aire**. Detalles en `releases/RELEASE_5.5.14.md`.

## 57. Novedades de la 5.5.15

- **APRS FSK 9600 / 4800 desde el propio equipo**: con el modo APRS FSK activo, en el submenú de la pantalla principal aparece **FSK rate**, que alterna 9600 (G3RUH) ⟷ 4800 (compatible con la DM-32). Aplica la desviación estándar de cada una (±3 kHz / ±1,2 kHz), guarda y reinicia la escucha; afecta a emisión y recepción. La frecuencia no cambia (sigue la del plan de bandas); la fila de estado muestra la velocidad. Sólo en placas SX126x; la T-TWR no lo muestra. En la WebUI, al cambiar la velocidad se autocompleta la desviación estándar.
- **432,500 MHz es la frecuencia APRS FSK de IARU R1**: verificado contra el plan de bandas IARU R1 de 70 cm (432,500 «New APRS frequency», balizas exclusivas 432,400–432,490). Los perfiles de R1 arrancan con la frecuencia FSK en 432,500; el aviso del plan de bandas ya no marca 432,500 como balizas y la región IARU automática usa 432,500 como canal FSK de R1.
- **WSPR usa la calibración del oscilador (ppm) de serie**, como el resto de modos (arrancaba sin corrección y quedaba desviado como el APRS FSK).
- **Escucha de CW lenta más robusta**: a 12 WPM y 5 dB sobre el ruido, de 124 a 32 errores por cada 100 caracteres (banco `tools/cw_rx_bench.cpp`); sin tocar las velocidades medias ni altas.
- Nada de esto **se ha probado en una placa ni en el aire**. Detalles en `releases/RELEASE_5.5.15.md`.

## 58. Novedades de la 5.5.16

- **Indicativo y ruta con las reglas comunes del ecosistema** (`aprs-core`, las del iGate, la DM-32 y la RT-880G). *Comprobar configuración* avisa además de TCPIP y las q de APRS-IS en la ruta, de RELAY / WIDE / TRACE obsoletos, de WIDEn sin saltos, de más de 8 digipeaters y de WIDE1-N fuera del primer sitio, y dice el motivo concreto. N0CALL cuenta como indicativo de fábrica igual que NOCALL, con cualquier SSID.
- **APRS FSK: ancho de recepción según la velocidad**: al elegir 9600 o 4800 (en la WebUI o con *FSK rate* desde el equipo) el perfil toma también su ancho de recepción, 39 kHz a 9600 y 14,6 kHz a 4800. Un ancho puesto a mano se respeta. Un perfil ya guardado a 4800 no cambia solo: vuelve a elegir la velocidad.
- Nada de esto **se ha probado en una placa ni en el aire**. Detalles en `releases/RELEASE_5.5.16.md`.
