/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Pruebas en el PC de src/aprs_rules.cpp.
 *   g++ -std=c++17 -Wall -Wextra -Werror -Iinclude tools/test_aprs_rules.cpp src/aprs_rules.cpp -o /tmp/test_aprs_rules && /tmp/test_aprs_rules
 */
#include <cstdio>
#include <cstring>
#include "aprs_rules.h"

static int checks = 0, fails = 0;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FALLO %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)
static bool pos(double la, double lo, char t, char s, const char* want) {
    char b[24]; size_t n = APRS_Rules::uncompressedPosition(la, lo, t, s, b, sizeof(b));
    if (n != 19 || strcmp(b, want)) { printf("  -> '%s' (se esperaba '%s')\n", b, want); return false; }
    return true;
}
static bool hop(const char* path, const char* want) {
    char b[12]; bool ok = APRS_Rules::firstUnusedHop(path, b, sizeof(b));
    if (!want) return !ok;
    if (!ok || strcmp(b, want)) { printf("  -> '%s' (se esperaba '%s')\n", b, want); return false; }
    return true;
}

int main() {
    using namespace APRS_Rules;
    // Ejemplo de APRS101 (cap. 8): 49 03.50 N, 072 01.75 W
    CHECK(pos(49.0 + 3.50 / 60, -(72.0 + 1.75 / 60), '/', '-', "4903.50N/07201.75W-"));
    CHECK(pos(36.5, -6.3, '/', '#', "3630.00N/00618.00W#"));
    CHECK(pos(-33.4489, -70.6693, '\\', '&', "3326.93S\\07040.16W&"));
    CHECK(pos(0.0, 0.0, '/', '.', "0000.00N/00000.00E."));
    CHECK(pos(36.999999, 5.999999, 'L', '#', "3700.00NL00600.00E#"));       // 59,9999' no sale como "60.00"
    CHECK(pos(90.0, 180.0, '/', '-', "9000.00N/18000.00E-"));
    char b[24];
    CHECK(uncompressedPosition(91.0, 0.0, '/', '-', b, sizeof(b)) == 0);
    CHECK(uncompressedPosition(0.0, 181.0, '/', '-', b, sizeof(b)) == 0);
    CHECK(uncompressedPosition(1.0, 1.0, '/', '-', b, 19) == 0);           // no cabe

    CHECK(altitudeComment(123, b, sizeof(b)) == 9 && !strcmp(b, "/A=000123"));
    CHECK(altitudeComment(-12, b, sizeof(b)) == 9 && !strcmp(b, "/A=-00012"));
    CHECK(altitudeComment(29029, b, sizeof(b)) == 9 && !strcmp(b, "/A=029029"));
    CHECK(altitudeComment(5000000, b, sizeof(b)) == 9 && !strcmp(b, "/A=999999"));

    // Digipeater: solo el primer salto sin usar
    CHECK(hop("WIDE1-1", "WIDE1-1"));
    CHECK(hop("WIDE1-1,WIDE2-1", "WIDE1-1"));
    CHECK(hop("EA7XXX*,WIDE1-1", "WIDE1-1"));
    CHECK(hop("EA7XXX,WIDE1-1", "EA7XXX"));                 // un indicativo delante sin usar: no nos toca
    CHECK(hop("WIDE2-2,WIDE1-1", "WIDE2-2"));
    CHECK(hop("EA7AAA*,WIDE1*,WIDE2-1", "WIDE2-1"));
    CHECK(hop("EA7AAA,EA7BBB*,WIDE1-1", "WIDE1-1"));       // el '*' marca tambien los anteriores
    CHECK(hop("WIDE1-1*", nullptr));                        // todo usado
    CHECK(hop("EA7AAA*,WIDE2*", nullptr));
    CHECK(hop("", nullptr));
    CHECK(hop(" WIDE1-1 ,WIDE2-1", "WIDE1-1"));
    CHECK(hop("UNSALTODEMASIADOLARGO,WIDE1-1", nullptr));

    printf("%d comprobaciones de las reglas APRS, %d fallos\n", checks, fails);
    return fails ? 1 : 0;
}
