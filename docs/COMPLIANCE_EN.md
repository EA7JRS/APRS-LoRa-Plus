# Radio and standards: what applies to an APRS LoRa+ device

Copyright (C) 2026 Manuel - EA7JRS · GPL-3.0-or-later · *Español: [CUMPLIMIENTO.md](CUMPLIMIENTO.md)*

This page says which radio standards touch a device running this firmware, what limits they set and how to check your
emission with their test methods. **It is technical guidance, not legal advice**: your amateur licence, your country's
regulations and the current band plan rule. The firmware limits are a safety net, not a certificate.

ETSI standards are free: download them from `https://www.etsi.org/deliver/` (search at
`https://www.etsi.org/standards-search`).

## 1. The idea in three lines

- **With an amateur licence** and on amateur bands, the device works under your licence: power, bandwidth and
  identification come from the regulations and the IARU band plan.
- **Without a licence**, the same radio module may only transmit as a short range device (SRD) on 433 or 868 MHz, within
  the limits of EN 300 220-2: far less power than the default and a maximum duty cycle.
- The firmware **requires a callsign** and ships with amateur power levels: **it is not an SRD as delivered**.

## 2. Which standard touches each radio on the board

| Radio | What it does in the firmware | Reference standard | Read |
|---|---|---|---|
| SX126x / SX127x / LLCC68 (LoRa, FSK, CW, beacons) | 430–440 MHz as amateur (902–928 MHz in Region 2) | Amateur use: national regulations and IARU plan. Amateur equipment sold assembled: **EN 301 783**. Licence-free use: **EN 300 220-2** | Yes (2026-12-27) |
| SA868 (T-TWR Plus, 1 W FM) | 144–146 and 430–440 MHz | Same as above for amateur use | Yes |
| ESP32 (WiFi and Bluetooth, 2.4 GHz) | WebUI, app, OTA | EN 300 328; covered by the module maker's certification | No: from memory |
| GNSS receiver | Position and time | EN 303 413 | No: from memory |
| Electromagnetic compatibility | The whole device | EN 301 489 series | No: from memory |

The last three rows are from memory, without reading the standard: they tell you where to look, not figures to quote.

## 3. Amateur equipment: EN 301 783

*ETSI EN 301 783 V2.1.1 (2016-01): commercially available amateur radio equipment; harmonised standard for article 3.2
of Directive 2014/53/EU.*

- **Who it binds:** whoever places assembled amateur equipment on the market. The standard does not address kits or
  equipment built or modified by the amateur. Annex I of the Directive leaves out amateur equipment that is not made
  available on the market and kits for amateurs (this last point is from memory: check the Directive if you plan to
  sell devices).
- **Why it is useful anyway:** it says what to measure and in which reference bandwidth.

| What | Limit | How it is measured |
|---|---|---|
| Transmitter unwanted emissions at the antenna port, above 30 MHz | −(43 + 10·log P) dBc or −70 dBc, whichever is less stringent. At the power of these boards that is **−13 dBm** absolute | Reference bandwidth 100 kHz from 30 MHz to 1 GHz, 1 MHz above; not measured within 62.5 kHz of the carrier |
| Transmitter in standby, and receiver | −57 dBm up to 1 GHz, −47 dBm above | Same bandwidths |
| Test signal for digital modes | As declared by the manufacturer, at its data rate, giving the largest peak power | — |

The standard sets no limit on occupied bandwidth or key clicks: the band plan does (see section 5).

## 4. Licence-free use: EN 300 220-2

*ETSI EN 300 220-2, short range devices from 25 to 1000 MHz. Figures read from the **final draft V3.3.1 (2025-01)**;
check the published version before taking them as final.*

### 4.1 Bands and limits

| Band | Frequencies | Maximum power (e.r.p.) | Duty cycle | Maximum bandwidth |
|---|---|---|---|---|
| H | 433.050–434.790 MHz | 10 mW | ≤ 10 % | 1.74 MHz |
| I | 433.050–434.790 MHz | 1 mW (and −13 dBm / 10 kHz if wider than 250 kHz) | no limit | 1.74 MHz |
| J | 434.040–434.790 MHz | 10 mW | no limit | 25 kHz |
| M | 868.000–868.600 MHz | 25 mW | ≤ 1 % or polite access | 600 kHz |
| N | 868.700–869.200 MHz | 25 mW | ≤ 0.1 % or polite access | 500 kHz |
| O | 869.400–869.650 MHz | 500 mW | ≤ 10 % or polite access | 250 kHz |
| V | 863–870 MHz, frequency hopping | 25 mW | ≤ 0.1 % | 100 kHz per channel, at least 47 channels |

- **Duty cycle:** total time on the air within **one hour**, over the whole permitted band. 10 % is 6 minutes per hour;
  1 % is 36 seconds.
- **“Polite access”:** listening before transmitting with the timings of the standard, instead of a duty cycle.
- **Frequency hopping (band V):** each hop lasts 400 ms at most. The standard has no hopping rules for 433 MHz.

### 4.2 What that means for this firmware

| | Firmware default | SRD limit on 433 MHz (band H) |
|---|---|---|
| Power | 20 dBm (100 mW) in the profile; up to 22 dBm depending on the board and 30 dBm on the T-Beam 1W | 10 dBm (10 mW) **radiated**, antenna included |
| Duty cycle | Whatever beacons and digipeating add up to; the firmware computes and shows it, it does not limit it | 6 minutes per hour |
| Callsign | Required | Does not exist |

- The 433.775 MHz LoRa APRS channel lies inside the SRD band, but **transmitting there at 100 mW is covered only by the
  licence**. 439.9125 MHz is outside the SRD band: amateur only.
- In Region 1 **868 MHz is not an amateur band**: only the SRD regime applies there, with its 25 mW and 1 %.
- On 433.050–434.790 MHz amateurs share the band with these devices and with ISM applications and must accept their
  interference (in Spain, annex I, 3.4 of the regulations; see `LRFHSS_BALIZA.md`).

### 4.3 Emission limits of the standard

| What | Limit |
|---|---|
| Spurious emissions, transmitting | −36 dBm up to 1 GHz (−54 dBm in 87.5–118, 174–230 and 470–694 MHz) and −30 dBm from 1 to 6 GHz |
| Spurious emissions, receiving or standby | −57 dBm up to 1 GHz, −47 dBm above |
| Transient power (splatter when the carrier switches on and off) | 0 dBm peak within 400 kHz of the frequency, −27 dBm further out, in a 1 kHz reference bandwidth |
| Adjacent channel (channels of 25 kHz or less) | −15 dBm in the adjacent and −20 dBm in the alternate channel |
| Out of band (channels wider than 25 kHz) | Mask from 0 dBm at the channel edge to −36 dBm at 2.5 channel widths, in 1 kHz |
| Occupied bandwidth | The one holding 99 % of the power; must not exceed the band maximum |
| Frequency stability | The whole signal must stay inside the channel over the temperature and voltage range |
| Receiver blocking | Keep receiving with an unwanted signal of −69 dBm at 2 MHz and −44 dBm at 10 MHz |

The LoRa modules on the boards are sold certified to this standard **at the power and with the antenna of their
certificate**; changing the firmware, the power or the antenna voids that certificate for the assembly.

## 5. How to check your emission

With an SDR receiver and an attenuator (or a test antenna at a fixed distance), following the methods of both standards:

1. **Harmonics and spurs.** Look at 2f and 3f (867 and 1301 MHz for 433.775) and around the carrier. Reference: −13 dBm
   as amateur, −36 dBm as SRD. A low-pass filter at the output helps most on the 1 W boards.
2. **Occupied bandwidth (99 %).** LoRa at 125 kHz, G3RUH FSK at 9600 and 4800, LR-FHSS: compare with the band plan
   (125 kHz for LoRa-type data in Region 1).
3. **CW key clicks.** In zero span with max hold, a few kHz off the carrier, keying dots. Since 5.5.14 the carrier rises
   and falls in 3.4 ms; before, in 0.2 ms. This is the “transient power” measurement.
4. **Stability.** Frequency when cold and after a few minutes transmitting; the firmware's ppm setting corrects it
   (`WSPR_CALIBRACION.md`).
5. **Duty cycle.** The air time of each frame is shown on the screen; add it up per hour if you plan
   digipeating, SSDV or frequent beacons.

None of this has been measured in a laboratory: these are the references for measuring your own device.

## 6. What the firmware already does

- **Validated callsign** to transmit.
- **Band plan per IARU region** in the WebUI: warns about frequencies outside the amateur band and offers the plan's
  channels in each mode.
- **T-TWR Plus:** transmission is limited to the amateur bands of the region given by the GPS.
- **LR-FHSS:** does not transmit if the signal leaves the band and warns above 125 kHz of bandwidth.
- **Air time** computed and shown per frame.
- **It does not limit** the duty cycle or lower the power to SRD values: that is up to the operator.

## 7. Sources

- ETSI EN 301 783 V2.1.1 (2016-01), read on 2026-12-27.
- ETSI EN 300 220-2 V3.3.1, final draft (2025-01), read on 2026-12-27. The CEPT table (`docdb.cept.org`) confirms the
  433.05–434.79 and 862–870 MHz bands for non-specific SRDs.
- Spanish regulations and IARU R1 plan: those already cited in `LRFHSS_BALIZA.md`.
- Not read for this page: Directive 2014/53/EU, EN 300 328, EN 303 413, EN 301 489.
