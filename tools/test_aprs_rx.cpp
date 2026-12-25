/* Copyright (C) 2026 Manuel - EA7JRS
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Lectura de tramas recibidas: los vectores APRS comunes (tools/aprs.tsv, de EA7JRS/aprs-core) y lo propio del tracker.
 *   gcc -c -Ilib/aprs_core/src lib/aprs_core/src/aprs_fmt.c -o /tmp/aprs_fmt.o
 *   g++ -std=c++17 -Wall -Wextra -Iinclude -Ilib/aprs_core/src tools/test_aprs_rx.cpp src/aprs_rx.cpp /tmp/aprs_fmt.o -o /tmp/test_aprs_rx && /tmp/test_aprs_rx tools/aprs.tsv
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fstream>
#include <sstream>
#include <vector>
#include "aprs_rx.h"

using APRS_Rx::Packet;
static int checks = 0, failed = 0;
static void ok(bool good, const std::string& what) { checks++; if (!good) { failed++; printf("FAIL %s\n", what.c_str()); } }

static const char* typeOf(const Packet& p, const std::string& info) {
    static const char* const parsed[] = { "none", "pos", "mice", "object", "item", "status", "msg", "ack", "rej", "bulletin", "wx", "telem", "query", "other" };
    // el tipo del tracker tiene que decir lo mismo que el leido
    const int t = p.type;
    switch (p.data.type) {
        case AP_POS: case AP_WX:       if (t != APRS_Rx::T_GPS) return "?"; break;
        case AP_MICE:                  if (t != APRS_Rx::T_MICE) return "?"; break;
        case AP_OBJECT: case AP_ITEM:  if (t != APRS_Rx::T_OBJECT || p.hasPosition) return "?"; break;
        case AP_ACK:                   if (t != APRS_Rx::T_MESSAGE || !p.ack || p.rej) return "?"; break;
        case AP_REJ:                   if (t != APRS_Rx::T_MESSAGE || p.ack || !p.rej) return "?"; break;
        case AP_MSG: case AP_BULLETIN: if (t != APRS_Rx::T_MESSAGE || p.ack || p.rej) return "?"; break;
        case AP_STATUS:                if (t != APRS_Rx::T_STATUS) return "?"; break;
        case AP_TELEM:                 if (t != APRS_Rx::T_TELEMETRY && info[0] != ':') return "?"; break;
        default:                       return t == APRS_Rx::T_UNKNOWN ? "other" : "?";
    }
    return parsed[p.data.type];
}
static bool number(const std::string& want, double v, bool have, double tol) {
    return want == "-" ? !have : have && fabs(atof(want.c_str()) - v) <= tol + 1e-9;
}
static bool one(const std::string& k, const std::string& w, const Packet& p, const std::string& info) {
    const aprs_pkt_t& d = p.data;
    auto text = [&w](std::string s) { for (char& c : s) if (c == ' ') c = '_'; return s == w; };
    if (k == "type")  return text(typeOf(p, info));
    if (k == "text")  return text(p.type == APRS_Rx::T_OBJECT ? d.text : p.payload);
    if (k == "src")   return text(p.sender);
    if (k == "to")    return text(p.addressee);
    if (k == "id")    return text(p.id);
    if (k == "ackid") return text(p.replyAck);
    if (k == "name")  return text(d.name) && p.payload.compare(0, strlen(d.name), d.name) == 0;
    if (k == "mice")  return d.mice < MICE_N && text(aprs_mice_names[d.mice]);
    if (k == "sym")   return text(std::string(1, d.sym_t) + d.sym_c);
    if (k == "lat")   return number(w, d.lat / 1e5, d.lat != APRS_NOPOS, 0.00002);
    if (k == "lon")   return number(w, d.lon / 1e5, d.lon != APRS_NOPOS, 0.00002);
    if (k == "course") return number(w, d.course, d.course >= 0, 0);
    if (k == "speed") return number(w, d.speed, d.speed >= 0, 1);
    if (k == "alt")   return number(w, d.alt, d.alt != APRS_NOALT, 1);
    if (k == "amb")   return number(w, d.amb, true, 0);
    if (k == "killed") return number(w, d.killed, true, 0);
    if (k == "msgcap") return number(w, d.msg_cap, true, 0);
    if (k == "emergency") return number(w, d.emergency, true, 0);
    if (k == "phgkm") return number(w, d.phg_km, d.phg_km > 0, 1);
    if (k == "wdir")  return number(w, d.wx_dir, d.wx_dir >= 0, 0);
    if (k == "wind")  return number(w, d.wx_wind, d.wx_wind >= 0, 1);
    if (k == "gust")  return number(w, d.wx_gust, d.wx_gust >= 0, 1);
    if (k == "hum")   return number(w, d.wx_hum, d.wx_hum >= 0, 0);
    if (k == "temp")  return number(w, d.wx_temp / 10.0, d.wx_temp != APRS_NOTEMP, 0.1);
    if (k == "press") return number(w, d.wx_press / 10.0, d.wx_press >= 0, 0.1);
    if (k == "rain")  return number(w, d.wx_rain / 10.0, d.wx_rain >= 0, 0.1);
    if (k == "tseq")  return number(w, d.tl_seq, d.telem > 0, 0);
    if (k == "ta1")   return number(w, d.tl_a[0], d.telem > 0, 0);
    return false;
}

static void vectors(const char* path) {
    std::ifstream f(path);
    std::string line;
    int cases = 0;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> c;
        std::stringstream ss(line);
        for (std::string x; std::getline(ss, x, '\t'); ) c.push_back(x);
        if (c.size() != 4) { ok(false, c[0] + ": columnas"); continue; }
        std::string info;
        for (size_t i = 0; i < c[2].size(); ) {
            if (c[2].compare(i, 2, "\\x") == 0) { info += (char)strtol(c[2].substr(i + 2, 2).c_str(), nullptr, 16); i += 4; }
            else info += c[2][i++];
        }
        Packet p;
        APRS_Rx::read("EA7ZZZ>" + c[1] + ":" + info, p);
        cases++;
        std::stringstream want(c[3]);
        for (std::string kv; want >> kv; ) {
            const size_t eq = kv.find('=');
            ok(one(kv.substr(0, eq), kv.substr(eq + 1), p, info), c[0] + ": " + kv + " (tipo " + typeOf(p, info) + ", texto \"" + p.payload + "\")");
        }
    }
    ok(cases >= 61, "vectores leidos: " + std::to_string(cases));
}

int main(int argc, char** argv) {
    vectors(argc > 1 ? argv[1] : "tools/aprs.tsv");
    Packet p;
    // un ":!" o un ":=" dentro del texto no cambian lo que es la trama
    ok(APRS_Rx::read("EA7AAA-7>APLRT1,WIDE1-1::EA7JRS-9 :aviso :!atencion{7", p) && p.type == APRS_Rx::T_MESSAGE && p.payload == "aviso :!atencion" && p.id == "7", "mensaje con :! dentro");
    ok(p.sender == "EA7AAA-7" && p.tocall == "APLRT1" && p.path == "WIDE1-1" && p.addressee == "EA7JRS-9", "cabecera");
    ok(APRS_Rx::read("EA7AAA>APRS::EA7JRS-9 :ma\xc3\xb1" "ana{8", p) && p.payload == "ma\xc3\xb1" "ana", "UTF-8 en un mensaje");
    ok(APRS_Rx::read("EA7AAA>APRS:!3630.00N/00600.00W-C\xc3\xa1" "diz/A=000100", p) && p.payload == "C\xc3\xa1" "diz", "UTF-8 en un comentario");
    ok(APRS_Rx::read("EA7AAA>APRS::EA7JRS-9 :a {b} \xc3\xb1{9  ", p) && p.payload == "a {b} \xc3\xb1" && p.id == "9", "llaves en el texto y numero");
    ok(APRS_Rx::read("EA7AAA>APRS,TCPIP*:}EA7BBB>APLRT1,TCPIP,EA7AAA*::EA7JRS-9 :hola{3", p) && p.sender == "EA7BBB" && p.path == "TCPIP,EA7AAA*" && p.payload == "hola", "mensaje de terceros");
    ok(APRS_Rx::read("EA7AAA>S32UVT:`(_fn\"Oj/>\"4T}texto=", p) && p.type == APRS_Rx::T_MICE && p.payload == ">texto=" && p.data.alt == 61, "Mic-E: marcas del equipo sin la altitud: " + p.payload);
    ok(APRS_Rx::read("EA7AAA>APRS:_10090556c220s004t077", p) && p.type == APRS_Rx::T_GPS && !p.hasPosition, "meteorologia sin posicion");
    // nada de esto es una trama, y nada debe salirse de la memoria
    for (const char* s : { "", ":", ">", "EA7AAA", "EA7AAA>APRS", "EA7AAA>APRS:", "EA7AAA>APRS:}", "EA7AAA>APRS:}:", ">APRS:!3630.00N/00600.00W-", "EA7AAA:x>y" })
        ok(!APRS_Rx::read(s, p) && p.type == APRS_Rx::T_UNKNOWN, std::string("no es una trama: ") + s);
    const std::string seeds[] = { "EA7AAA>APRS:!3630.00N/00600.00W>088/036PHG51324/A=001234|\"A&N|!W42!", "EA7AAA>APRS:=/5L!!<*e7>7P[abc", "EA7AAA>S32UVT:`(_fn\"Oj/>\"4T}hola=",
        "EA7AAA>APRS:;LEADER   *092345z4903.50N/07201.75W>", "EA7AAA>APRS:)AID!4903.50N/07201.75WA", "EA7AAA>APRS::EA7JRS-9 :hola{12}AB", "EA7AAA>APRS:}EA7BBB>APRS:!3630.00N/00600.00W-", "EA7AAA>APRS:T#005,199,000" };
    unsigned r = 1;
    auto rnd = [&r]() { r = r * 1103515245u + 12345u; return r >> 8 & 0xffffff; };
    for (int i = 0; i < 100000; i++) {
        std::string s = seeds[rnd() % 8];
        if (rnd() % 3 == 0) s.resize(rnd() % s.size());
        for (unsigned k = rnd() % 5; k && !s.empty(); k--) s[rnd() % s.size()] = (char)rnd();
        APRS_Rx::read(s, p);
        if (p.hasPosition && (p.data.lat == APRS_NOPOS || p.data.lon == APRS_NOPOS || p.data.lat > 9000100 || p.data.lat < -9000100)) ok(false, "posicion fuera de rango");
    }
    printf("test_aprs_rx: %d checks, %d failed\n", checks, failed);
    return failed ? 1 : 0;
}
