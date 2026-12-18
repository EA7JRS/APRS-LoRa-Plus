/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Reglas de APRS que no dependen de Arduino (se prueban en el PC: tools/test_aprs_rules.cpp).
 *  - Posicion sin comprimir (APRS101 cap. 8): la unica que admite una extension de datos (PHG / DFS, cap. 7).
 *  - Primer salto sin usar de una ruta, para el digipeater (algoritmo New-N: solo actua el primero).
 */
#ifndef APRS_RULES_H_
#define APRS_RULES_H_

#include <stddef.h>

namespace APRS_Rules {

    // "3630.00N/00618.00W-" : latitud, tabla de simbolos, longitud y simbolo (19 caracteres). Devuelve la longitud o 0.
    size_t uncompressedPosition(double lat, double lon, char symbolTable, char symbol, char* out, size_t size);

    // "/A=000123" (pies; negativa "/A=-00012"). Devuelve la longitud o 0.
    size_t altitudeComment(long feet, char* out, size_t size);

    // Ruta tal como llega en TNC2, sin el destino ("WIDE1-1,WIDE2-1", "EA7XXX*,WIDE1-1"). Copia en out el primer salto
    // que aun no se ha usado: el siguiente al ultimo marcado con '*'. Devuelve false si no queda ninguno.
    bool firstUnusedHop(const char* path, char* out, size_t size);

}

#endif
