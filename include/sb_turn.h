/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Giro que hace balizar en SmartBeaconing: turnMin + turnSlope / velocidad, con la pendiente en grados por mph, como HamHUD,
 * Dire Wolf y las emisoras. Con km/h salen giros menores de lo debido.
 */
#ifndef SB_TURN_H_
#define SB_TURN_H_

inline float sbTurnThresholdDeg(int turnMinDeg, int turnSlope, float speedKmh) {
    if (speedKmh < 1.0f) speedKmh = 1.0f;
    return (float)turnMinDeg + (float)turnSlope * 1.609344f / speedKmh;
}

#endif
