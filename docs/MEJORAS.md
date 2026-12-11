<!--
Copyright (C) 2026 Manuel - EA7JRS
SPDX-License-Identifier: GPL-3.0-or-later
-->

# Mejoras de APRS LoRa+ respecto al firmware base

**APRS LoRa+** es una ampliación y mejora de los firmwares [LoRa APRS Tracker](https://github.com/richonguzman/LoRa_APRS_Tracker) e [iGate](https://github.com/richonguzman/LoRa_APRS_iGate) de Ricardo Guzman (**CA2RXU**), bajo GPL-3.0. Añade diferentes modos de transmisión y mejoras que reúnen lo último de los estándares del protocolo APRS (FX.25, IL2P con CRC, PHG, PHGR, DFS y CAD mejorado), además de cálculos algorítmicos de base científica de Meteorología, Astrofísica, Física, Navegación Marítima y Navegación Astronómica. Este documento resume lo que APRS LoRa+ **añade o mejora** sobre esa base. Los archivos derivados de CA2RXU conservan su copyright original.

Referencia de la comparación: tracker base **v4.0.2** → APRS LoRa+ **v5.5.10**.

| | Base CA2RXU | APRS LoRa+ |
|---|---|---|
| Tracker — archivos en `src/` | 27 | 86 (59 nuevos) |
| iGate — archivos en `src/` | 28 | 35 (9 nuevos) |
| Base de compilación | `espressif32 @ 6.12.0` | `espressif32 @ 8.0.0` |

---

## Tracker

### Modos de radio nuevos
El firmware base opera únicamente en LoRa APRS. APRS LoRa+ añade, en las mismas placas:

- **APRS FSK 9600** (G3RUH) sobre los chips LoRa
- **APRS AFSK 1200** en 144,800 MHz con la radio FM SA868 de la LilyGO T-TWR Plus (compatible con el APRS de VHF clásico)
- **FM de voz** y **radio comercial** (RDA5807M / Si4703 / Si4735 por I2C)
- **M17** y **SSDV** (imágenes)
- Balizas **CW, RTTY, WSPR, FT8, FT4, FST4W** y **LR-FHSS**

### Protocolo APRS
- **FX.25** e **IL2P** con corrección de errores (FEC): recuperan tramas dañadas manteniendo la compatibilidad con los equipos APRS estándar. Verificados contra Dire Wolf.

### Satélites
- Propagador orbital **SGP4**, recepción y transmisión con **Doppler**, pasarela de satélite y cielo GNSS.

### Náutica
- **AIS** (recepción y perfiles de buque), **NMEA 0183** y **NMEA 2000**.

### Sensores
- Barómetro, **IMU**, magnetómetro, RTC y modelo magnético mundial **WMM**.

### Cálculos a bordo (sin internet)
Todo con el GPS, la fecha y los sensores del propio equipo, sin conexión:
- **Distancias y rumbos** por círculo máximo (geodesia).
- **Sol y Luna**: orto, ocaso, fase, eclipses, EME y mareas de equilibrio (Meeus).
- **Declinación magnética** con el modelo **WMM** (coeficientes embebidos).
- **Meteorología de los sensores**: punto de rocío, sensación térmica, índice de calor, Beaufort, tendencia barométrica y **presión reducida al nivel del mar (QNH)** con la fórmula hipsométrica estándar (presión de estación, altitud GPS y temperatura).
- **Brújula calibrada**: calibración automática del magnetómetro (hierro duro, girando el equipo en horizontal; se guarda en `/mag_cal.dat`), con compensación por el **IMU** (solo muestrea en plano), suavizado guiado por el **giroscopio**, **norte verdadero** con la declinación del WMM y aprendizaje del **desfase de montaje** a partir del rumbo del GPS.

> La **propagación HF** (MUF/FOT/LUF, estado de bandas) y el **pronóstico del tiempo** sí necesitan internet: el tiempo espacial (SFI, Kp, SSN) e ionosonda los baja la app (SWPC/KC2G) y la predicción viene de OpenWeatherMap/AEMET.

### Plan de banda
- Selección **IARU** automática por región según el GPS.

### Ecosistema y control
- **Control total por BLE** desde la app Android, la pantalla (Display) y el rotor: manejan y muestran todas las funciones del equipo.
- Interfaces CAT, control de rotor y KISS.
- **Actualización de firmware por el aire (OTA)** por BLE desde la app (placas con segunda partición).

### Internet
- Tiempo por internet, alertas oficiales y recepción **DAPNET**.

### WebUI
- Interfaz web propia (5.5.10), en una sola página y sin Bootstrap: secciones por tarea, español / inglés, temas, guía de pines de la placa, iconos APRS a color y comprobación de la configuración antes de guardar. Edita el JSON del equipo y lo guarda entero, y ocupa unos 85 kB menos que la anterior.

### Eficiencia
- **CPU a 80 MHz** y suspensión del GPS: menor consumo y menos calor en la placa. El módulo de alimentación propio (`power_utils`) pasa de 491 a 701 líneas (+43 %) respecto a la base.

### Base de compilación
- Actualización de `espressif32 6.12.0 → 8.0.0`: núcleo Arduino 3.x, compilador, librerías y controladores al día.

---

## iGate / digipeater

Archivos nuevos sobre la base del iGate de CA2RXU:

- **Actualización por internet, automática o manual**, con aviso de versión nueva: el equipo descarga por HTTPS, comprueba la identidad de la placa e instala en la segunda partición (`fw_update`, `online_tasks`).
- **Validación del indicativo** (RadioID) con la propia conexión del equipo.
- Avisos de **emergencia** (`emergency_utils`).
- **PSK Reporter** (`psk_reporter`).
- **Sat-gate** (`sat_gate`) y **WSJT-X** (`wsjtx_utils`).
- Monitor de **salud** del equipo (`health_utils`), **conector de red** (`net_connector`) y **configuración GNSS** (`gnss_config`).

---

## Heredado de la base (no es una innovación de APRS LoRa+)

Para que la comparación sea honesta, estas funciones ya estaban en el firmware de CA2RXU:

- **Control térmico / ventilador** (`thermal_utils`, © CA2RXU, adaptado de KJ7NYE; solo en placas con ventilador).
- **SmartBeaconing** (`smartbeacon_utils`): misma fórmula y valores que la base.
- **Número de placas soportadas**: la base ya soporta ~47 variantes; APRS LoRa+ 48. Prácticamente igual.

---

*APRS LoRa+ · © 2026 Manuel - EA7JRS · GPL-3.0-or-later*
