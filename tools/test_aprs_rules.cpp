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
#include "aprs_local_rules.h"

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
    // indicativo con el que se puede emitir: la regla comun de aprs-core
    {
        const char* yes[] = { "EA7JRS-7", "ea7jrs", "EA7JRS-WX", " EA7JRS-9 ", "W1AW" };
        const char* no[]  = { "", "NOCALL-7", "N0CALL", "nocall-5", "-7", "EA", nullptr };
        for (const char* c : yes) if (!APRS_Rules::callsignUsable(c)) { printf("FAIL callsignUsable(%s)\n", c); return 1; }
        for (const char* c : no)  if (APRS_Rules::callsignUsable(c))  { printf("FAIL !callsignUsable(%s)\n", c ? c : "null"); return 1; }
    }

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

    // Grupos y boletines
    CHECK(isGroupAddressee("BLN1") && isGroupAddressee("BLNA") && isGroupAddressee("BLN3WX") && isGroupAddressee("bln2    "));
    CHECK(isGroupAddressee("ALL") && isGroupAddressee("QST") && isGroupAddressee("CQ") && isGroupAddressee("NWS-WARN") && isGroupAddressee("SKYWARN"));
    CHECK(!isGroupAddressee("EA7JRS-7") && !isGroupAddressee("BLN") && !isGroupAddressee("") && !isGroupAddressee("ALLEN") && !isGroupAddressee("CQ1"));
    CHECK(!isGroupAddressee("BLN1234567890") && !isGroupAddressee(nullptr));

    // Tope de 67 caracteres del cuerpo de un mensaje
    CHECK(messageBodyLength("hola") == 4);
    {
        char m[100]; memset(m, 'a', 99); m[99] = 0;
        CHECK(messageBodyLength(m) == 67);
        m[67] = 0; CHECK(messageBodyLength(m) == 67);
        memset(m, 'a', 99); m[66] = (char)0xC3; m[67] = (char)0xB1;      // una 'ñ' justo en el corte: no se parte
        CHECK(messageBodyLength(m) == 66);
    }

    // Boletines repetidos
    {
        BulletinSeen seen;
        CHECK(seen.fresh("EA7URE", "BLN1", "Reunion el sabado", 1000));
        CHECK(!seen.fresh("EA7URE", "BLN1", "Reunion el sabado", 1000 + 10UL * 60 * 1000));       // a los 10 min: repetido
        CHECK(seen.fresh("EA7URE", "BLN2", "Reunion el sabado", 2000));                              // otro boletin
        CHECK(seen.fresh("EA7XXX", "BLN1", "Reunion el sabado", 3000));                              // otra estacion
        CHECK(seen.fresh("EA7URE", "BLN1", "Reunion el sabado", 1000 + 31UL * 60 * 1000));        // pasados 30 min vuelve a salir
        for (int i = 0; i < 20; i++) { char t[8]; snprintf(t, sizeof(t), "t%d", i); CHECK(seen.fresh("A", "ALL", t, 5000 + i)); }
    }

    // Mensajes repetidos
    {
        MessageSeen seen;
        CHECK(seen.fresh("EA7URE", "12", "Hola", 1000));
        CHECK(seen.fresh("EA7XXX", "3", "Otro", 5000));
        CHECK(!seen.fresh("EA7URE", "12", "Hola", 16000));                       // el reintento, con otro mensaje en medio
        CHECK(!seen.fresh("EA7URE", "12", "Hola", 1000 + 25UL * 60 * 1000));
        CHECK(seen.fresh("EA7URE", "13", "Hola", 20000));                        // el mismo texto, enviado otra vez
        CHECK(seen.fresh("EA7URE", "12", "Adios", 21000));                       // el otro reinicio su equipo y vuelve a numerar
        CHECK(seen.fresh("EA7URE", "12", "Hola", 1000 + 61UL * 60 * 1000));
        CHECK(seen.fresh("EA7URE", "", "73", 30000));
        CHECK(!seen.fresh("EA7URE", "", "73", 40000));                           // sin numero: la copia de un digipeater
        CHECK(seen.fresh("EA7URE", "", "73", 61000));
    }

    printf("%d comprobaciones de las reglas APRS, %d fallos\n", checks, fails);
    return fails ? 1 : 0;
}
