/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Reglas de APRS que no dependen de Arduino (se prueban en el PC: tools/test_aprs_rules.cpp).
 * Las reglas de estacion comunes del ecosistema (indicativo, ruta) son las de aprs-core: lib/aprs_core/src/aprs_rules.h.
 *  - Posicion sin comprimir (APRS101 cap. 8): la unica que admite una extension de datos (PHG / DFS, cap. 7).
 *  - Primer salto sin usar de una ruta, para el digipeater (algoritmo New-N: solo actua el primero).
 */
#ifndef APRS_LOCAL_RULES_H_
#define APRS_LOCAL_RULES_H_

#include <stddef.h>

namespace APRS_Rules {

    // Se puede emitir con este indicativo? No si esta vacio, si es el de fabrica (NOCALL o N0CALL, con el SSID que sea) o si
    // tiene menos de 3 caracteres. Lo decide aprs_call_check de aprs-core, igual que en el iGate, la DM-32 y la RT-880G.
    bool callsignUsable(const char* callsign);

    // "3630.00N/00618.00W-" : latitud, tabla de simbolos, longitud y simbolo (19 caracteres). Devuelve la longitud o 0.
    size_t uncompressedPosition(double lat, double lon, char symbolTable, char symbol, char* out, size_t size);

    // "/A=000123" (pies; negativa "/A=-00012"). Devuelve la longitud o 0.
    size_t altitudeComment(long feet, char* out, size_t size);

    // Ruta tal como llega en TNC2, sin el destino ("WIDE1-1,WIDE2-1", "EA7XXX*,WIDE1-1"). Copia en out el primer salto
    // que aun no se ha usado: el siguiente al ultimo marcado con '*'. Devuelve false si no queda ninguno.
    bool firstUnusedHop(const char* path, char* out, size_t size);

    // Destinatarios que no son una estacion sino un grupo o un boletin (APRS101 cap. 14 y las convenciones de aprs.org):
    // BLN0-BLN9, BLNA-BLNZ, BLNnGRUPO, NWS..., SKY..., ALL, QST, CQ. Se muestran a todos y nunca se confirman.
    bool isGroupAddressee(const char* addressee);

    // Cuerpo de un mensaje APRS: 67 caracteres como mucho (APRS101 cap. 14). Devuelve cuantos bytes de text caben sin
    // partir un caracter UTF-8 por la mitad.
    constexpr size_t MESSAGE_MAX = 67;
    size_t messageBodyLength(const char* text);

    // Los boletines se repiten cada pocos minutos: el mismo (remitente, destinatario y texto) solo se muestra una vez
    // cada 30 minutos. Guarda los 12 ultimos.
    class BulletinSeen {
    public:
        bool fresh(const char* sender, const char* addressee, const char* text, unsigned long nowMs);
    private:
        static constexpr int           SLOTS     = 12;
        static constexpr unsigned long WINDOW_MS = 30UL * 60UL * 1000UL;
        unsigned long hash[SLOTS] = {};
        unsigned long seen[SLOTS] = {};
        bool          used[SLOTS] = {};
        int           next        = 0;
    };

    // Mensajes para nosotros: el repetido lleva el mismo remitente, numero y texto, dentro de la hora en que caben sus
    // reintentos; sin numero, 30 s (la copia de un digipeater). Guarda los 16 ultimos.
    class MessageSeen {
    public:
        bool fresh(const char* sender, const char* id, const char* text, unsigned long nowMs);
    private:
        static constexpr int           SLOTS        = 16;
        static constexpr unsigned long WINDOW_MS    = 60UL * 60UL * 1000UL;
        static constexpr unsigned long WINDOW_NO_ID = 30UL * 1000UL;
        unsigned long hash[SLOTS] = {};
        unsigned long seen[SLOTS] = {};
        bool          used[SLOTS] = {};
        int           next        = 0;
    };

}

#endif
