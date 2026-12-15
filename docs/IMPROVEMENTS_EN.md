<!--
Copyright (C) 2026 Manuel - EA7JRS
SPDX-License-Identifier: GPL-3.0-or-later
-->

# APRS LoRa+ improvements over the base firmware

**APRS LoRa+** is an extension and improvement of Ricardo Guzman's (**CA2RXU**) [LoRa APRS Tracker](https://github.com/richonguzman/LoRa_APRS_Tracker) and [iGate](https://github.com/richonguzman/LoRa_APRS_iGate) firmware, under GPL-3.0. It adds several transmission modes and improvements that bring together the latest of the APRS protocol standards (FX.25, IL2P with CRC, PHG, PHGR, DFS and an improved CAD), plus science-based algorithms from Meteorology, Astrophysics, Physics, Marine Navigation and Celestial Navigation. This document summarises what APRS LoRa+ **adds or improves** over that base. Files derived from CA2RXU keep their original copyright.

Comparison baseline: base tracker **v4.0.2** → APRS LoRa+ **v5.5.10**.

| | CA2RXU base | APRS LoRa+ |
|---|---|---|
| Tracker — files in `src/` | 27 | 86 (59 new) |
| iGate — files in `src/` | 28 | 35 (9 new) |
| Build base | `espressif32 @ 6.12.0` | `espressif32 @ 8.0.0` |

---

## Tracker

### New radio modes
The base firmware runs LoRa APRS only. APRS LoRa+ adds, on the same boards:

- **APRS FSK 9600** (G3RUH) on the LoRa chips
- **APRS AFSK 1200** on 144.800 MHz with the LilyGO T-TWR Plus SA868 FM radio (compatible with classic VHF APRS)
- **Voice FM** and **broadcast radio** (RDA5807M / Si4703 / Si4735 over I2C)
- **M17** and **SSDV** (images)
- **CW, RTTY, WSPR, FT8, FT4, FST4W** and **LR-FHSS** beacons

### APRS protocol
- **FX.25** and **IL2P** forward error correction (FEC): recover damaged frames while staying compatible with standard APRS equipment. Verified against Dire Wolf.

### Satellites
- **SGP4** orbital propagator, receive and transmit with **Doppler**, satellite gateway and GNSS sky view.

### Marine
- **AIS** (reception and vessel profiles), **NMEA 0183** and **NMEA 2000**.

### Sensors
- Barometer, **IMU**, magnetometer, RTC and the **WMM** world magnetic model.

### On-board calculations (no internet)
All from the device's own GPS, clock and sensors, offline:
- **Distances and bearings** by great circle (geodesy).
- **Sun and Moon**: rise, set, phase, eclipses, EME and equilibrium tides (Meeus).
- **Magnetic declination** from the **WMM** model (embedded coefficients).
- **Sensor weather**: dew point, wind chill, heat index, Beaufort, barometric trend and **sea-level pressure (QNH)** using the standard hypsometric formula (station pressure, GPS altitude and temperature).
- **Calibrated compass**: automatic magnetometer calibration (hard-iron, by turning the device flat through a full turn; stored in `/mag_cal.dat`), with **IMU** compensation (samples only when level), **gyro**-guided smoothing, **true north** from the WMM declination and learned **mounting offset** from GPS heading.

> **HF propagation** (MUF/FOT/LUF, band conditions) and the **weather forecast** do need internet: space weather (SFI, Kp, SSN) and ionosonde data are fetched by the app (SWPC/KC2G), and the forecast comes from OpenWeatherMap/AEMET.

### Band plan
- Automatic **IARU** region selection based on GPS.

### Ecosystem and control
- **Full BLE control** from the Android app, the display and the rotor: they operate and show every device function.
- CAT, rotor-control and KISS interfaces.
- **Over-the-air firmware updates (OTA)** over BLE from the app (boards with a second partition).

### Internet
- Internet weather, official alerts and **DAPNET** reception.

### WebUI
- In-house web interface (5.5.10), a single page without Bootstrap: task-based sections, Spanish / English, themes, board pin guide, colour APRS icons and a configuration check before saving. It edits the device JSON and stores it whole, and takes about 85 kB less than the previous one.

### Efficiency
- **CPU at 80 MHz** and GPS sleep: lower power draw and less heat on the board. The firmware's own power module (`power_utils`) grows from 491 to 701 lines (+43%) over the base.

### Build base
- Upgraded from `espressif32 6.12.0 → 8.0.0`: Arduino core 3.x, compiler, libraries and drivers up to date.

---

## iGate / digipeater

New files over the CA2RXU iGate base:

- **Internet updates, automatic or manual**, with a new-version notice: the device downloads over HTTPS, checks the board identity and installs to the second partition (`fw_update`, `online_tasks`).
- **Callsign validation** (RadioID) over the device's own connection.
- **Emergency** alerts (`emergency_utils`).
- **PSK Reporter** (`psk_reporter`).
- **Sat-gate** (`sat_gate`) and **WSJT-X** (`wsjtx_utils`).
- Device **health** monitor (`health_utils`), **network connector** (`net_connector`) and **GNSS configuration** (`gnss_config`).

---

## Inherited from the base (not an APRS LoRa+ innovation)

For an honest comparison, these features were already in the CA2RXU firmware:

- **Thermal / fan control** (`thermal_utils`, © CA2RXU, adapted from KJ7NYE; only on boards with a fan).
- **SmartBeaconing** (`smartbeacon_utils`): same formula and values as the base.
- **Number of supported boards**: the base already supports ~47 variants; APRS LoRa+ 48. Practically the same.

---

*APRS LoRa+ · © 2026 Manuel - EA7JRS · GPL-3.0-or-later*
