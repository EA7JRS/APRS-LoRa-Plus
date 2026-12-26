/* Copyright (C) 2026 Manuel - EA7JRS
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Banco de medida de la escucha de CW de las placas LoRa: lo que lee el decodificador con una senal manipulada y ruido.
 * El nivel es un MODELO de lo que da el chip (potencia en el ancho de recepcion, promediada unas pocas veces por lectura y
 * redondeada a 0,5 dB), no una grabacion: sirve para comparar un algoritmo con otro, no para decir cuantos dB oye una placa.
 *   gcc -O2 -c -Ilib/aprs_core/src lib/aprs_core/src/cwkeyer.c -o /tmp/cwkeyer.o
 *   g++ -std=c++17 -O2 -Iinclude -Ilib/aprs_core/src tools/cw_rx_bench.cpp src/cw_morse.cpp /tmp/cwkeyer.o -o /tmp/cw_bench && /tmp/cw_bench
 */
#include "cw_morse.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include <vector>
using namespace CWMorse;

static std::mt19937 rng(12345);
static double gauss() { static std::normal_distribution<double> d(0, 1); return d(rng); }

// Nivel leido (dBm) con la portadora puesta o no: K lecturas independientes de |A + n|^2 promediadas
static float level(bool key, double snrDb, int K, double floorDbm) {
    const double a = key ? std::sqrt(std::pow(10.0, snrDb / 10.0)) : 0.0;
    double p = 0;
    for (int i = 0; i < K; i++) { const double re = a + gauss() * M_SQRT1_2, im = gauss() * M_SQRT1_2; p += re * re + im * im; }
    const double dbm = floorDbm + 10.0 * std::log10(p / K + 1e-9);
    return (float)(std::round(dbm * 2.0) / 2.0);
}

// Manipulacion de un texto: vector de 0/1 por milisegundo
static std::vector<uint8_t> keying(const char* text, int wpm, double jitter) {
    std::vector<uint8_t> k;
    const double dot = 1200.0 / wpm;
    auto put = [&](bool on, double units) { int n = (int)std::lround(units * dot * (1.0 + jitter * gauss())); if (n < 1) n = 1; k.insert(k.end(), n, on); };
    put(false, 12);
    for (const char* c = text; *c; c++) {
        if (*c == ' ') { put(false, 4); continue; }             // 3 de la letra anterior + 4 = 7
        const char* p = pattern(*c);
        if (!p) continue;
        for (const char* e = p; *e; e++) { put(true, *e == '-' ? 3 : 1); if (e[1]) put(false, 1); }
        put(false, 3);
    }
    put(false, 12);
    return k;
}

static size_t lev(const std::string& a, const std::string& b) {     // distancia de edicion
    std::vector<size_t> p(b.size() + 1), q(b.size() + 1);
    for (size_t j = 0; j <= b.size(); j++) p[j] = j;
    for (size_t i = 1; i <= a.size(); i++) {
        q[0] = i;
        for (size_t j = 1; j <= b.size(); j++) q[j] = std::min({ p[j] + 1, q[j - 1] + 1, p[j - 1] + (size_t)(a[i - 1] != b[j - 1]) });
        p.swap(q);
    }
    return p[b.size()];
}

static std::string run(const std::vector<uint8_t>& k, double snr, int K, int startWpm, bool qsb) {
    Envelope env; Decoder dec;
    env.begin(); dec.begin((uint8_t)startWpm, true);
    std::string out;
    bool keyed = false;
    for (int t = 0; t < 1500; t++) env.update(level(false, snr, K, -118.0), (uint32_t)t);          // el receptor ya llevaba un rato abierto
    for (size_t i = 0; i < k.size(); i++) {
        const uint32_t now = 1500 + (uint32_t)i;
        double s = snr;
        if (qsb) s += 5.0 * std::sin(2.0 * M_PI * (double)i / 7000.0);                             // desvanecimiento lento de +-5 dB
        env.setDotMs(dec.dotLen());
        const bool on = env.update(level(k[i] != 0, s, K, -118.0), now);
        if (on != keyed) { keyed = on; if (on) dec.keyDown(now); else dec.keyUp(now - env.stretchMs()); }
        const char c = dec.tick(now);
        if (c) out += c;
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    while (!out.empty() && out.front() == ' ') out.erase(out.begin());
    return out;
}

// Caracteres que salen de dos minutos de ruido sin senal (deben ser 0)
static int falseChars(int K) {
    Envelope env; Decoder dec; env.begin(); dec.begin(20, true);
    int n = 0; bool keyed = false;
    for (uint32_t t = 0; t < 120000; t++) {
        env.setDotMs(dec.dotLen());
        const bool on = env.update(level(false, 0, K, -118.0), t);
        if (on != keyed) { keyed = on; if (on) dec.keyDown(t); else dec.keyUp(t); }
        const char c = dec.tick(t);
        if (c && c != ' ') n++;
    }
    return n;
}

int main(int argc, char** argv) {
    const char* TEXT = "CQ CQ DE EA7JRS EA7JRS IM76 K VVV TEST 599 73";
    const int K = argc > 1 ? atoi(argv[1]) : 4;
    printf("Errores por cada 100 caracteres (0 = todo bien). Lecturas promediadas por muestra: %d\n", K);
    printf("%-22s", "senal / ruido (dB)");
    const double snrs[] = { 20, 14, 12, 10, 8, 7, 6, 5 };
    for (double s : snrs) printf("%6.0f", s);
    printf("\n");
    struct Case { const char* name; int wpm; double jitter; int start; bool qsb; };
    const Case cases[] = { { "12 WPM", 12, 0, 20, false }, { "20 WPM", 20, 0, 20, false }, { "30 WPM", 30, 0, 20, false },
                           { "20 WPM, a mano (10 %)", 20, 0.10, 20, false }, { "20 WPM, QSB +-5 dB", 20, 0, 20, true } };
    double total = 0; int cells = 0;
    for (const Case& c : cases) {
        printf("%-22s", c.name);
        for (double s : snrs) {
            size_t err = 0, len = 0;
            for (int rep = 0; rep < 12; rep++) {
                const std::vector<uint8_t> k = keying(TEXT, c.wpm, c.jitter);
                err += lev(TEXT, run(k, s, K, c.start, c.qsb)); len += strlen(TEXT);
            }
            const double pct = 100.0 * (double)err / (double)len;
            total += pct; cells++;
            printf("%6.0f", pct);
        }
        printf("\n");
    }
    printf("media: %.1f   caracteres falsos en 2 min de ruido: %d\n", total / cells, falseChars(K));
    return 0;
}
