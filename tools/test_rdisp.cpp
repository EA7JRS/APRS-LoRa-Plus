/* Copyright (C) 2026 Manuel - EA7JRS
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Pruebas de la pantalla remota (src/rdisp.cpp): grabacion, dibujos con nombre, tramas repetidas, troceo en paquetes.
 *   g++ -std=c++17 -Wall -Wextra -Werror -Iinclude tools/test_rdisp.cpp src/rdisp.cpp -o /tmp/test_rdisp && /tmp/test_rdisp
 */
#include "rdisp.h"

#include <cstdio>
#include <cstring>
#include <vector>

static int fails = 0, checks = 0;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FALLO %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)

static std::vector<uint8_t> frame() {
    size_t n = 0;
    const uint8_t* f = RDISP::lastFrame(n);
    return std::vector<uint8_t>(f, f + n);
}

// Junta los paquetes de una trama como haria la pantalla remota
static std::vector<uint8_t> receive(size_t mtu, int& packets, uint8_t& id) {
    std::vector<uint8_t> out;
    uint8_t p[256];
    packets = 0;
    uint16_t parts = 0;
    while (true) {
        size_t n = RDISP::nextPacket(p, mtu);
        if (!n) break;
        id = p[0];
        const uint16_t part = (uint16_t)(p[1] | (p[2] << 8));
        parts = (uint16_t)(p[3] | (p[4] << 8));
        if (part != packets) return {};
        out.insert(out.end(), p + 5, p + n);
        packets++;
        if (packets == parts) break;
    }
    return out;
}

int main() {
    // Sin nadie mirando no se graba nada
    CHECK(!RDISP::recording());
    RDISP::frameBegin(160, 80);
    RDISP::text(2, 1, "MAIN", 1, true);
    RDISP::frameEnd(1000);
    CHECK(!RDISP::pending());

    RDISP::setWanted(true);
    CHECK(RDISP::recording());
    RDISP::setColorSource(true);

    // Trama con texto, tinta y una brujula con nombre
    RDISP::frameBegin(160, 80);
    RDISP::ink(1);
    RDISP::fillRect(0, 0, 160, 9, true);
    RDISP::text(2, 1, "87%", 1, true);
    int16_t cp[6] = {128, 41, 28, 1180, 527, 7};
    RDISP::widgetBegin(RDISP::W_COMPASS, cp, 6);
    RDISP::circle(128, 41, 28, true);
    RDISP::widgetEnd();
    RDISP::frameEnd(2000);
    CHECK(RDISP::pending());
    std::vector<uint8_t> f = frame();
    CHECK(f.size() > RDISP::HEADER);
    CHECK(f[0] == 'R' && f[1] == 'D' && f[2] == RDISP::VERSION);
    CHECK(f[3] == RDISP::F_COLOR);
    CHECK(f[4] == 160 && f[5] == 0 && f[6] == 80 && f[7] == 0);
    CHECK(f[9] == RDISP::OP_INK && f[10] == 1);
    CHECK(f[11] == RDISP::OP_FILL_RECT);
    const size_t t = 11 + 1 + 8 + 1;                            // despues del rectangulo, el texto
    CHECK(f[t] == RDISP::OP_TEXT && f[t + 5] == 1 && f[t + 6] == 1 && f[t + 7] == 3 && memcmp(&f[t + 8], "87%", 3) == 0);
    const size_t w = t + 8 + 3;
    CHECK(f[w] == RDISP::OP_WBEGIN && f[w + 1] == RDISP::W_COMPASS && f[w + 2] == 6);
    CHECK((int16_t)(f[w + 3 + 6] | (f[w + 3 + 7] << 8)) == 1180);
    CHECK(f.back() == RDISP::OP_WEND);

    // Paquetes: con un MTU pequeno salen varios y juntos dan la trama
    int packets = 0;
    uint8_t id = 0;
    std::vector<uint8_t> got = receive(23, packets, id);
    CHECK(got == f);
    CHECK(packets == (int)((f.size() + 17) / 18));
    CHECK(!RDISP::pending());

    // La misma trama no se repite hasta pasados 5 s; una distinta si (pero no antes de 200 ms)
    auto same = [&](uint32_t ms) {
        RDISP::frameBegin(160, 80);
        RDISP::ink(1);
        RDISP::fillRect(0, 0, 160, 9, true);
        RDISP::text(2, 1, "87%", 1, true);
        RDISP::widgetBegin(RDISP::W_COMPASS, cp, 6);
        RDISP::circle(128, 41, 28, true);
        RDISP::widgetEnd();
        RDISP::frameEnd(ms);
    };
    same(3000);
    CHECK(!RDISP::pending());
    same(7100);
    CHECK(RDISP::pending());
    receive(200, packets, id);
    RDISP::frameBegin(160, 80);
    RDISP::text(2, 1, "86%", 1, true);
    RDISP::frameEnd(7200);
    CHECK(!RDISP::pending());                                    // 100 ms despues: se espera a la siguiente
    RDISP::frameBegin(160, 80);
    RDISP::text(2, 1, "86%", 1, true);
    RDISP::frameEnd(7400);
    CHECK(RDISP::pending());
    receive(200, packets, id);

    // Luna sin su interior; los mapas de pixeles dentro de un dibujo con nombre no se graban
    RDISP::forceNext();
    RDISP::frameBegin(160, 80);
    int16_t mp[6] = {131, 40, 27, 999, 1759, 1};
    RDISP::widgetBegin(RDISP::W_MOON, mp, 6, nullptr, 0, false);
    for (int k = 0; k < 500; k++) RDISP::fillRect(k % 50, k / 50, 1, 1, true);
    RDISP::widgetEnd();
    int16_t sp[7] = {0, 10, 8, 8, '/', '>', 0};
    const uint16_t colors[2] = {0xF800, 0x07E0};
    const uint8_t alphas[2] = {255, 255};
    uint8_t px[32];
    memset(px, 0x12, sizeof(px));
    RDISP::widgetBegin(RDISP::W_SYMBOL, sp, 7);
    RDISP::icon4(0, 10, 8, colors, alphas, px, false);
    RDISP::widgetEnd();
    RDISP::icon4(20, 10, 8, colors, alphas, px, false);          // fuera de un dibujo con nombre, si
    RDISP::frameEnd(8000);
    f = frame();
    size_t moonEnd = RDISP::HEADER + 3 + 12 + 2;                 // WBEGIN tipo n 6 parametros largo
    CHECK(f[RDISP::HEADER] == RDISP::OP_WBEGIN && f[moonEnd] == RDISP::OP_WEND);
    const size_t sym = moonEnd + 1;
    CHECK(f[sym] == RDISP::OP_WBEGIN && f[sym + 1] == RDISP::W_SYMBOL);
    const size_t symEnd = sym + 3 + 14 + 2;
    CHECK(f[symEnd] == RDISP::OP_WEND);
    CHECK(f[symEnd + 1] == RDISP::OP_ICON4 && f[symEnd + 1 + 7] == 2);   // 2 colores usados
    CHECK(f.size() == symEnd + 1 + 8 + 2 * 3 + 32);
    receive(200, packets, id);

    // Trama demasiado larga: se corta y se marca
    RDISP::forceNext();
    RDISP::frameBegin(160, 80);
    for (int k = 0; k < 2000; k++) RDISP::text(0, 0, "ABCDEFGHIJ", 1, false);
    RDISP::frameEnd(9000);
    f = frame();
    CHECK(f.size() <= RDISP::FRAME_MAX && (f[3] & RDISP::F_TRUNC));
    receive(240, packets, id);

    // Menus antiguos y pantalla apagada
    const char* lines[3] = {"1 Messages", "", "3 Config"};
    RDISP::forceNext();
    RDISP::legacy("MENU", lines, 3, 128, 64, 10000);
    f = frame();
    CHECK(f[4] == 128 && f[6] == 64 && f[3] == RDISP::F_COLOR);
    int texts = 0;
    for (size_t k = 0; k + 1 < f.size(); k++) if (f[k] == RDISP::OP_TEXT && f[k + 5] == 1) texts++;
    CHECK(texts >= 1);
    receive(240, packets, id);
    RDISP::screenOn(false, 11000);
    f = frame();
    CHECK(RDISP::pending() && (f[3] & RDISP::F_OFF) && f.size() == RDISP::HEADER);
    receive(240, packets, id);
    RDISP::screenOn(true, 12000);

    // Al dejar de mirar se libera todo
    RDISP::setWanted(false);
    CHECK(!RDISP::recording() && !RDISP::pending());

    printf("%d comprobaciones, %d fallos\n", checks, fails);
    return fails ? 1 : 0;
}
