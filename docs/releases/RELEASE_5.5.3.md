# APRS LoRa+ tracker 5.5.3

Versión del tracker alineada con la app Android 5.5.3 y con APRS LoRa+ Display 5.5.3 (la 5.5.2 del tracker no se publicó).
Casi todo lo nuevo sirve a la **pantalla del tracker** de APRS LoRa+ Display (las pantallas Waveshare pequeñas dibujan las
páginas del tracker con sus datos) y a la **telemetría de los satélites**.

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

Sin probar en las placas: el modo SAT a 9600 de la T-TWR (cambio de demodulador en marcha, audio plano con NiceRF y OpenRTX).
