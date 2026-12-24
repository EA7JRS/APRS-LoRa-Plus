/*
 * Copyright (C) 2026 Manuel - EA7JRS
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Localizador IARU con los vectores de aprs-core (tools/locator.csv, copia de vectors/locator.csv).
 *   g++ -std=c++17 -O2 -Wall -Wextra -Werror -Iinclude tools/test_locator.cpp -o /tmp/test_locator && /tmp/test_locator tools/locator.csv
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "locator.h"

static int failed = 0, n = 0;
static void eq(const char* got, const char* want, const char* what) {
    n++;
    if (strcasecmp(got, want) != 0) { failed++; printf("FAIL %s: \"%s\", expected \"%s\"\n", what, got, want); }
}

int main(int argc, char** argv) {
    FILE* f = fopen(argc > 1 ? argv[1] : "tools/locator.csv", "r");
    if (!f) { printf("No locator.csv\n"); return 1; }
    char line[256], b[11];
    int rows = 0;
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#') continue;
        const char* name = strtok(line, ",");
        const char* lat = strtok(nullptr, ",");
        const char* lon = strtok(nullptr, ",");
        const char* want = strtok(nullptr, ",\r\n");
        if (!want) continue;
        Locator::format(atof(lat), atof(lon), 6, b);
        eq(b, want, name);
        rows++;
    }
    fclose(f);
    if (rows < 9) { failed++; printf("FAIL locator.csv: %d rows\n", rows); }
    static const char full[] = "IM87ae75ox";                                        // Granada, 2 a 10 caracteres
    for (int c = 2; c <= 10; c += 2) {
        char want[11];
        snprintf(want, sizeof(want), "%.*s", c, full);
        Locator::format(37.191512, -3.936701, c, b);
        eq(b, want, "length");
    }
    Locator::format(0, 0.025, 8, b);
    eq(b, "JJ00aa30", "edge of an extended square");
    Locator::format(-16.8, -179.9, 6, b);
    eq(b, "AH03be", "180.1 E = 179.9 W");
    printf("locator: %d checks, %d failed\n", n, failed);
    return failed ? 1 : 0;
}
