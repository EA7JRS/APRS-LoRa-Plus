/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+.
 *
 * APRS LoRa+ is free software: you can redistribute it and/or modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any
 * later version. See <https://www.gnu.org/licenses/>.
 *
 * Estado Mic-E leido del destino (APRS 1.2, capitulo 10).
 *   g++ -std=c++17 -Wall -Wextra -Iinclude -Ilib/aprs_formulas/src tools/test_mice.cpp src/pages_core.cpp lib/aprs_formulas/src/[a-z]*.cpp -o /tmp/test_mice && /tmp/test_mice
 */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "pages_core.h"

using namespace PAGES_Core;

static int failed = 0, n = 0;
static void eq(const char* got, const char* want, const char* what) {
    n++;
    if (strcmp(got, want) != 0) { failed++; printf("FAIL %s: \"%s\", expected \"%s\"\n", what, got, want); }
}

int main() {
    eq(miceStatusOf("PQRU6T"), "Off Duty",   "111 standard");
    eq(miceStatusOf("S32U6T"), "Returning",  "100 standard");
    eq(miceStatusOf("PP5U6T"), "En Route",   "110 standard");
    eq(miceStatusOf("P2PU6T"), "In Service", "101 standard");
    eq(miceStatusOf("33PU6T"), "Priority",   "001 standard");
    eq(miceStatusOf("332U6T"), "Emergency!", "000");
    eq(miceStatusOf("3L2U6T"), "Emergency!", "000 with an ambiguity space (L is bit 0)");
    eq(miceStatusOf("LLLLLL"), "Emergency!", "000 with every digit unknown");
    eq(miceStatusOf("PLZU6T"), "In Service", "L between two standard ones");
    eq(miceStatusOf("ABCU6T"), "Custom-0",   "111 custom");
    eq(miceStatusOf("AB2U6T"), "Custom-1",   "110 custom");
    eq(miceStatusOf("33KU6T"), "Custom-6",   "001 custom (K)");
    eq(miceStatusOf("AP2U6T"), "Unknown",    "custom and standard mixed");
    eq(miceStatusOf("APLJRT"), "Unknown",    "a tocall of letters is not a status");
    eq(miceStatusOf("AP"),     "",           "too short");
    eq(miceStatusOf("3M2U6T"), "",           "M is not a Mic-E destination character");
    eq(miceStatusOf(nullptr),  "",           "null");
    n += 3;
    if (!miceEmergency("3L2U6T")) { failed++; printf("FAIL emergency with L\n"); }
    if (miceEmergency("S32U6T"))  { failed++; printf("FAIL returning is not an emergency\n"); }
    if (miceEmergency("APLJRT"))  { failed++; printf("FAIL a tocall is not an emergency\n"); }
    printf("%d checks, %d failed\n", n, failed);
    return failed ? 1 : 0;
}
