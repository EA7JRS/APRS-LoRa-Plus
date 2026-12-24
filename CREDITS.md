# Créditos / Credits

**APRS LoRa+** — Manuel EA7JRS ([@EA7JRS](https://github.com/EA7JRS)), © 2026 Manuel - EA7JRS (código nuevo y ampliaciones). Repositorio: https://github.com/EA7JRS/APRS-LoRa-Plus

## Cadena de autoría

```
APRS LoRa+ (Manuel EA7JRS)
  └─ CA2RXU LoRa APRS Tracker/Station — Ricardo Guzman, CA2RXU
       ├─ OE5BPA  Peter — LoRa APRS Tracker original (https://github.com/lora-aprs/LoRa_APRS_Tracker)
       ├─ DL9SAU  Thomas — librería KISS <-> TNC2 (https://github.com/dl9sau/TTGO-T-Beam-LoRa-APRS)
       ├─ DC2MH   Manfred (Mane76) — varios indicativos y velocidad del procesador
       └─ ON4AA   Serge — codificación base91 (https://github.com/aprs434/lora.tracker)
```

Colaboraciones de placas y funciones citadas por la base: S54B (Tilen), OE1JLN (Julian), OE5HWN (Helmut, MeshCom), LA1HSA (Asbjørn), OE2JPO (Johannes, T-Beam S3 Supreme), F4HVV (Valentin), Béla Török, Mathias «mpbraendli», entre otros. El historial completo está en [`docs/BASE_README_CA2RXU.md`](docs/BASE_README_CA2RXU.md).

## Datos y componentes de terceros

- **Lista de equipos APRS**: [aprs-deviceid](https://aprsorg.github.io/aprs-deviceid-web/) (`tools/tocalls.yaml`).
- **Modelo magnético**: coeficientes WMM de NOAA / BGS (`tools/wmm_cof_to_header.py`).
- **Bibliotecas** (descargadas por PlatformIO, cada una con su licencia): RadioLib, TinyGPSPlus, ArduinoJson, NimBLE-Arduino, ESPAsyncWebServer/AsyncTCP, Adafruit (BusIO, Unified Sensor, BME280/BMP280/BME680), Time y APRSPacketLib.
- **WebUI**: Bootstrap (licencia MIT).
- **WSJT-X** (Joe Taylor K1JT y colaboradores; GPL-3.0): la matriz generadora del LDPC(240,74) de FST4W (`include/fst4w_table.h`, generada con `tools/gen_fst4w_table.py` a partir de `lib/fst4/ldpc_240_74_generator.f90` 3.3.0) y el formato de FST4W (CRC24, sincronismos, mapa Gray) se siguen de su código fuente.
- **ft8_lib** (Karlis Goba, YL3JG; licencia MIT): codificador de FT8/FT4 en `lib/ft8lib`, sin modificar (véase `lib/ft8lib/LICENSE`).
- **Dire Wolf** (John Langner WB2OSZ; GPL-2.0 o posterior): referencia de **FX.25** (`include/fx25.h`, `src/fx25.cpp`) e **IL2P** (`include/il2p.h`, `src/il2p.cpp`): etiquetas de correlación, parámetros Reed-Solomon, esquema del scrambler IL2P y disposición de bloques. Los codificadores están escritos para este proyecto y se verifican en PC (`tools/fx25`, `tools/il2p`) contra los ficheros y funciones de Dire Wolf. Especificaciones: FX.25 (Stuart Longland VK4MSL) e IL2P (Nino Carrillo KK4HEJ, tarpn.net).
- El localizador de `src/utils.cpp` fue de Mateusz Salwach (licencia MIT) hasta la 5.5.11; desde entonces es `include/locator.h`, escrito de nuevo.

## Licencia

GNU GPL v3 (ver `LICENSE`). Quien redistribuya o modifique este proyecto debe conservar los avisos de copyright de los autores anteriores y publicar los cambios bajo la misma licencia.
