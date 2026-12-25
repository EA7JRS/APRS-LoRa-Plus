/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * La ultima trama recibida, tal como la usan las paginas y la mensajeria: la estructura de APRSPacketLib con lo que lee
 * aprs_rx (lib/aprs_core), que es quien la rellena.
 */
#ifndef RECEIVED_PACKET_H_
#define RECEIVED_PACKET_H_

#include <APRSPacketLib.h>
#include "aprs_rx.h"

struct ReceivedPacket : public APRSPacket {
    bool        hasPosition = false;    // latitude / longitude son las de quien emite
    bool        ack = false;            // acuse ("ack12" en payload): "acknowledged" es un mensaje
    bool        rej = false;
    String      id;                     // numero del mensaje; payload ya no lo lleva
    String      replyAck;               // "{12}34": el nuestro que confirma
    aprs_pkt_t  data = {};              // todo lo leido
};

// text: la trama sin la cabecera de 3 bytes del LoRa
inline ReceivedPacket readReceivedPacket(const String& text, int rssi, float snr, int freqError) {
    const String clean = APRSPacketLib::checkForStartingBytes(text);
    APRS_Rx::Packet p;
    APRS_Rx::read(std::string(clean.c_str(), clean.length()), p);
    const aprs_pkt_t& d = p.data;
    ReceivedPacket r;
    r.type          = p.type;
    r.sender        = p.sender.c_str();
    r.tocall        = p.tocall.c_str();
    r.path          = p.path.c_str();
    r.addressee     = p.addressee.c_str();
    r.payload       = p.payload.c_str();
    r.hasPosition   = p.hasPosition;
    r.ack           = p.ack;
    r.rej           = p.rej;
    r.id            = p.id.c_str();
    r.replyAck      = p.replyAck.c_str();
    if (p.type == APRS_Rx::T_GPS || p.type == APRS_Rx::T_MICE) {
        r.symbol    = String(d.sym_c);
        r.overlay   = String(d.sym_t);
    }
    r.latitude      = p.hasPosition ? d.lat / 100000.0f : 0.0f;
    r.longitude     = p.hasPosition ? d.lon / 100000.0f : 0.0f;
    r.course        = p.hasPosition && d.course > 0 ? d.course % 360 : 0;
    r.speed         = p.hasPosition && d.speed  > 0 ? d.speed : 0;
    r.altitude      = p.hasPosition && d.alt != APRS_NOALT ? d.alt : 0;
    r.rssi          = rssi;
    r.snr           = snr;
    r.freqError     = freqError;
    r.data          = d;
    return r;
}

#endif
