/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of LoRa APRS Tracker.
 *
 * LoRa APRS Tracker is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * LoRa APRS Tracker is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with LoRa APRS Tracker. If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once
// Baliza LR-FHSS de propagacion (modo LR-FHSS propio, independiente del WSPR): utilidades puras (sin hardware, se prueban en PC).
// LR-FHSS solo se emite (SX1261/SX1262/SX1268): esos chips no lo demodulan. La recepcion la hace la app Android con un SDR (Beacons heard).
#include <stdint.h>
#include <stddef.h>

namespace LRFHSS {
    constexpr size_t  MAX_PAYLOAD = 58;     // carga maxima de LR-FHSS con CR 1/3 (el mensaje de la baliza usa 20-26 bytes)
    constexpr uint8_t BW_COUNT    = 10;
    constexpr uint8_t CR_COUNT    = 4;
    constexpr uint32_t BEACON_PHASE_MS = 114000UL;   // la baliza sale en el segundo 114 del minuto par: tras acabar el WSPR (111,6 s) y antes del siguiente
    constexpr uint8_t  HDR_DEFAULT   = 3;            // copias de la cabecera (1 a 4); 3 es lo que usa LoRaWAN con CR 1/3
    constexpr int      POWER_STEP_DB = 10;           // escalon de la potencia escalonada
    constexpr int      POWER_MIN_DBM = -9;           // minimo del SX1262 / SX1268
    constexpr uint8_t  POWER_STEPS_MAX = 3;

    float       bwKHz(uint8_t idx);         // anchura de la rejilla: 39.06 ... 1574.2 kHz
    const char* crName(uint8_t idx);        // "5/6", "2/3", "1/2", "1/3"
    // Duracion aproximada de una emision (ms) para una carga de len bytes y hdrCount copias de la cabecera (1 a 4)
    uint32_t    airtimeMs(size_t len, uint8_t crIdx, uint8_t hdrCount = HDR_DEFAULT);

    // Secuencias de salto que admite esa anchura con esa rejilla (384 o 512, como lr_fhss_get_hop_sequence_count de Semtech).
    // 0 = combinacion sin secuencia: la rejilla ancha (25,4 kHz) solo existe desde 722,66 kHz (indice 6).
    uint16_t    hopSeqCount(uint8_t bwIdx, bool narrowGrid);
    // Secuencia de salto repartida por el indicativo (0 .. hopSeqCount - 1), para que dos balizas que coincidan en la ranura no
    // pisen los mismos saltos. El receptor la lee de la cabecera. 0 si la combinacion no tiene secuencia.
    uint16_t    hopSeqFor(const char* call, uint8_t bwIdx, bool narrowGrid);
    // Secuencia que se emite: cfg < 0 = la del indicativo; cfg >= 0 = fija (se reduce al numero de secuencias validas)
    uint16_t    hopSeqPick(int cfg, const char* call, uint8_t bwIdx, bool narrowGrid);

    // Potencia escalonada (como las balizas IBP): con steps = 2 o 3, las balizas sucesivas salen a base, base - 10 y base - 20 dBm
    // (nunca por debajo de -9). El escalon depende solo de la hora UTC de la ranura (ciclo del dia = msOfDay / intervalo), asi que
    // no cambia con los reinicios. steps <= 1 = siempre la potencia base. El mensaje anuncia la potencia real de cada baliza.
    int         stepPowerDbm(int baseDbm, uint8_t steps, uint32_t slotMsOfDay, uint16_t intervalMin);

    // Comprobacion de la frecuencia para una baliza de radioaficionado en 70 cm. Devuelve:
    //   0 = permitida; 1 = permitida con aviso (ancho de banda > 125 kHz: nota (p) del plan IARU R1 para datos tipo LoRa);
    //  -1 = fuera de 430-440 MHz; -2 = invade 432,000-432,500 MHz (senales debiles y balizas exclusivas); -3 = invade 435-438 MHz (servicio de satelites)
    // El ancho ocupado se toma como bwKHz(bwIdx) mas 2 kHz de margen por lado.
    int         freqCheck(uint32_t freqHz, uint8_t bwIdx);
    const char* freqCheckText(int code);   // texto corto para pantalla / log

    // Baliza de propagacion: texto ASCII "PB1 <indicativo> <locator> <dBm>", p. ej. "PB1 EA7JRS IM67NG 14" (indicativo, locator de 4, 6 u 8 caracteres y potencia)
    bool        callValid(const char* call);        // 3 a 10 caracteres A-Z, 0-9 y '/', con al menos un digito
    bool        gridValid(const char* grid);        // locator de 4 (AA00), 6 (AA00AA) u 8 (AA00AA00) caracteres, en mayusculas; la longitud los distingue y el formato sigue siendo PB1
    // Escribe el mensaje en out (terminado en '\0'). Devuelve su longitud o 0 si los datos no son validos / no caben
    size_t      beaconEncode(const char* call, const char* grid, int dbm, char* out, size_t cap);
    bool        beaconParse(const char* msg, char* call, size_t callCap, char* grid, size_t gridCap, int* dbm);

    // Milisegundos hasta la proxima baliza (segundo 114 de un minuto par) cuya ranura cumple (minuto/2) % (intervalMin/2) == offset. 0 = ahora.
    // msOfDay = milisegundos del dia UTC. intervalMin par, 2..120. Si ya pasaron mas de 800 ms de la ranura actual, salta a la siguiente.
    uint32_t    msUntilBeacon(uint32_t msOfDay, uint16_t intervalMin, uint8_t offset);
    // Desplazamiento de ranura repartido por el indicativo (distinto del de WSPR)
    uint8_t     slotOffset(const char* call, uint16_t intervalMin);
}
