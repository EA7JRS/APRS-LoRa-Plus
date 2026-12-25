/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "aprs_rx.h"
#include <string.h>

namespace APRS_Rx {

    static bool digit(char c) { return c >= '0' && c <= '9'; }
    static bool digits(const std::string& s, size_t at, size_t n) {
        if (at + n > s.size()) return false;
        for (size_t i = 0; i < n; i++) if (!digit(s[at + i])) return false;
        return true;
    }

    // "ORIGEN>DESTINO,RUTA:info"; false si no tiene esa forma
    static bool split(const std::string& t, std::string& from, std::string& to, std::string& path, std::string& info) {
        const size_t gt = t.find('>'), colon = t.find(':');
        if (gt == std::string::npos || colon == std::string::npos || gt == 0 || gt > colon) return false;
        const std::string route = t.substr(gt + 1, colon - gt - 1);
        const size_t comma = route.find(',');
        from = t.substr(0, gt);
        to   = route.substr(0, comma);
        path = comma == std::string::npos ? "" : route.substr(comma + 1);
        info = t.substr(colon + 1);
        return true;
    }

    // Donde empieza el comentario de una posicion que esta en info[at...]: 19 caracteres sin comprimir, 13 comprimida
    static size_t afterPosition(const std::string& info, size_t at) {
        const bool plain = at < info.size() && (digit(info[at]) || info[at] == ' ');
        return at + (plain ? 19 : 13);
    }

    static bool altitudeAt(const std::string& s, size_t at, size_t* len) {      // "/A=001234", "/A=-01234"
        if (s.compare(at, 3, "/A=") != 0) return false;
        if (digits(s, at + 3, 6) || (at + 3 < s.size() && s[at + 3] == '-' && digits(s, at + 4, 5))) { *len = 9; return true; }
        return false;
    }

    // El comentario sin lo que ya se ha leido de el (las mismas reglas que lib/aprs_core; aqui se conservan los bytes UTF-8)
    static std::string comment(std::string s, bool plain) {
        size_t n = 0;
        if (plain) {                                                            // extension de datos: solo tras una sin comprimir
            if (s.size() >= 7 && digits(s, 0, 3) && s[3] == '/' && digits(s, 4, 3)) {
                s.erase(0, 7);
                if (s.size() >= 8 && s[0] == '/' && s[4] == '/') s.erase(0, 8);        // /BRG/NRQ
            }
            if (s.size() >= 7 && s.compare(0, 3, "PHG") == 0 && digit(s[3]) && s[4] >= '0' && s[4] <= '~' && digits(s, 5, 2)) {
                s.erase(0, 7);
                if (s.size() > 1 && (digit(s[0]) || (s[0] >= 'A' && s[0] <= 'Z')) && s[1] == '/') s.erase(0, 1);     // PHGR: la tasa, solo con su barra
                if (!s.empty() && s[0] == '/' && s.compare(0, 3, "/A=") != 0) s.erase(0, 1);
            } else if (s.size() >= 7 && (s.compare(0, 3, "RNG") == 0 || s.compare(0, 3, "DFS") == 0)) {
                s.erase(0, 7);
            }
        }
        for (size_t i = 0; i < s.size(); i++) if (altitudeAt(s, i, &n)) { s.erase(i, n); break; }
        const size_t bar = s.find('|');                                         // telemetria en base 91 |ss1122|
        if (bar != std::string::npos) {
            const size_t end = s.find('|', bar + 1);
            if (end != std::string::npos && end - bar - 1 >= 4 && end - bar - 1 <= 14 && (end - bar - 1) % 2 == 0) s.erase(bar, end - bar + 1);
        }
        for (size_t i = 0; i + 5 <= s.size(); i++) {                            // !DAO!
            const char d = s[i + 1];
            if (s[i] != '!' || s[i + 4] != '!') continue;
            const bool human = d >= 'A' && d <= 'Z' && digits(s, i + 2, 2);
            const bool b91   = d >= 'a' && d <= 'z' && s[i + 2] >= '!' && s[i + 2] <= '{' && s[i + 3] >= '!' && s[i + 3] <= '{';
            if (human || b91) { s.erase(i, 5); break; }
        }
        return s;
    }

    bool read(const std::string& tnc2, Packet& out) {
        out = Packet();
        aprs_parse(nullptr, 0, &out.data);                                      // (deja todo en "sin dato")
        std::string info;
        out.payload = tnc2;
        if (!split(tnc2, out.sender, out.tocall, out.path, info)) return false;
        if (!info.empty() && info[0] == '}') {                                  // de terceros: cuenta la estacion de dentro (un nivel)
            std::string from, to, path, inner;
            if (!split(info.substr(1), from, to, path, inner) || (!inner.empty() && inner[0] == '}')) return false;
            out.sender = from; out.tocall = to; out.path = path; info = inner;
            out.data.third = 1;
        }
        while (!info.empty() && (info.back() == '\r' || info.back() == '\n')) info.pop_back();
        aprs_pkt_t& d = out.data;
        strncpy(d.src, out.sender.c_str(), sizeof(d.src) - 1);
        strncpy(d.dst, out.tocall.substr(0, out.tocall.find('-')).c_str(), sizeof(d.dst) - 1);
        if (info.empty()) return false;
        aprs_parse_info(info.data(), (int)info.size(), &d);

        const char dti = info[0];
        if (dti == ':' && info.size() >= 11 && info[10] == ':') {               // mensaje, acuse, boletin, definicion de telemetria o consulta
            out.type      = T_MESSAGE;
            out.addressee = info.substr(1, 9);
            out.addressee.erase(out.addressee.find_last_not_of(' ') + 1);
            out.payload   = info.substr(11);
            out.id        = d.id;
            out.replyAck  = d.ackid;
            out.ack       = d.type == AP_ACK;
            out.rej       = d.type == AP_REJ;
            if (out.ack || out.rej) out.payload = (out.ack ? "ack" : "rej") + out.id;
            else if (!out.id.empty()) out.payload.erase(out.payload.rfind('{'));
            return true;
        }
        size_t at;
        switch (d.type) {
            case AP_POS:
            case AP_WX:
                out.type        = T_GPS;
                out.hasPosition = d.lat != APRS_NOPOS;
                if (d.type == AP_WX) { out.payload = d.text; if (!out.hasPosition) d.sym_t = '/', d.sym_c = '_'; }
                else if (dti == '$') out.payload.clear();
                else {
                    at = dti == '!' || dti == '=' ? 1 : dti == '/' || dti == '@' ? 8 : info.find('!') + 1;
                    const size_t from = afterPosition(info, at);
                    out.payload = from < info.size() ? comment(info.substr(from), from - at == 19) : "";
                }
                return true;
            case AP_MICE: {
                out.type        = T_MICE;
                out.hasPosition = true;
                std::string rest = info.substr(9);
                // la altitud "xxx}" va al principio, tras la marca del equipo si la hay
                for (size_t skip = 0; skip < 2 && d.alt != APRS_NOALT; skip++)
                    if (rest.size() >= skip + 4 && rest[skip + 3] == '}') { rest.erase(skip, 4); break; }
                out.payload = comment(rest, false);
                return true;
            }
            case AP_OBJECT:
            case AP_ITEM: {
                out.type = T_OBJECT;
                std::string name = d.name;
                name.resize(9, ' ');
                at = d.type == AP_OBJECT ? 10 : info.find_first_of("!_", 4);
                out.payload = name + info.substr(at < info.size() ? at : info.size());
                return true;
            }
            case AP_STATUS:
                out.type    = T_STATUS;
                out.payload = info.substr(d.ts ? 8 : 1);
                return true;
            case AP_TELEM:
                out.type    = T_TELEMETRY;
                out.payload = info.size() > 2 ? info.substr(2) : "";
                return true;
            default:
                return false;
        }
    }

}
