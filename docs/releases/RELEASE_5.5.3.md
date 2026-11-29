# APRS LoRa+ tracker 5.5.3

Versión del tracker alineada con la app Android 5.5.3 y con APRS LoRa+ Display 5.5.3 (la 5.5.2 del tracker no se publicó).
Casi todo lo nuevo sirve a la **pantalla del tracker** de APRS LoRa+ Display (las pantallas Waveshare pequeñas dibujan las
páginas del tracker con sus datos) y a la **telemetría de los satélites**; además, mejoras en las **balizas** (LR-FHSS, WSPR,
CW y FT8 / FT4).

## Datos de las páginas para APRS LoRa+ Display

- Orden nueva **`view`** y suscripción **`sub view`** (`caps.view` = 1; `docs/BLE_CONTROL.md`, «Datos de las páginas»): lo que
  necesita una pantalla externa para dibujar ella las páginas del tracker y que no salía en otros eventos: baliza, última
  estación, zona horaria, rumbo fundido y destino de la brújula, altímetro y su perfil, pronóstico y el rotor (estado,
  fuente, objetivo y posición). Sin la hora del tracker salvo que sea buena (GPS / NTP): la pantalla lleva su reloj.
- **Monitor de grupo (GM)**: `view` lleva la vigilancia de grupo (miembros, estado, cuándo se oyeron, posición, límites) y la
  orden nueva **`goto`** hace GO TO a una estación oída desde fuera.

## Satélites: tramas enteras para decodificar la telemetría

- Orden y evento **`satfr`** (campo `fs` del evento `satrx`, `caps.satfr`): el tracker guarda las **12 últimas tramas**
  recibidas del satélite en bruto (AX.25 de FSK / G3RUH, de AFSK en la T-TWR, o el paquete LoRa; hasta 330 B) con hora,
  nivel, frecuencia y NORAD, para que la Display y la app decodifiquen la telemetría. Antes solo llegaba una línea de texto
  de 100 caracteres, cortada en las tramas binarias. Sin decodificadores en el tracker. No transmite.

## T-TWR: satélites de datos a 9600

- En el modo SAT, los transmisores **FSK / GFSK / GMSK de 9600 baudios** (AX.25 G3RUH) de la banda del módulo se escuchan con el
  **demodulador G3RUH del SA868** y audio plano (sin filtros ni pre / desénfasis, canal de 25 kHz, silenciador abierto), sin
  reiniciar (`SA868::satFlat`); al parar vuelve al AFSK 1200 y al audio de voz. Con el módulo de **70 cm**: CroCube, GRBBeta,
  KOSTKA, LASARsat, Marina…; con el de **2 m**: el APRS a 9600 de KNACKSAT-2. Solo recepción; otras velocidades no.
- Las **tramas enteras** (`satfr`) también en la T-TWR, de AFSK y de 9600, aunque no sean APRS.

## Datos de satélites (`sats.txt`, `sats_all.txt`)

- El **APRS de la ISS en 437,825 MHz** (RS0ISS, paquete FM a 1200 bps; estado de ARISS del 24-11-2026) y el digipetidor de
  **IO-86** en 145,825 MHz entran aunque SatNOGS no los tenga activos (`EXTRA_TX` de `tools/make_sat_data.py`). Con la T-TWR de
  70 cm se puede volver a usar el APRS de la ISS.
- **ARICA-2** e IO-86 pasan al grupo de aficionados (`EXTRA_GROUPS`; lista de satélites digipetidores de AMSAT del 19-11-2026).
- En cada satélite van primero los transmisores de aficionado con **datos en 2 m / 70 cm**, luego los de voz con subida y luego
  el resto: el tracker guarda 6 por satélite y antes se perdían el 437,825 y el repetidor de banda cruzada de la ISS.

## Batería

- Eco de pantalla (`display.ecoMode`) y eco de GPS (`gpsEcoMode`) **encendidos de serie** en la configuración nueva o de
  fábrica (en un tracker ya configurado se activan en la WebUI); *modem sleep* de la WiFi mientras están encendidos los
  servidores NMEA / KISS por TCP; NTP cada 6 h en vez de cada hora.

## Balizas

Todas las opciones nuevas vienen **apagadas de serie**, salvo las dos que se indican.

- **LR-FHSS: secuencia de saltos por indicativo** (`lrfhss.hopSeq`, −1 de serie; **cambia el comportamiento**). Antes salía
  siempre la secuencia de serie de RadioLib, la misma para todos, y dos balizas en la misma ranura se pisaban salto a salto.
  Ahora cada indicativo usa la suya (384 con la anchura de 39 kHz; 512 desde 335,94 kHz). El receptor la lee de la cabecera:
  la app no necesita cambios. Un valor de 0 a 511 la deja fija (314 = la de serie de RadioLib 8.0).
- **LR-FHSS: copias de la cabecera** (`lrfhss.hdrCount`, 1 a 4, 3 de serie) y **potencia escalonada** (`lrfhss.powerSteps`):
  balizas sucesivas a P, P − 10 y P − 20 dB según la hora UTC de la ranura, como las balizas del IBP; el mensaje anuncia la
  potencia real de cada una. La rejilla de 25,4 kHz con menos de 722,66 kHz ya no da un error en cada ranura: el modo y la
  WebUI lo avisan. Todo con `setLrFhssConfig()` de RadioLib 8.0. Guía: `docs/LRFHSS_BALIZA.md`.
- **WSPR: mensajes tipo 2 y 3.** *WSPR callsign* admite indicativos compuestos (`EA8/EA7JRS`, `EA7JRS/P`, `EA7JRS/7`), que
  salen como tipo 2 alternado con el tipo 3; *6-character locator* alterna el mensaje normal con un tipo 3 (hash de 15 bits
  del indicativo + locator de 6). La alternancia depende de la hora UTC; el locator fijo admite 4 o 6 caracteres.
  Comprobado símbolo a símbolo contra `wsprsim` de WSJT-X. Guía: `docs/WSPR.md`.
- **Baliza CW: rayas de potencia escalonada** (`cw.beaconDashes`; SX1262 / SX1268): tras el texto, 2 a 4 rayas de 1 s, cada
  una 10 dB por debajo de la anterior. Guía: `docs/CW_MORSE.md`.
- **FT8 / FT4: «CQ» legible con indicativos no estándar** (**cambia el comportamiento**). `CQ EG7XYZAB` (indicativo de
  evento, sin barra) salía como `CQ <...>`, que nadie puede leer; ahora sale como en WSJT-X (mensaje tipo 4, sin locator),
  como ya hacían los compuestos (`CQ EA8/EA7JRS`). Un texto que no es un mensaje FT8 ni cabe como texto libre (13
  caracteres) ya no se emite convertido en un mensaje sin sentido: el modo avisa «Msg not FT8».
- Pruebas de PC nuevas en la CI: `tools/test_lrfhss.cpp`, `tools/test_wspr.cpp`, `tools/ft/test_ft_msg.cpp` y las rayas en
  `tools/test_cw.cpp`.

Sin probar en las placas: el modo SAT a 9600 de la T-TWR (cambio de demodulador en marcha, audio plano con NiceRF y OpenRTX),
y **las mejoras de las balizas en el aire** (comprobadas en PC contra los codificadores de referencia y con el receptor de la
app): la baliza LR-FHSS con 4 cabeceras y más de 16 saltos, los mensajes WSPR tipo 2 y 3 y el cambio de potencia entre las
rayas de la baliza CW.
