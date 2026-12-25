/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Lectura de lo que se recibe: una trama TNC2 ("EA7XXX-9>APRS,WIDE1-1:!3630.00N/...") en los campos que usa el tracker.
 * Lo lee lib/aprs_core, el mismo lector que el DM-32 (WAVE-X+), y se comprueba con los vectores comunes a todos los
 * equipos (tools/aprs.tsv, tools/test_aprs_rx.cpp). Sin Arduino.
 */
#ifndef APRS_RX_H_
#define APRS_RX_H_

#include <string>

extern "C" {
#include "aprs_fmt.h"
}

namespace APRS_Rx {

    // Los numeros son los de APRSPacketLib, que siguen usando las paginas
    enum Type { T_GPS = 0, T_MESSAGE = 1, T_STATUS = 2, T_TELEMETRY = 3, T_MICE = 4, T_OBJECT = 5, T_UNKNOWN = 6 };

    struct Packet {
        int         type = T_UNKNOWN;
        std::string sender, tocall, path;       // de una trama de terceros, los de dentro
        std::string addressee;                  // mensajes
        // Mensaje: el cuerpo sin "{numero"; acuse o rechazo: "ack12" / "rej12". Posicion: el comentario sin rumbo, PHG, altitud,
        // DAO ni telemetria (Mic-E: con las marcas del equipo). Objeto: nombre a 9 caracteres y lo demas. Los bytes tal como
        // llegan (UTF-8 incluido).
        std::string payload;
        bool        ack = false, rej = false;
        std::string id, replyAck;               // numero del mensaje; y, en "{12}34", el nuestro que confirma
        bool        hasPosition = false;        // la de la estacion: la de un objeto no es la de quien lo emite
        aprs_pkt_t  data;                       // todo lo leido (sus textos, solo ASCII y a 67 caracteres)
    };

    // tnc2: la trama sin la cabecera de 3 bytes del LoRa. Devuelve false si no es una trama APRS (T_UNKNOWN, payload = todo)
    bool read(const std::string& tnc2, Packet& out);

}

#endif
