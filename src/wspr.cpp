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

#include "wspr.h"
#include <string.h>

namespace WSPR {

    static const uint8_t SYNC[SYMBOLS] = {
        1,1,0,0,0,0,0,0,1,0,0,0,1,1,1,0,0,0,1,0,0,1,0,1,1,1,1,0,0,0,0,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,1,0,1,1,0,0,1,1,0,1,0,0,0,1,1,0,1,0,0,0,0,1,1,0,1,0,1,0,1,0,1,0,0,1,0,0,1,0,1,1,0,0,0,1,1,0,1,0,1,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,1,1,1,0,1,1,0,0,1,1,0,1,0,0,0,1,1,1,0,0,0,0,0,1,0,1,0,0,1,1,0,0,0,0,0,0,0,1,1,0,1,0,1,1,0,0,0,1,1,0,0,0
    };

    bool validPower(int dbm) {
        if (dbm < 0 || dbm > 60) return false;
        int r = dbm % 10;
        return r == 0 || r == 3 || r == 7;
    }

    int nearestValidPower(int dbm) {
        int best = 0, bestDist = 1000;
        for (int p = 0; p <= 60; p++) {
            if (!validPower(p)) continue;
            int d = p > dbm ? p - dbm : dbm - p;
            if (d < bestDist) { bestDist = d; best = p; }
        }
        return best;
    }

    static int charCode(char c) {                 // 0-9 -> 0-9, A-Z -> 10-35, espacio -> 36
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
        if (c == ' ') return 36;
        return -1;
    }

    // Normaliza el indicativo a 6 caracteres con el 3.er digito. Devuelve false si no es tipo 1
    static bool normalizeCall(const char* in, char out[7]) {
        char tmp[16];
        size_t n = strlen(in);
        if (n < 3 || n > 6) return false;
        for (size_t i = 0; i < n; i++) {
            char c = in[i];
            if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
            tmp[i] = c;
        }
        tmp[n] = '\0';
        char buf[8];
        if (tmp[1] >= '0' && tmp[1] <= '9' && !(tmp[2] >= '0' && tmp[2] <= '9')) {     // un solo caracter de prefijo: se anade un espacio delante
            if (n > 5) return false;
            buf[0] = ' ';
            memcpy(buf + 1, tmp, n + 1);
        } else {
            memcpy(buf, tmp, n + 1);
        }
        size_t len = strlen(buf);
        while (len < 6) buf[len++] = ' ';
        buf[6] = '\0';
        if (!(buf[2] >= '0' && buf[2] <= '9')) return false;
        if (buf[1] == ' ') return false;
        for (int i = 0; i < 6; i++) {
            char c = buf[i];
            bool digit = c >= '0' && c <= '9', letter = c >= 'A' && c <= 'Z';
            if (i < 2) { if (!(digit || letter || (i == 0 && c == ' '))) return false; }
            else if (i == 2) { if (!digit) return false; }
            else { if (!(letter || c == ' ')) return false; }
        }
        memcpy(out, buf, 7);
        return true;
    }

    bool callValid(const char* call) { char b[7]; return call != nullptr && normalizeCall(call, b); }

    bool gridValid(const char* g) {
        if (g == nullptr || strlen(g) != 4) return false;
        return g[0] >= 'A' && g[0] <= 'R' && g[1] >= 'A' && g[1] <= 'R' && g[2] >= '0' && g[2] <= '9' && g[3] >= '0' && g[3] <= '9';
    }

    static uint8_t parity32(uint32_t v) {
        v ^= v >> 16; v ^= v >> 8; v ^= v >> 4; v ^= v >> 2; v ^= v >> 1;
        return (uint8_t)(v & 1);
    }

    static uint32_t packCall(const char c[7]) {     // 28 bits: c ya normalizado (6 caracteres, el tercero una cifra)
        uint32_t n = (uint32_t)charCode(c[0]);
        n = n * 36 + (uint32_t)charCode(c[1]);
        n = n * 10 + (uint32_t)charCode(c[2]);
        for (int i = 3; i < 6; i++) n = n * 27 + (c[i] == ' ' ? 26u : (uint32_t)(c[i] - 'A'));
        return n;
    }

    // 50 bits (n: 28, m: 22) + 31 de cola a cero -> codigo convolucional K=32, r=1/2 -> entrelazado -> 162 simbolos con el sincronismo
    static void channelSymbols(uint32_t n, uint32_t m, uint8_t symbols[SYMBOLS]) {
        const uint64_t packed = ((uint64_t)n << 22) | (m & 0x3FFFFFu);
        uint8_t coded[SYMBOLS];
        uint32_t reg = 0;
        int out = 0;
        for (int i = 0; i < 81; i++) {
            uint32_t bit = i < 50 ? (uint32_t)((packed >> (49 - i)) & 1) : 0;
            reg = (reg << 1) | bit;
            coded[out++] = parity32(reg & 0xF2D05351u);
            coded[out++] = parity32(reg & 0xE4613C47u);
        }
        // entrelazado: orden por inversion de bits de 8 bits
        uint8_t inter[SYMBOLS];
        int k = 0;
        for (int i = 0; i < 256 && k < SYMBOLS; i++) {
            uint8_t r = 0, v = (uint8_t)i;
            for (int b = 0; b < 8; b++) { r = (uint8_t)((r << 1) | (v & 1)); v >>= 1; }
            if (r < SYMBOLS) inter[r] = coded[k++];
        }
        for (int i = 0; i < SYMBOLS; i++) symbols[i] = (uint8_t)(SYNC[i] + 2 * inter[i]);
    }

    bool encode(const char* call, const char* grid, int dbm, uint8_t symbols[SYMBOLS]) {
        char c[7];
        if (call == nullptr || !normalizeCall(call, c)) return false;
        if (!gridValid(grid) || !validPower(dbm)) return false;
        // locator y potencia: 22 bits
        uint32_t m = (uint32_t)((179 - 10 * (grid[0] - 'A') - (grid[2] - '0')) * 180 + 10 * (grid[1] - 'A') + (grid[3] - '0'));
        m = m * 128 + (uint32_t)dbm + 64;
        channelSymbols(packCall(c), m, symbols);
        return true;
    }

    // ---------- tipos 2 y 3 ----------
    static bool alnumUp(char c) { return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z'); }
    static bool digitCh(char c) { return c >= '0' && c <= '9'; }

    bool isCompound(const char* call) { return call != nullptr && strchr(call, '/') != nullptr; }

    // Parte un indicativo compuesto en prefijo / principal / sufijo (solo uno de los dos). false si no cabe en un tipo 2
    static bool splitCompound(const char* call, char base[7], char pfx[4], char sfx[3]) {
        if (call == nullptr) return false;
        const size_t n = strlen(call);
        const char* slash = strchr(call, '/');
        if (slash == nullptr || n > 10 || strchr(slash + 1, '/') != nullptr) return false;
        for (size_t i = 0; i < n; i++) if (call[i] != '/' && !alnumUp(call[i])) return false;      // solo mayusculas y cifras
        const size_t left = (size_t)(slash - call), right = n - left - 1;
        pfx[0] = sfx[0] = '\0';
        if (right == 1 || (right == 2 && digitCh(slash[1]) && digitCh(slash[2]))) {                // sufijo: una letra o cifra, o dos cifras
            if (left < 3 || left > 6) return false;
            char tmp[8]; memcpy(tmp, call, left); tmp[left] = '\0';
            if (!normalizeCall(tmp, base)) return false;
            memcpy(sfx, slash + 1, right); sfx[right] = '\0';
            return true;
        }
        if (left < 1 || left > 3 || right < 3 || right > 6) return false;                          // prefijo de 1 a 3 caracteres
        if (!normalizeCall(slash + 1, base)) return false;
        memcpy(pfx, call, left); pfx[left] = '\0';
        return true;
    }

    bool compoundValid(const char* call) { char b[7], p[4], s[3]; return splitCompound(call, b, p, s); }

    bool grid6Valid(const char* g) {
        if (g == nullptr || strlen(g) != 6) return false;
        return g[0] >= 'A' && g[0] <= 'R' && g[1] >= 'A' && g[1] <= 'R' && digitCh(g[2]) && digitCh(g[3]) && g[4] >= 'A' && g[4] <= 'X' && g[5] >= 'A' && g[5] <= 'X';
    }

    // lookup3 (hashlittle) de Bob Jenkins, dominio publico, leyendo byte a byte; WSJT-X lo llama nhash() y se queda con 15 bits
    static inline uint32_t rotl32(uint32_t x, int k) { return (x << k) | (x >> (32 - k)); }
    uint16_t hash15(const char* call) {
        if (call == nullptr) return 0;
        size_t length = strlen(call);
        const uint8_t* k = (const uint8_t*)call;
        uint32_t a, b, c;
        a = b = c = 0xdeadbeefUL + (uint32_t)length + 146UL;
        while (length > 12) {
            a += (uint32_t)k[0] | ((uint32_t)k[1] << 8) | ((uint32_t)k[2] << 16) | ((uint32_t)k[3] << 24);
            b += (uint32_t)k[4] | ((uint32_t)k[5] << 8) | ((uint32_t)k[6] << 16) | ((uint32_t)k[7] << 24);
            c += (uint32_t)k[8] | ((uint32_t)k[9] << 8) | ((uint32_t)k[10] << 16) | ((uint32_t)k[11] << 24);
            a -= c; a ^= rotl32(c, 4);  c += b;
            b -= a; b ^= rotl32(a, 6);  a += c;
            c -= b; c ^= rotl32(b, 8);  b += a;
            a -= c; a ^= rotl32(c, 16); c += b;
            b -= a; b ^= rotl32(a, 19); a += c;
            c -= b; c ^= rotl32(b, 4);  b += a;
            length -= 12; k += 12;
        }
        switch (length) {                           // los ultimos 1 a 12 bytes
            case 12: c += (uint32_t)k[11] << 24;    // fall through
            case 11: c += (uint32_t)k[10] << 16;    // fall through
            case 10: c += (uint32_t)k[9] << 8;      // fall through
            case 9:  c += k[8];                     // fall through
            case 8:  b += (uint32_t)k[7] << 24;     // fall through
            case 7:  b += (uint32_t)k[6] << 16;     // fall through
            case 6:  b += (uint32_t)k[5] << 8;      // fall through
            case 5:  b += k[4];                     // fall through
            case 4:  a += (uint32_t)k[3] << 24;     // fall through
            case 3:  a += (uint32_t)k[2] << 16;     // fall through
            case 2:  a += (uint32_t)k[1] << 8;      // fall through
            case 1:  a += k[0]; break;
            default: return (uint16_t)(c & 32767u);
        }
        c ^= b; c -= rotl32(b, 14);
        a ^= c; a -= rotl32(c, 11);
        b ^= a; b -= rotl32(a, 25);
        c ^= b; c -= rotl32(b, 16);
        a ^= c; a -= rotl32(c, 4);
        b ^= a; b -= rotl32(a, 14);
        c ^= b; c -= rotl32(b, 24);
        return (uint16_t)(c & 32767u);
    }

    bool encodeType2(const char* compound, int dbm, uint8_t symbols[SYMBOLS]) {
        char base[7], pfx[4], sfx[3];
        if (!splitCompound(compound, base, pfx, sfx) || !validPower(dbm)) return false;
        int32_t ng = 0, nadd = 0;
        if (sfx[0] && !sfx[1]) {                                                    // sufijo de un caracter
            ng = 60000 - 32768 + (digitCh(sfx[0]) ? sfx[0] - '0' : sfx[0] - 'A' + 10);
            nadd = 1;
        } else if (sfx[0]) {                                                        // sufijo de dos cifras
            ng = 60000 + 26 + 10 * (sfx[0] - '0') + (sfx[1] - '0');
            nadd = 1;
        } else {                                                                    // prefijo, en base 37 (36 = hueco)
            const size_t plen = strlen(pfx);
            ng = plen == 1 ? 37 * 36 + 36 : (plen == 2 ? 36 : 0);
            for (size_t i = 0; i < plen; i++) ng = 37 * ng + (digitCh(pfx[i]) ? pfx[i] - '0' : pfx[i] - 'A' + 10);
            if (ng > 32768) { ng -= 32768; nadd = 1; }
        }
        const int32_t m = 128 * ng + (dbm + 1 + nadd) + 64;
        channelSymbols(packCall(base), (uint32_t)m, symbols);
        return true;
    }

    bool encodeType3(const char* call, const char* grid6, int dbm, uint8_t symbols[SYMBOLS]) {
        if (call == nullptr || !grid6Valid(grid6) || !validPower(dbm)) return false;
        if (isCompound(call) ? !compoundValid(call) : !callValid(call)) return false;
        char up[12];
        const size_t n = strlen(call);
        if (n >= sizeof(up)) return false;
        for (size_t i = 0; i <= n; i++) up[i] = (call[i] >= 'a' && call[i] <= 'z') ? (char)(call[i] - 'a' + 'A') : call[i];
        // el locator va girado (el primer caracter al final) en el sitio del indicativo: "EN50WC" -> "N50WCE"
        const char rot[7] = { grid6[1], grid6[2], grid6[3], grid6[4], grid6[5], grid6[0], '\0' };
        const int32_t m = 128 * (int32_t)hash15(up) - (dbm + 1) + 64;
        channelSymbols(packCall(rot), (uint32_t)m, symbols);
        return true;
    }

    Kind messageKind(const char* call, bool grid6, uint32_t slotMsOfDay, uint16_t intervalMin) {
        if (call == nullptr) return KIND_NONE;
        if (intervalMin < 2) intervalMin = 2;
        const bool odd = (((slotMsOfDay % 86400000UL) / ((uint32_t)intervalMin * 60000UL)) & 1u) != 0;
        if (isCompound(call)) return compoundValid(call) ? (odd ? KIND_TYPE3 : KIND_TYPE2) : KIND_NONE;
        if (!callValid(call)) return KIND_NONE;
        return (grid6 && odd) ? KIND_TYPE3 : KIND_TYPE1;
    }

    bool encodeKind(Kind kind, const char* call, const char* grid4, const char* grid6, int dbm, uint8_t symbols[SYMBOLS]) {
        switch (kind) {
            case KIND_TYPE1: return encode(call, grid4, dbm, symbols);
            case KIND_TYPE2: return encodeType2(call, dbm, symbols);
            case KIND_TYPE3: return encodeType3(call, grid6, dbm, symbols);
            default:         return false;
        }
    }

    uint32_t symbolStartUs(uint8_t i) { return (uint32_t)(((uint64_t)i * 2048000ULL) / 3ULL); }    // i * 8192/12000 s

    uint32_t msUntilSlot(uint32_t msOfDay, uint16_t intervalMin, uint8_t offset) {
        if (intervalMin < 2) intervalMin = 2;
        if (intervalMin & 1) intervalMin++;
        const uint32_t slotsPerCycle = intervalMin / 2;
        const uint32_t pairMs = 120000UL;
        const uint32_t DAY = 86400000UL;
        for (uint32_t k = 0; k <= slotsPerCycle + 1; k++) {
            // candidatos: inicios de ranura (minuto par + 1 s) a partir de ahora
            uint32_t pairIndex = msOfDay / pairMs;
            uint32_t start = (pairIndex + k) * pairMs + START_DELAY_MS;
            if (start < msOfDay) continue;
            uint32_t idx = (((start - START_DELAY_MS) % DAY) / pairMs) % slotsPerCycle;     // el indice se reinicia a las 00:00 UTC
            // 720 ranuras por dia: con intervalos que no dividen 720 el ultimo ciclo del dia queda mas corto
            if (idx == offset % slotsPerCycle) return start - msOfDay;
        }
        return pairMs;
    }

    uint8_t slotOffset(const char* call, uint16_t intervalMin) {
        uint32_t h = 7;
        for (const char* p = call; p && *p; p++) h = h * 31 + (uint8_t)*p;
        uint32_t slots = (intervalMin < 2 ? 1 : intervalMin / 2);
        return (uint8_t)(h % slots);
    }

    uint8_t powerIndex(int dbm) {
        static const int8_t steps[POWER_STEPS] = { 0, 3, 7, 10, 13, 17, 20 };
        uint8_t best = 0;
        int bestDist = 1000;
        for (uint8_t i = 0; i < POWER_STEPS; i++) {
            int d = dbm > steps[i] ? dbm - steps[i] : steps[i] - dbm;
            if (d < bestDist) { bestDist = d; best = i; }
        }
        return best;
    }

    void Tones::begin(double centerHz, double corrHz, bool fine, double driftHzPerMin) {
        base_ = centerHz + corrHz - 1.5 * TONE_SPACING;
        fine_ = fine;
        driftHzPerMin_ = driftHzPerMin;
    }

    double Tones::hz(uint8_t tone, uint8_t index) const {
        const double symSec = 8192.0 / 12000.0;                          // 0,68267 s por simbolo
        const double t = ((double)index + 0.5 - (double)SYMBOLS / 2.0) * symSec;   // segundos respecto a la mitad de la emision
        return base_ + (double)tone * TONE_SPACING + driftHzPerMin_ * (t / 60.0);
    }

    uint32_t Tones::exact(uint8_t tone, uint8_t index) const { return pllWord(hz(tone, index)); }

    TonePlan Tones::plan(uint8_t tone, uint8_t index, uint32_t symbolUs) const {
        const double w = hz(tone, index) / PLL_STEP_HZ;
        const uint32_t lo = (uint32_t)w;
        const double frac = w - (double)lo;
        if (!fine_ || frac < 0.03 || frac > 0.97) {                      // sin segundo tramo: palabra mas cercana
            const uint32_t one = (uint32_t)(w + 0.5);
            return { one, one, 0 };
        }
        // lo durante (1-frac) del simbolo y lo+1 durante frac: media = w
        return { lo, lo + 1, (uint32_t)((1.0 - frac) * (double)symbolUs + 0.5) };
    }
}
