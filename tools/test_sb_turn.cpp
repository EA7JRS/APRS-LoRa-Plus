/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Pruebas en el PC de include/sb_turn.h:
 *   g++ -std=c++17 -Wall -Wextra -Werror -Iinclude tools/test_sb_turn.cpp -o /tmp/test_sb_turn && /tmp/test_sb_turn
 */
#include <cmath>
#include <cstdio>
#include "sb_turn.h"

static int checks = 0, fails = 0;
#define NEAR(a, b, t) do { checks++; if (std::fabs((a) - (b)) > (t)) { fails++; printf("FALLO %s:%d %s\n", __FILE__, __LINE__, #a); } } while (0)

int main() {
    NEAR(sbTurnThresholdDeg(30, 240, 50), 37.72, 0.01);             // 50 km/h = 31,07 mph
    NEAR(sbTurnThresholdDeg(30, 240, 100 * 1.609344f), 32.4, 0.01); // 100 mph
    NEAR(sbTurnThresholdDeg(12, 60, 1.609344f), 72.0, 0.01);        // 1 mph
    NEAR(sbTurnThresholdDeg(12, 60, 0), sbTurnThresholdDeg(12, 60, 1), 0.001);
    printf("%d comprobaciones, %d fallos\n", checks, fails);
    return fails != 0;
}
