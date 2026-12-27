<p align="center"><a href="https://aprsloraplus.com/"><img src="docs/img/aprs-lora-plus-banner.jpg" alt="APRS LoRa+ · Tracker · APRS · Map · Alerts" width="100%"></a></p>

# APRS LoRa+

[![release](https://img.shields.io/github/v/release/EA7JRS/APRS-LoRa-Plus?include_prereleases&color=red)](https://github.com/EA7JRS/APRS-LoRa-Plus/releases) [![build](https://github.com/EA7JRS/APRS-LoRa-Plus/actions/workflows/commit.yml/badge.svg)](https://github.com/EA7JRS/APRS-LoRa-Plus/actions/workflows/commit.yml) ![license](https://img.shields.io/badge/license-GPL--3.0-blue) ![platform](https://img.shields.io/badge/platform-ESP32%20%7C%20ESP32--S3%20%7C%20ESP32--C3-lightgrey) [![Donate · PayPal.me](https://img.shields.io/badge/Donate-paypal.me%2Fea7jrs-0070E0?logo=paypal&logoColor=white)](https://paypal.me/ea7jrs)

**APRS LoRa+** es una ampliación y mejora de los firmwares de Ricardo Guzman (CA2RXU), [LoRa APRS Tracker/Station](https://github.com/richonguzman/LoRa_APRS_Tracker) y [LoRa APRS iGate](https://github.com/richonguzman/LoRa_APRS_iGate), para placas ESP32 y nRF con módulos LoRa y GPS. Les añade diferentes modos de transmisión y mejoras que reúnen lo último de los estándares del protocolo APRS: FX.25, IL2P con CRC, PHG, PHGR, DFS y CAD mejorado, además de cálculos algorítmicos de base científica de las áreas de Meteorología, Astrofísica, Física, Navegación Marítima y Navegación Astronómica. Desarrollado por **Manuel EA7JRS** ([@EA7JRS](https://github.com/EA7JRS)).

Mantiene todo lo de la base (APRS LoRa, GPS, mensajes, telemetría, Bluetooth/KISS, Winlink, WebUI…) y añade nuevos modos de radio, una interfaz de pantallas con un solo botón y herramientas de calibración.

> **English:** APRS LoRa+ extends the CA2RXU LoRa APRS Tracker/Station firmware (ESP32 + LoRa + GPS) with new radio modes (APRS FSK 9600 G3RUH, CW/Morse, WSPR beacon, DAPNET pager receiver), an 11-page one-button UI, quick-reply messaging, global frequency (ppm) calibration and a reorganised Web UI. Documentation is mostly in Spanish; the user manual and quick guide are also available in English (see below). GPL-3.0.

## Ecosistema APRS LoRa+

Este repositorio es el tracker y el centro del ecosistema: hospeda la [página del proyecto](https://aprsloraplus.com/) (qué es LoRa APRS, modos de baliza, CW, emergencias, plotter, rotor y Display, en español e inglés) y el [instalador web](https://aprsloraplus.com/install/). Proyectos relacionados:

| Proyecto | Qué es |
|---|---|
| [APRS-LoRa-Plus-Android](https://github.com/EA7JRS/APRS-LoRa-Plus-Android) | App Android compañera del tracker (BLE/KISS, mensajería, SDR, satélites, rotor, Android Auto…) |
| [APRS-LoRa-Plus-Display](https://github.com/EA7JRS/APRS-LoRa-Plus-Display) | Pantallas táctiles Waveshare para el tracker, por BLE |
| [APRS-LoRa-Plus-Rotor](https://github.com/EA7JRS/APRS-LoRa-Plus-Rotor) | Controlador de rotores compatible con Hamlib |
| [APRS-LoRa-Plus-I-Gateway](https://github.com/EA7JRS/APRS-LoRa-Plus-I-Gateway) | iGate / pasarela APRS LoRa+ |
| [APRS-LoRa-Plus-Plotter](https://github.com/EA7JRS/APRS-LoRa-Plus-Plotter) | Plotter náutico (Waveshare 7″) e instrumento de viento (4″) |
| [APRS-LoRa-Plus-NMEA2000](https://github.com/EA7JRS/APRS-LoRa-Plus-NMEA2000) | Pasarela de las estaciones APRS al bus NMEA 2000 del barco (XIAO ESP32-S3) |
| [APRS-LoRa-Plus-OBD2](https://github.com/EA7JRS/APRS-LoRa-Plus-OBD2) | Pasarela OBD-II → NMEA 2000: datos de motor del coche como indicadores en el plotter APRS LoRa+ y Garmin (XIAO ESP32-S3) |
| [**SAT-APRS+**](https://github.com/EA7JRS/sat-aprs) | Estación de alertas de emergencia por APRS en PC Debian (NUC): fuentes oficiales y de RF → APRS, consola web y salida NMEA 2000 |

El transponder AIS **MAPRS** (LilyGO T3, 433 MHz) es una variante del propio tracker; se instala desde el grupo «Náutica» del instalador web.

## Novedades respecto a la base

| Área | Qué aporta |
|---|---|
| **FSK desde el equipo, 432,500 R1, WSPR y CW** *(5.5.15)* | Selección de la velocidad APRS FSK (9600 G3RUH / 4800 compatible con la DM-32) **desde la pantalla del equipo** (tecla *FSK rate* en el modo APRS FSK), no sólo por la WebUI. **432,500 MHz** como frecuencia APRS FSK de IARU R1, verificada contra el plan de bandas oficial (432,500 «New APRS frequency», balizas exclusivas 432,400–432,490). WSPR usa la calibración del oscilador (ppm) de serie, como el resto de modos. Escucha de CW lenta más robusta (12 WPM a 5 dB: de 124 a 32 errores). Sin probar en placa. Ver [notas](docs/releases/RELEASE_5.5.15.md). |
| **Reglas comunes y ancho FSK** *(5.5.16)* | El indicativo y la ruta se comprueban con las reglas de `aprs-core`, las mismas del iGate, la DM-32 y la RT-880G (N0CALL cuenta como de fábrica; la ruta avisa de TCPIP, alias obsoletos y más). Al elegir la velocidad APRS FSK el perfil toma también su ancho de recepción (39 kHz a 9600, 14,6 kHz a 4800). Sin probar en placa. Ver [notas](docs/releases/RELEASE_5.5.16.md). |
| **Arreglo del FSK e IL2P al máximo** *(5.5.13)* | Arregla el selector de velocidad FSK de la 5.5.12, que dejaba el modo APRS FSK sin arrancar en las placas LoRa: una configuración ya guardada vuelve a valer al actualizar, y las placas LoRa pueden usar 4800 baudios además de 9600. IL2P se emite con la corrección de errores al máximo, como Dire Wolf de fábrica, y lo leen todos los equipos sin actualizar. Se leen las posiciones con el hemisferio en minúsculas y el GPS en crudo con velocidad, rumbo y altitud. Notas en `docs/releases/RELEASE_5.5.13.md`. |
| **Telegrafía mejorada** *(5.5.14)* | CW (A1A) con emisión más limpia (rampa de 3,4 ms, oscilador encendido entre elementos), recepción más robusta (detector con promedio y decodificador que acierta desde la primera letra), el mismo manipulador yámbico que la DM-32 y la RT-880G con peso y espaciado automático, y búsqueda de estaciones a ±6 kHz en las placas LoRa. Sin probar en placa. Ver [notas](docs/releases/RELEASE_5.5.14.md). |
| **Núcleo APRS común y T-TWR** *(5.5.12)* | Las tramas recibidas se leen con `aprs-core`, el mismo lector que el DM-32, comprobado con los vectores APRS comunes: mensajes con llaves, con «ack» al principio o con acuse incluido, repetidos por remitente, número y texto, meteorología y comentario limpios. SmartBeaconing con el giro en mph, PHGR con su barra y localizador exacto. En la T-TWR Plus, APRS FSK 4800 y filtro de CW con ZIN. WebUI con presets de frecuencia por región. Notas en `docs/releases/RELEASE_5.5.12.md`. |
| **Auditoría APRS y arreglos** *(5.5.11)* | Revisión del tracker frente a la especificación APRS (`docs/APRS_AUDIT.md`) y siete correcciones: PHG tras una posición sin comprimir y con la altura sobre el terreno, digipeater solo en el primer salto sin usar, duplicados a 30 s, boletines y grupos en pantalla, mensajes de 67 caracteres y «pong» opcional. Además: presión sin GPS, arranque de la T-Beam S3 Supreme y ELF en las releases. |
| **WebUI nueva** *(5.5.10)* | Página de configuración rehecha con el estilo de la del iGate: una sola página, español / inglés, temas, secciones por tarea, guía de pines, iconos APRS a color y *Comprobar* antes de guardar. Unos 85 kB menos de flash en la Supreme. Intervalo de baliza fija por perfil (mínimo 20 min), estado Mic-E por perfil y extensión PHG / PHGR / DFS. Sin probar en placa. |
| **Bluetooth arreglado (de nuevo)** *(5.5.9)* | Vuelta de NimBLE-Arduino a la 2.5.2: la 2.6.0 (desde la 5.5.5) dejaba el tracker sin anunciarse por Bluetooth, no aparecía en el móvil ni en la app. Flashear por USB. |
| **Versión en el estado APRS** *(5.5.8)* | El tracker anuncia «APRS LoRa+ \<versión\>» en el estado (con el campo Status vacío), re-anunciado cada 6 h, para ver en aprs.fi el firmware instalado. |
| **Bluetooth arreglado** *(5.5.7)* | Vuelta a espressif32 8.0.0: la 9.0.0 (Arduino core 4.0) dejaba el tracker sin Bluetooth. Se conservan el tema automático de la WebUI y el iGate APRS LoRa+ (`APLJRG`). |
| **Librerías al día y TCXO** *(5.5.5)* | Adafruit GFX 2.0.0 y Adafruit SSD1306 2.5.18; la tensión del TCXO de cada placa va en la configuración de RadioLib 8. (NimBLE-Arduino se subió a la 2.6.0 aquí, pero se revirtió a la 2.5.2 en la 5.5.9 por el Bluetooth.) |
| **Emergencias Mic-E y digipeater** *(5.5.4)* | El estado Mic-E se lee del destino según la norma: una emergencia con ambigüedad de posición ya se detecta. El digipeater no repite lo que ya lleva su indicativo en la ruta. |
| **Páginas para APRS LoRa+ Display** *(5.5.3)* | Orden BLE `view` (`caps.view`): las pantallas Waveshare pequeñas dibujan ellas las páginas del tracker con sus datos (brújula, altímetro, pronóstico, rotor, monitor de grupo **GM** con la orden `goto`…). |
| **Telemetría de satélites: tramas enteras** *(5.5.3)* | Orden `satfr`: las 12 últimas tramas recibidas en el modo SAT, en bruto (AX.25 o LoRa, hasta 330 B), para que la Display y la app decodifiquen la telemetría. |
| **T-TWR: satélites de 9600 y la ISS en 437,825** *(5.5.3)* | En el modo SAT, los satélites FSK / GMSK de 9600 baudios de la banda del módulo con el demodulador G3RUH del SA868 (CroCube, GRBBeta, KOSTKA, LASARsat, Marina, KNACKSAT-2), y el APRS actual de la ISS (437,825 MHz) en el archivo de satélites. |
| **Batería** *(5.5.3)* | Eco de pantalla y de GPS de serie, *modem sleep* de la WiFi con los servidores TCP y NTP cada 6 h. |
| **SSDV: descarga de la imagen recibida a la app** *(5.5.1)* | Orden BLE nueva `ssdvrx`: el tracker guarda la última imagen SSDV recibida completa y la sirve por BLE a trozos (base64) para que la app Android la **vea, guarde y comparta**. El envío de SSDV desde la app (foto / galería / tarjeta QSL) y la recepción por el RTL-SDR del móvil ya iban con la 5.5.0. |
| **MUF medida por ionosonda en HF** *(5.5.1)* | La app Android baja la ionosonda GIRO más cercana (servicio KC2G) y manda al tracker la **foF2 y la MUF(3000) medidas** en la orden `spacewx` (`fo` / `mu`). Con menos de 2 h, **TELEMETRY > HF usa esa MUF real** en vez de la estimada; el nombre de la ionosonda no se guarda ni se muestra. |
| **Modos de funcionamiento** | Selector al arrancar: **APRS LoRa** mejorado, **APRS FSK 9600** (G3RUH, AX.25, FX.25, IL2P), **MORSE / CW**, **WSPR beacon**, **FT8 beacon**, **FT4 beacon**, **FST4W beacon** y **DAPNET pager** (receptor POCSAG, solo recepción). **LR-FHSS** (experimental; la recibe la app Android con un RTL-SDR) se activa desde la WebUI; viene apagado. |
| **Interfaz** | 11 pantallas APRS navegables con un botón (principal, última estación, mensajes, GPS, telemetría, brújula, altímetro, reloj, SOS…), pantalla de bienvenida APRS LoRa+, alarmas y baliza SOS. |
| **Mensajería** | Lectura de mensajes recibidos y respuesta con mensajes rápidos predefinidos, sin teclado. |
| **Calibración** | Corrección global del oscilador en ppm (tres decimales) para TX y RX, portadora de prueba CW para medir con un SDR y calibración WSPR por offset y por potencia. |
| **FSK** | Región/canal/frecuencia/potencia propios y filtro gaussiano GFSK/GMSK por perfil. |
| **GPS** | Constelaciones, SBAS, AssistNow y PPS; u-blox M10 y Quectel L76K (este último con 1–5 Hz). |
| **WebUI** | Reorganizada por secciones, con un grupo de ajustes por modo y cabecera «APRS LoRa+ / Tracker versión». |
| **KISS por WiFi** *(5.3.2, probado en placa)* | TNC KISS por TCP (8001) y UDP opcional para APRSDroid, Xastir o YAAC a través de tu WiFi o del punto de acceso del móvil. Interruptor en la WebUI. Solo APRS LoRa y APRS FSK en ESP32-S3 / C3. Ver el manual, apartado 32. |
| **CAT por WiFi y USB (Hamlib)** *(5.3.3, probado)* | Servidor NET rigctl (puerto 4532, `rigctl -m 2`) y el mismo protocolo por el puerto USB: frecuencia, modo, RSSI y potencia; PTT opcional = baliza APRS. Especificación pública y backend de Hamlib 4.7.2 en `docs/CAT_HAMLIB.md` y `tools/hamlib_backend`. Manual, apartado 33. |
| **Hardware externo en la T-Beam S3 Supreme** *(5.3.3, probado)* | Esquema y pines para LED rojo (Tx) y verde (Rx), flash de 1 W, buzzer KY-006, jacks del manipulador y del FH-2 y salida NMEA; la WebUI identifica cada pin y rellena los sugeridos. Ver `docs/HARDWARE_SUPREME_EXTRAS.md`. |
| **Modo SAT y rotor** *(5.3.5, probado)* | Satélites en 70 cm (y LoRa / TinyGS, Inmarsat): azimut, elevación, Doppler, recepción y emisión con precompensación. El rotor (rotctld, GS-232, BLE) sigue un satélite, la última estación APRS oída o la última baliza CW con locator. Ver `docs/SAT_MODE.md`. |
| **LilyGO T-TWR Plus** *(5.4.0, probado)* | Radio FM SA868: APRS AFSK 1200, M17, FM de voz con memorias y tonos, DAPNET, CW, satélites con el VFO siguiendo el Doppler, receptor AIS; emisión limitada a las bandas de aficionado de la región IARU (GPS). Ver `docs/T_TWR.md`. |
| **Satélites por grupos, AIS y tiempo de internet** *(5.4.0, probado)* | Archivo de satélites con todas las bandas, grupos de CelesTrak y favoritos; receptor AIS (T-TWR, módulo UART o RTL-SDR de la app) con alarma de colisión; tiempo y calidad del aire de internet desde la app para TELEMETRY y el QNH del altímetro; radio comercial por I2C con RDS. |
| **Alertas de emergencia y luces para la app** *(5.4.1, probado)* | Eventos BLE `rf`, `led` y `eai` y órdenes `alarm` / `eai`: luces TX / RX / MSG / EMG en la app y ventanas de emergencia (baliza o mensaje APRS, socorro y colisión AIS, EAI propia, hombre caído). Nombres Bluetooth / WiFi **APRSLoRa+tracker**, tema y tiempo de internet en la WebUI, motivo del último reinicio. |
| **Menos flash** *(5.3.5, en uso en la T-Beam Supreme)* | Configuración por tabla y WebUI más ligera: la T-Beam Supreme baja del 91,1 % al 85,2 % de su partición. La actualización por internet pasa a la app Android. |
| **Región IARU automática** *(5.3.4, probado)* | Deduce la región IARU 1/2/3 del GPS y ajusta canal y frecuencia de los perfiles (LoRa, FSK, FT8/FT4/FST4W, CW), al arrancar, bajo petición o en marcha, con confirmación en pantalla o directa. Manual, apartado 20. |
| **Presets de frecuencia por modo** *(5.5.0)* | En la WebUI, cada frecuencia de modo ofrece un desplegable con el **canal del plan de bandas** de la región (FT8 432.174, WSPR 432.3015, DAPNET 439.9875/144.8625, M17 433.475/144.875; LoRa/FSK/CW/APRS ya lo tenían) y **avisa** si la frecuencia cae en un segmento de **balizas** (432.4–432.5 R1, 432.3–432.4 R2: no emitir), de **satélite** (435–438) o **fuera de banda**. Los modos sin canal fijo (FT4, FST4W, SSDV, RTTY, LR-FHSS) quedan a mano con ese aviso. La app muestra el mismo aviso en su *Config check*. Valores verificados contra WSJT-X y el plan de 70 cm de la IARU R1. |
| **Control por BLE con PIN** *(5.3.4, probado en la T-Beam Supreme con la app)* | Segundo servicio BLE para la app de Android (estado, sensores, GNSS, DAPNET, NMEA, modo y perfil, manipulador remoto, firmware por BLE) con emparejamiento por PIN. Ver `docs/BLE_CONTROL.md`. |
| **CW por RF: S-meter y squelch** *(5.3.4, probado)* | La escucha CW muestra S-meter, dBm y SNR y tiene squelch ajustable desde el tracker y la WebUI; el zumbador suena con macros, manipulador y entrenador. |
| **Instalar y actualizar** *(5.3.1, instalador web probado)* | Instalador web por USB que reconoce la placa y la versión instalada, actualización desde la WebUI (archivo) y desde la app Android (internet del móvil, por Bluetooth) en placas con dos copias de firmware. Ver el manual, apartado 30. |
| **Pantallas, avisos oficiales y MAPRS** *(5.4.4–5.4.6, probado)* | Pantallas a color a todo el ancho (Heltec Wireless Tracker, T-Deck) y OLED más aprovechadas; CLOCK > SUN / MOON; avisos oficiales (AEMET, MeteoAlarm, NWS, tsunamis, terremotos, tiempo espacial) que manda la app, con ventana emergente; transponder AIS **MAPRS** (LilyGO T3, 433 MHz) con su WebUI propia; barco propio como `!AIVDO` y distintivo marítimo comprobado (MarineTraffic o MARS de la UIT). |
| **Tiempo espacial, HF y SUN / MOON** *(5.4.7, probado en la T-Beam Supreme)* | SPACE WX con SSN, viento solar en tiempo real y el código de colores de NOAA; vista HF con MUF, FOT, LUF y el estado de las bandas (fórmulas de sat-aprs, rayos X solo de día como el D-RAP de SWPC); SUN y MOON con datos de este instante y seguimiento con el rotor desde su submenú; pronóstico con el tiempo de internet; terremotos de ShakeNet; identificador APRS oficial `APLJRT`. |
| **Rebote lunar y comprobación** *(5.4.8, probado)* | CLOCK > EME (pérdida, eco y Doppler del rebote lunar; distancia, irradiancia y UV del Sol); botón que enciende la pantalla al instante con el modo ECO; WebUI > Config check; `/api/status` para S.A.T.-APRS+ |
| **Estado propio y modo por USB** *(5.4.9, arranque y emisión probados en la T-Beam v1.2)* | Con el campo Status vacío se manda una vez «APRS LoRa+ <versión>», que sustituye en aprs.fi el estado que dejó otro firmware; `MODE LORA` / `MODE FSK` por el puerto serie fijan el modo de arranque; SmartBeacon «APRS standard»; registro sin avisos de GPIO en las T-Beam v0.7 / v1.x. |
| **SSDV, RTTY, POCSAG y RadioLib 8** *(5.5.0)* | Migración a RadioLib 8.0.0; modos nuevos: **SSDV** (imágenes JPEG por LoRa o FSK, origen patrón / URL / subida por BLE / cámara OV2640), **RTTY** (baliza UKHAS o texto) y **POCSAG** (aviso a un RIC); WebUI accesible desde la **red local** (`wifiAP.webMode`, mDNS); CW mejorado (decodificador adaptativo, macros `{RST}`/`{CNT}`/`{GRID}`, trainer Koch). Se configuran desde la **WebUI** (SSDV y RTTY en *SELECT MODE*; M17 y FT8/FT4/FST4W ya estaban) y también desde la app por BLE. La **WiFi de casa** pasa al grupo **Connectivity**. La WebUI solo ofrece el **enlace que admite el chip**: en ESP32‑S3/C3 solo **BLE** (sin Bluetooth clásico/SPP), y BLE y WiFi pueden usarse a la vez. |
| **Balizas mejoradas** *(5.5.3, comprobado en PC; sin probar en el aire)* | **LR-FHSS**: secuencia de saltos por indicativo, 1 a 4 copias de la cabecera y potencia escalonada (`setLrFhssConfig()` de RadioLib 8.0). **WSPR**: mensajes tipo 2 y 3 (indicativos compuestos como `EA8/EA7JRS` o `EA7JRS/P`, y locator de 6 caracteres). **CW**: rayas de potencia escalonada tras el texto de la baliza, como las del IBP. **FT8 / FT4**: el «CQ» de un indicativo no estándar sale legible, como en WSJT-X. Opciones apagadas de serie. |
| **Modos mínimos en placas de hasta 4 MB** *(5.5.0)* | Las placas de **4 MB o menos** (todas las ESP32 clásicas, las ESP32-C3 y la S3 de 4 MB) se quedan solo con **APRS LoRa, APRS FSK y CW**: se dejan fuera SSDV, RTTY, POCSAG/DAPNET, WSPR/FT8/FT4/FST4W, LR-FHSS y SAT, para liberar flash y evitar los buffers de RAM (SSDV, tablas de SAT) que en un ESP32 sin PSRAM comprometen la memoria. Las placas de **más de 4 MB** (8/16 MB: Supreme, T-TWR, T-Deck, Heltec V3, ESP32-S3 DIY…) conservan **todos** los modos. |
| **Suelo anti‑inundación de balizas** *(5.5.0)* | *Minimum beacon interval (anti‑flood)* en *Beaconing*: ninguna baliza de posición automática sale antes de *N* s (30 por defecto, 0 = sin suelo) desde la anterior, **por encima** del perfil SmartBeacon, la tasa fija y el *corner‑pegging*. Garantiza que el tracker no sature APRS por RF ni por internet con balizas seguidas; una **emergencia (SOS) no se retiene**. |
| **Sincronía LED/buzzer y flash Yaesu** *(5.5.0)* | Las notificaciones encienden su LED con cada nota del pitido (mensaje → LED de mensaje, baliza Tx → LED rojo, estación oída → LED verde). El **flash de emergencia estilo Yaesu** parpadea de forma sostenida (200 ms/s, hasta 5 min) mientras dura cualquier emergencia (SOS/EMERGENCY/MAYDAY/Mic‑E recibido o SOS propio), **con o sin zumbador**; `Flash on emergency` **activado de serie**. En CW/Morse, portadora, LED y sidetone ya iban sincronizados. |
| **Fórmulas comunes** | Sol con precisión de almanaque, salida y puesta exactas (menos de un segundo), luna, punto de rocío y Beaufort: las mismas fórmulas que el plotter, la app, el rotor y la pantalla (`lib/aprs_formulas`). |
| **Identificación de equipos** | Lista oficial aprs-deviceid (tocalls y sufijos Mic-E). |

Detalle completo en [`CHANGELOG.md`](CHANGELOG.md) y en las notas de cada versión ([`docs/releases/`](docs/releases)).

## Pantallas

Ejemplos de las páginas del tracker. Capturas de pantallas con datos de ejemplo.

**Pantallas a color** (Heltec Wireless Tracker, T-Deck y demás TFT)

| | | |
|:-:|:-:|:-:|
| ![MAIN](docs/img/screens/tft_main.png) | ![GPS](docs/img/screens/tft_gps.png) | ![COMPASS hacia una estación](docs/img/screens/tft_compass.png) |
| <sub>MAIN</sub> | <sub>GPS</sub> | <sub>COMPASS hacia una estación</sub> |
| ![ALTIMETER con perfil](docs/img/screens/tft_altimeter.png) | ![MESSAGES](docs/img/screens/tft_messages.png) | ![Mensaje abierto](docs/img/screens/tft_message_detail.png) |
| <sub>ALTIMETER con perfil</sub> | <sub>MESSAGES</sub> | <sub>Mensaje abierto</sub> |
| ![LAST APRS](docs/img/screens/tft_last_aprs.png) | ![LAST APRS: posición y ruta](docs/img/screens/tft_last_aprs_pos.png) | ![STATIONS](docs/img/screens/tft_stations.png) |
| <sub>LAST APRS</sub> | <sub>LAST APRS: posición y ruta</sub> | <sub>STATIONS</sub> |
| ![STATIONS con una estación elegida](docs/img/screens/tft_stations_sel.png) | ![LORA](docs/img/screens/tft_lora.png) | ![TELEMETRY](docs/img/screens/tft_telemetry.png) |
| <sub>STATIONS con una estación elegida</sub> | <sub>LORA</sub> | <sub>TELEMETRY</sub> |
| ![TELEMETRY > NET](docs/img/screens/tft_telemetry_net.png) | ![SPACE WX](docs/img/screens/tft_spacewx.png) | ![HF: MUF, FOT, LUF y bandas](docs/img/screens/tft_hf.png) |
| <sub>TELEMETRY > NET</sub> | <sub>SPACE WX</sub> | <sub>HF: MUF, FOT, LUF y bandas</sub> |
| ![CLOCK con el Sol](docs/img/screens/tft_clock.png) | ![CLOCK con la Luna](docs/img/screens/tft_clock_moon.png) | ![CLOCK > SUN](docs/img/screens/tft_sun.png) |
| <sub>CLOCK con el Sol</sub> | <sub>CLOCK con la Luna</sub> | <sub>CLOCK > SUN</sub> |
| ![CLOCK > MOON](docs/img/screens/tft_moon.png) | ![CLOCK > EME](docs/img/screens/tft_eme.png) | ![Menú de una página](docs/img/screens/tft_menu_sun.png) |
| <sub>CLOCK > MOON</sub> | <sub>CLOCK > EME</sub> | <sub>Menú de una página</sub> |
| ![MORSE](docs/img/screens/tft_morse.png) | ![MORSE: escucha CW](docs/img/screens/tft_morse_rx.png) | ![WSPR beacon](docs/img/screens/tft_wspr.png) |
| <sub>MORSE</sub> | <sub>MORSE: escucha CW</sub> | <sub>WSPR beacon</sub> |
| ![WSPR emitiendo](docs/img/screens/tft_wspr_tx.png) | ![Cuenta atrás del SOS](docs/img/screens/tft_sos.png) |
| <sub>WSPR emitiendo</sub> | <sub>Cuenta atrás del SOS</sub> |

**Pantallas OLED de 128×64** (T-Beam, T-Beam Supreme, Heltec V3, TTGO LoRa32...)

<details>
<summary>Ver las mismas páginas en OLED</summary>

| | | |
|:-:|:-:|:-:|
| ![MAIN](docs/img/screens/oled_main.png) | ![GPS](docs/img/screens/oled_gps.png) | ![COMPASS hacia una estación](docs/img/screens/oled_compass.png) |
| <sub>MAIN</sub> | <sub>GPS</sub> | <sub>COMPASS hacia una estación</sub> |
| ![ALTIMETER con perfil](docs/img/screens/oled_altimeter.png) | ![MESSAGES](docs/img/screens/oled_messages.png) | ![Mensaje abierto](docs/img/screens/oled_message_detail.png) |
| <sub>ALTIMETER con perfil</sub> | <sub>MESSAGES</sub> | <sub>Mensaje abierto</sub> |
| ![LAST APRS](docs/img/screens/oled_last_aprs.png) | ![LAST APRS: posición y ruta](docs/img/screens/oled_last_aprs_pos.png) | ![STATIONS](docs/img/screens/oled_stations.png) |
| <sub>LAST APRS</sub> | <sub>LAST APRS: posición y ruta</sub> | <sub>STATIONS</sub> |
| ![STATIONS con una estación elegida](docs/img/screens/oled_stations_sel.png) | ![LORA](docs/img/screens/oled_lora.png) | ![TELEMETRY](docs/img/screens/oled_telemetry.png) |
| <sub>STATIONS con una estación elegida</sub> | <sub>LORA</sub> | <sub>TELEMETRY</sub> |
| ![TELEMETRY > NET](docs/img/screens/oled_telemetry_net.png) | ![SPACE WX](docs/img/screens/oled_spacewx.png) | ![HF: MUF, FOT, LUF y bandas](docs/img/screens/oled_hf.png) |
| <sub>TELEMETRY > NET</sub> | <sub>SPACE WX</sub> | <sub>HF: MUF, FOT, LUF y bandas</sub> |
| ![CLOCK con el Sol](docs/img/screens/oled_clock.png) | ![CLOCK con la Luna](docs/img/screens/oled_clock_moon.png) | ![CLOCK > SUN](docs/img/screens/oled_sun.png) |
| <sub>CLOCK con el Sol</sub> | <sub>CLOCK con la Luna</sub> | <sub>CLOCK > SUN</sub> |
| ![CLOCK > MOON](docs/img/screens/oled_moon.png) | ![CLOCK > EME](docs/img/screens/oled_eme.png) | ![Menú de una página](docs/img/screens/oled_menu_sun.png) |
| <sub>CLOCK > MOON</sub> | <sub>CLOCK > EME</sub> | <sub>Menú de una página</sub> |
| ![MORSE](docs/img/screens/oled_morse.png) | ![MORSE: escucha CW](docs/img/screens/oled_morse_rx.png) | ![WSPR beacon](docs/img/screens/oled_wspr.png) |
| <sub>MORSE</sub> | <sub>MORSE: escucha CW</sub> | <sub>WSPR beacon</sub> |
| ![WSPR emitiendo](docs/img/screens/oled_wspr_tx.png) | ![Cuenta atrás del SOS](docs/img/screens/oled_sos.png) |
| <sub>WSPR emitiendo</sub> | <sub>Cuenta atrás del SOS</sub> |

</details>

Las capturas se rehacen con `tools/pages_sim/build.sh`, que dibuja las páginas en el PC con el código del firmware.

## Documentación

| Documento | Contenido |
|---|---|
| [`docs/GUIA_RAPIDA.md`](docs/GUIA_RAPIDA.md) / [`docs/QUICK_GUIDE_EN.md`](docs/QUICK_GUIDE_EN.md) | Guía rápida (ES / EN) |
| [`docs/MANUAL_USUARIO.md`](docs/MANUAL_USUARIO.md) / [`docs/USER_MANUAL_EN.md`](docs/USER_MANUAL_EN.md) | Manual de usuario (ES / EN), también en PDF |
| [`docs/MODOS.md`](docs/MODOS.md) | Modos de funcionamiento, selector de arranque, **qué decodifica cada chip** y resumen de alcance |
| [`docs/ESTUDIO_COBERTURA.md`](docs/ESTUDIO_COBERTURA.md) | Estudio de cobertura y alcance por modo (sensibilidad, km por escenario y potencia) |
| [`docs/CW_MORSE.md`](docs/CW_MORSE.md), [`docs/FSK_G3RUH.md`](docs/FSK_G3RUH.md), [`docs/WSPR.md`](docs/WSPR.md), [`docs/WSPR_CALIBRACION.md`](docs/WSPR_CALIBRACION.md) | Modos CW, FSK y WSPR; calibración de frecuencia |
| [`docs/LRFHSS_BALIZA.md`](docs/LRFHSS_BALIZA.md) | Baliza LR-FHSS (apagada de serie; secuencia de saltos por indicativo, cabeceras y potencia escalonada; recepción con la app Android) |
| [`docs/CUMPLIMIENTO.md`](docs/CUMPLIMIENTO.md) · [EN](docs/COMPLIANCE_EN.md) | Radio y normas: qué aplica con licencia y sin ella (ETSI EN 301 783 y EN 300 220-2), límites y cómo comprobar la emisión |
| [`docs/SAT_MODE.md`](docs/SAT_MODE.md), [`docs/AIS.md`](docs/AIS.md), [`docs/T_TWR.md`](docs/T_TWR.md), [`docs/BROADCAST_RADIO.md`](docs/BROADCAST_RADIO.md), [`docs/CAT_HAMLIB.md`](docs/CAT_HAMLIB.md) | Modo SAT, receptor AIS, LilyGO T-TWR Plus, radio comercial, CAT por WiFi |
| [`docs/BLE_CONTROL.md`](docs/BLE_CONTROL.md), [`docs/APP_COVERAGE.md`](docs/APP_COVERAGE.md) | Protocolo de control por BLE y qué controla la app Android |
| [`docs/HARDWARE_SUPREME_EXTRAS.md`](docs/HARDWARE_SUPREME_EXTRAS.md), [`docs/HELTEC_WIRELESS_TRACKER.md`](docs/HELTEC_WIRELESS_TRACKER.md), [`docs/WEB_INSTALLER.md`](docs/WEB_INSTALLER.md) | Accesorios de la Supreme y de la Heltec Wireless Tracker; instalador web |
| [`docs/APRS_PANTALLAS_TRACKER.md`](docs/APRS_PANTALLAS_TRACKER.md) | Notas técnicas de las pantallas y estado de pruebas |
| [`docs/MEJORAS.md`](docs/MEJORAS.md) / [`docs/IMPROVEMENTS_EN.md`](docs/IMPROVEMENTS_EN.md) | Mejoras de APRS LoRa+ sobre el firmware base, por temas (ES / EN) |
| [`docs/BASE_README_CA2RXU.md`](docs/BASE_README_CA2RXU.md) | README original de la base (por atribución) |

## Placas

El proyecto conserva todas las placas de la base (T-Beam v0.7 / v1.x / S3 Supreme / 1W, Heltec V2 / V3 / Wireless Tracker / Wireless Stick Lite V3, TTGO LoRa32, T-Deck, T3S3, LightTracker Plus, MeshCom, DIY con SX127x / E22 / E220, ESP32-C3, etc.). La lista completa está en [`platformio.ini`](platformio.ini) y en la carpeta [`variants/`](variants).

No todos los modos están disponibles en todos los chips. La columna **Función** indica si el tracker además de emitir **decodifica** ese modo (RX): *solo TX* = lo emite pero no lo recibe (su recepción la hace la **app Android** con librerías nativas, o un **RTL-SDR**).

| Modo | Función | SX1262 / SX1268 | SX1276 / SX1278 | LLCC68 | SA868 (T-TWR Plus) |
|---|:-:|:-:|:-:|:-:|:-:|
| APRS LoRa | TX + RX | ✅ | ✅ | ✅ | ❌ |
| APRS AFSK 1200 | TX + RX | ❌ | ❌ | ❌ | ✅ |
| APRS FSK 9600 (G3RUH; FX.25, IL2P) | TX + RX | ✅ | ✅ | ❌ | ✅ |
| CW / Morse | TX + RX | ✅ | ❌ | ❌ | ✅ |
| DAPNET (POCSAG) | **solo RX** | ✅ | ❌ | ❌ | ✅ |
| SSDV (imágenes) | TX + RX | ✅ | ❌ | ❌ | ❌ |
| M17 | TX + RX | ❌ | ❌ | ❌ | ✅ |
| FM de voz | TX + RX (analógico) | ❌ | ❌ | ❌ | ✅ |
| Receptor AIS | **solo RX** | ❌ | ❌ | ❌ | ✅ |
| WSPR / FT8 / FT4 / FST4W | **solo TX** | ✅ | ❌ | ❌ | ❌ |
| RTTY | **solo TX** | ✅ | ❌ | ❌ | ❌ |
| LR-FHSS (baliza, apagada de serie) | **solo TX** | ✅ | ❌ | ❌ | ❌ |

El SA868 es un transceptor FM de VHF o UHF (según el módulo); el receptor AIS solo con el de VHF. El **SX1262/68** solo tiene dos demoduladores por hardware (**LoRa** y **(G)FSK**): todo lo que decodifica va montado sobre uno de esos dos (G3RUH, POCSAG, la envolvente de CW y el troceo de SSDV los hace el software del firmware). **LR-FHSS** el chip solo lo emite, no lo recibe; **WSPR/FT8/FT4/FST4W** y **RTTY** no se decodifican en el ESP32. Detalle en [`docs/MODOS.md`](docs/MODOS.md) y alcance por modo en [`docs/ESTUDIO_COBERTURA.md`](docs/ESTUDIO_COBERTURA.md).

> **Modos mínimos en placas de hasta 4 MB.** La tabla anterior es por chip de radio; además hay un límite por **tamaño de flash**. En placas de **4 MB o menos** (todas las ESP32 clásicas, las ESP32-C3 y la S3 de 4 MB) solo quedan **APRS LoRa, APRS FSK y CW**; SSDV, RTTY, POCSAG/DAPNET, WSPR/FT8/FT4/FST4W, LR-FHSS y SAT se compilan fuera. Las placas de **más de 4 MB** (8/16 MB) conservan todos los modos que su radio soporte.

**LilyGO T-TWR Plus** (`lilygo_t_twr_plus`, Rev2.0 y Rev2.1, probada): no lleva LoRa sino un transceptor FM SA868; hace **APRS analógico AFSK 1200** en VHF (144,800 MHz) con el módem en el ESP32-S3. Ver [`docs/T_TWR.md`](docs/T_TWR.md).

Las placas sin botón (ESP32-C3 SuperMini DIY, Heltec HT-CT62) no tienen selector de arranque y las placas TNC sin pantalla no muestran páginas. Ver el capítulo «Compatibilidad por placa» del manual.

## Compilar

Requiere [PlatformIO](https://platformio.org/) (Arduino-ESP32 4.x, plataforma `espressif32 @ 9.0.0`).

```bash
git clone https://github.com/EA7JRS/APRS-LoRa-Plus.git && cd APRS-LoRa-Plus
pio run -e ttgo_t_beam_s3_SUPREME_v3            # firmware (cambia el entorno por tu placa)
pio run -e ttgo_t_beam_s3_SUPREME_v3 -t upload  # grabar firmware
pio run -e ttgo_t_beam_s3_SUPREME_v3 -t uploadfs   # grabar el sistema de archivos (configuración)
```

La WebUI (`data_embed/`) se comprime automáticamente en cada compilación (`tools/compress.py`), por lo que los `.gz` no se guardan en el repositorio. Para ver los entornos disponibles: `pio project config | grep "^\[env:"`.

El código se compila con `-Werror -Wall`. Los avisos `#warning`, de `switch` con caída intencionada y de truncado de texto en `snprintf` (muy habituales al recortar texto para una pantalla de 21 caracteres) se muestran pero no detienen la compilación; cualquier otro aviso sí.

### Pruebas en PC

La carpeta [`tools/`](tools) incluye pruebas que se ejecutan en el ordenador sin placa (decodificador POCSAG, tonos WSPR, LR-FHSS, campanas, CASIC). Cada archivo indica en su cabecera cómo compilarlo. Por ejemplo:

```bash
g++ -std=c++17 -Wall -Iinclude tools/test_pocsag.cpp -o /tmp/test_pocsag && /tmp/test_pocsag
```

## Estado de las pruebas

El proyecto está en desarrollo activo. Se compila y se prueba en las placas del autor (por ejemplo T-Beam S3 Supreme); **muchas funciones nuevas no se han verificado en todas las placas** y algunas (por ejemplo DAPNET en el aire) están pendientes de confirmación en campo. Los documentos indican qué está probado y qué no. Si lo pruebas en otra placa, abre un [issue](https://github.com/EA7JRS/APRS-LoRa-Plus/issues/new/choose) con el entorno de PlatformIO, el modo y el resultado.

## Créditos y licencia

APRS LoRa+ (Manuel EA7JRS) se basa en **CA2RXU LoRa APRS Tracker** (Ricardo Guzman, CA2RXU), que a su vez se basa en el trabajo de OE5BPA, DL9SAU, DC2MH y ON4AA, además de numerosos colaboradores. Ver [`CREDITS.md`](CREDITS.md).

Licencia **GNU GPL v3** ([`LICENSE`](LICENSE)). Los archivos modificados de la base conservan su aviso de copyright original; el código nuevo lleva «Copyright (C) 2026 Manuel - EA7JRS».

73 de EA7JRS.
