/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "aprs_rules.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

namespace APRS_Rules {

    size_t uncompressedPosition(double lat, double lon, char symbolTable, char symbol, char* out, size_t size) {
        if (!out || size < 20 || !(lat >= -90.0 && lat <= 90.0) || !(lon >= -180.0 && lon <= 180.0)) return 0;
        const char ns = lat < 0 ? 'S' : 'N', ew = lon < 0 ? 'W' : 'E';
        // en centesimas de minuto, para que 59,996' no salga como "60.00"
        long latC = lround(fabs(lat) * 6000.0), lonC = lround(fabs(lon) * 6000.0);
        if (latC > 90L * 6000L)  latC = 90L * 6000L;
        if (lonC > 180L * 6000L) lonC = 180L * 6000L;
        int n = snprintf(out, size, "%02ld%02ld.%02ld%c%c%03ld%02ld.%02ld%c%c",
                         latC / 6000, (latC % 6000) / 100, latC % 100, ns, symbolTable,
                         lonC / 6000, (lonC % 6000) / 100, lonC % 100, ew, symbol);
        return (n == 19) ? (size_t)n : 0;
    }

    size_t altitudeComment(long feet, char* out, size_t size) {
        if (!out || size < 10) return 0;
        if (feet > 999999L) feet = 999999L;
        if (feet < -99999L) feet = -99999L;
        int n = snprintf(out, size, "/A=%06ld", feet);       // %06ld cuenta el signo: "-00012"
        return (n == 9) ? (size_t)n : 0;
    }

    bool firstUnusedHop(const char* path, char* out, size_t size) {
        if (!path || !out || size == 0) return false;
        out[0] = 0;
        const char* start = path;
        for (const char* p = path; ; p++) {                 // el ultimo salto con '*' y los anteriores ya estan usados
            if (*p == ',' || *p == 0) {
                if (p > path && p[-1] == '*') start = (*p == ',') ? p + 1 : p;
                if (*p == 0) break;
            }
        }
        while (*start == ' ') start++;
        size_t len = strcspn(start, ",");
        while (len > 0 && start[len - 1] == ' ') len--;
        if (len == 0 || len >= size) return false;
        memcpy(out, start, len);
        out[len] = 0;
        return true;
    }

}
