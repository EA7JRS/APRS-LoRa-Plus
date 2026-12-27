/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "aprs_local_rules.h"
#include "../lib/aprs_core/src/aprs_rules.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

namespace APRS_Rules {

    bool callsignUsable(const char* callsign) {
        const int r = aprs_call_check(callsign ? callsign : "", APRS_SSID_IS);
        return r != APRS_CALL_EMPTY && r != APRS_CALL_NOCALL && r != APRS_CALL_SHORT;
    }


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

    bool isGroupAddressee(const char* addressee) {
        if (!addressee) return false;
        char a[10];
        size_t n = 0;
        while (*addressee == ' ') addressee++;
        for (; addressee[n] && n < sizeof(a) - 1; n++) a[n] = (addressee[n] >= 'a' && addressee[n] <= 'z') ? addressee[n] - 32 : addressee[n];
        if (addressee[n]) return false;                             // mas de 9 caracteres: no es un destinatario APRS
        while (n > 0 && a[n - 1] == ' ') n--;
        a[n] = 0;
        if (n == 0) return false;
        if (!strncmp(a, "BLN", 3) && n >= 4) return true;           // BLN1, BLNA, BLN3WX...
        if (!strncmp(a, "NWS", 3) || !strncmp(a, "SKY", 3)) return true;
        return !strcmp(a, "ALL") || !strcmp(a, "QST") || !strcmp(a, "CQ");
    }

    size_t messageBodyLength(const char* text) {
        if (!text) return 0;
        size_t n = strlen(text);
        if (n <= MESSAGE_MAX) return n;
        n = MESSAGE_MAX;
        while (n > 0 && ((unsigned char)text[n] & 0xC0) == 0x80) n--;      // no cortar dentro de una secuencia UTF-8
        return n;
    }

    static unsigned long hash3(const char* a, const char* b, const char* c) {       // FNV-1a de "a|b|c"
        unsigned long h = 2166136261UL;
        const char* parts[3] = { a ? a : "", b ? b : "", c ? c : "" };
        for (int p = 0; p < 3; p++) {
            for (const char* s = parts[p]; *s; s++) { h ^= (unsigned char)*s; h = (h * 16777619UL) & 0xFFFFFFFFUL; }
            h ^= '|'; h = (h * 16777619UL) & 0xFFFFFFFFUL;
        }
        return h;
    }

    bool BulletinSeen::fresh(const char* sender, const char* addressee, const char* text, unsigned long nowMs) {
        const unsigned long h = hash3(sender, addressee, text);
        for (int i = 0; i < SLOTS; i++) {
            if (used[i] && hash[i] == h) {
                if (nowMs - seen[i] < WINDOW_MS) return false;
                seen[i] = nowMs;
                return true;
            }
        }
        hash[next] = h; seen[next] = nowMs; used[next] = true;
        next = (next + 1) % SLOTS;
        return true;
    }

    bool MessageSeen::fresh(const char* sender, const char* id, const char* text, unsigned long nowMs) {
        const unsigned long h = hash3(sender, id, text), window = id && id[0] ? WINDOW_MS : WINDOW_NO_ID;
        for (int i = 0; i < SLOTS; i++) {
            if (used[i] && hash[i] == h) {
                if (nowMs - seen[i] < window) return false;
                seen[i] = nowMs;
                return true;
            }
        }
        hash[next] = h; seen[next] = nowMs; used[next] = true;
        next = (next + 1) % SLOTS;
        return true;
    }

}
