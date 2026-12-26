// Prueba en PC del codificador/decodificador CW (include/cw_morse.h):
//   g++ -std=c++17 -O2 -Wall -Wextra -Werror -Iinclude tools/test_cw.cpp src/cw_morse.cpp -o /tmp/test_cw && /tmp/test_cw
// Copyright (c) 2026 Manuel - EA7JRS
#include "cw_morse.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <cstdint>
#include <cstdlib>

using namespace CWMorse;
static int fails = 0;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s (line %d)\n", msg, __LINE__); fails++; } } while (0)

// Reproduce un texto en CW a wpm, con peso de raya (dashUnits, 3.0 = perfecto) y jitter (±ms), y lo pasa por el decodificador.
// Devuelve el texto decodificado. letterGapU/wordGapU permiten simular Farnsworth (espacios mas largos).
static std::string playAndDecode(const char* text, uint8_t wpm, float dashUnits, int jitter,
                                 float letterGapU = 3.0f, float wordGapU = 7.0f, bool adaptive = true) {
    Decoder dec;
    dec.begin(wpm, adaptive);
    const uint32_t unit = dotMs(wpm);
    std::string out;
    uint32_t t = 0;
    auto run = [&](uint32_t until) {                 // avanza el reloj 1 ms y recoge caracteres
        while (t < until) { t++; char c = dec.tick(t); if (c) out += c; }
    };
    auto jit = [&](uint32_t base) -> uint32_t {
        if (jitter <= 0) return base;
        int d = (int)(rand() % (2 * jitter + 1)) - jitter;
        long v = (long)base + d; return v < 1 ? 1 : (uint32_t)v;
    };
    bool firstWord = true;
    for (const char* p = text; *p; ++p) {
        if (*p == ' ') { run(t + (uint32_t)(wordGapU * unit)); firstWord = true; continue; }
        if (!firstWord) run(t + (uint32_t)(letterGapU * unit));
        firstWord = false;
        const char* pat = pattern(*p);
        if (!pat) continue;
        for (const char* e = pat; *e; ++e) {
            uint32_t dur = (*e == '-') ? jit((uint32_t)(dashUnits * unit)) : jit(unit);
            dec.keyDown(t);
            run(t + dur);
            dec.keyUp(t);
            if (e[1]) run(t + jit(unit));            // hueco entre elementos (1 unidad)
        }
    }
    run(t + 8 * unit);                               // silencio final para cerrar letra y palabra
    while (!out.empty() && out.back() == ' ') out.pop_back();   // el ultimo hueco emite un espacio: se descarta
    return out;
}

int main() {
    // --- codificador / tablas ---
    CHECK(strcmp(pattern('A'), ".-") == 0, "pattern A");
    CHECK(strcmp(pattern('5'), ".....") == 0, "pattern 5");
    CHECK(charForPattern(".-") == 'A', "charForPattern A");
    CHECK(charForPattern("-...") == 'B', "charForPattern B");
    CHECK(pattern(' ') == nullptr, "space has no pattern");
    CHECK(dotMs(20) == 60, "dotMs 20wpm = 60ms");

    // --- decodificador, timing perfecto a varias velocidades ---
    for (uint8_t w : {12, 20, 30}) {
        std::string r = playAndDecode("CQ DE EA7JRS", w, 3.0f, 0);
        char buf[64]; snprintf(buf, sizeof(buf), "decode perfect %u wpm (got '%s')", w, r.c_str());
        CHECK(r == "CQ DE EA7JRS", buf);
    }

    // --- fist pesado: rayas largas (3.6 unidades) y jitter; la division adaptativa debe seguir acertando ---
    {
        std::string r = playAndDecode("PARIS CODEX", 18, 3.6f, 4);
        char buf[96]; snprintf(buf, sizeof(buf), "decode heavy dashes + jitter (got '%s')", r.c_str());
        CHECK(r == "PARIS CODEX", buf);
    }
    // --- fist ligero: rayas cortas (2.5 unidades) ---
    {
        std::string r = playAndDecode("TEST DE K", 15, 2.5f, 3);
        char buf[96]; snprintf(buf, sizeof(buf), "decode light dashes (got '%s')", r.c_str());
        CHECK(r == "TEST DE K", buf);
    }
    // --- Farnsworth: caracteres rapidos, espacios largos ---
    {
        std::string r = playAndDecode("HELLO", 25, 3.0f, 0, 5.0f, 11.0f);
        char buf[96]; snprintf(buf, sizeof(buf), "decode Farnsworth spacing (got '%s')", r.c_str());
        CHECK(r == "HELLO", buf);
    }
    // --- el decodificador sigue una velocidad distinta de la inicial (empieza a 10, señal a 22 wpm) ---
    {
        Decoder dec; dec.begin(16, true);               // arranca a 16 wpm; la señal va a 24 (mismatch realista de 1,5x)
        const uint32_t unit = dotMs(24);
        uint32_t t = 0; std::string out;
        auto run = [&](uint32_t until){ while (t < until){ t++; char c = dec.tick(t); if (c) out += c; } };
        const char* text = "CQ CQ TEST PARIS";          // palabras con puntos y rayas para converger pronto
        bool fw = true;
        for (const char* p = text; *p; ++p) {
            if (*p == ' ') { run(t + 7 * unit); fw = true; continue; }
            if (!fw) run(t + 3 * unit);
            fw = false;
            for (const char* e = pattern(*p); *e; ++e) {
                uint32_t dur = (*e == '-') ? 3 * unit : unit;
                dec.keyDown(t); run(t + dur); dec.keyUp(t);
                if (e[1]) run(t + unit);
            }
        }
        run(t + 8 * unit);
        while (!out.empty() && out.back() == ' ') out.pop_back();
        bool near = dec.wpm() >= 20 && dec.wpm() <= 28;
        char buf[128]; snprintf(buf, sizeof(buf), "adaptive speed tracking 16->24 wpm (got %u wpm, '%s')", dec.wpm(), out.c_str());
        CHECK(near, buf);
        bool endsParis = out.size() >= 5 && out.compare(out.size() - 5, 5, "PARIS") == 0;
        char buf2[128]; snprintf(buf2, sizeof(buf2), "adaptive run ends in PARIS after converging (got '%s')", out.c_str());
        CHECK(endsParis, buf2);
    }
    // --- modo no adaptativo: comportamiento clasico (umbral fijo 2 unidades) con timing perfecto ---
    {
        std::string r = playAndDecode("ABC", 20, 3.0f, 0, 3.0f, 7.0f, false);
        char buf[64]; snprintf(buf, sizeof(buf), "non-adaptive perfect (got '%s')", r.c_str());
        CHECK(r == "ABC", buf);
    }

    // --- la estacion va mas despacio de lo esperado (12 WPM, se arranca a 20): bien desde la primera letra ---
    {
        std::string r = playAndDecode("CQ DE EA7JRS", 12, 3.0f, 0, 3.0f, 7.0f, true);
        Decoder dec; dec.begin(20, true);
        const uint32_t unit = dotMs(12); uint32_t t = 0; std::string out;
        auto run = [&](uint32_t until){ while (t < until){ t++; char c = dec.tick(t); if (c) out += c; } };
        bool fw = true;
        for (const char* p = "CQ DE EA7JRS"; *p; ++p) {
            if (*p == ' ') { run(t + 7 * unit); fw = true; continue; }
            if (!fw) run(t + 3 * unit);
            fw = false;
            for (const char* e = pattern(*p); *e; ++e) { dec.keyDown(t); run(t + (*e == '-' ? 3 : 1) * unit); dec.keyUp(t); if (e[1]) run(t + unit); }
        }
        run(t + 8 * unit);
        while (!out.empty() && out.back() == ' ') out.pop_back();
        char buf[128]; snprintf(buf, sizeof(buf), "slower than expected, right from the first letter (got '%s')", out.c_str());
        CHECK(out == "CQ DE EA7JRS" && r == "CQ DE EA7JRS", buf);
    }
    // --- la estacion va mas deprisa (30 WPM, se arranca a 15): las letras que se pegan al principio se separan por sus huecos ---
    {
        Decoder dec; dec.begin(15, true);
        const uint32_t unit = dotMs(30); uint32_t t = 0; std::string out;
        auto run = [&](uint32_t until){ while (t < until){ t++; char c = dec.tick(t); if (c) out += c; } };
        bool fw = true;
        for (const char* p = "CQ TEST EA7JRS"; *p; ++p) {
            if (*p == ' ') { run(t + 7 * unit); fw = true; continue; }
            if (!fw) run(t + 3 * unit);
            fw = false;
            for (const char* e = pattern(*p); *e; ++e) { dec.keyDown(t); run(t + (*e == '-' ? 3 : 1) * unit); dec.keyUp(t); if (e[1]) run(t + unit); }
        }
        run(t + 600);
        while (!out.empty() && out.back() == ' ') out.pop_back();
        char buf[128]; snprintf(buf, sizeof(buf), "faster than expected: merged letters are split again (got '%s')", out.c_str());
        CHECK(out == "CQ TEST EA7JRS", buf);
    }
    // --- una portadora sostenida no es una letra, y no desajusta la velocidad ---
    {
        Decoder dec; dec.begin(20, true);
        uint32_t t = 0; std::string out;
        auto run = [&](uint32_t until){ while (t < until){ t++; char c = dec.tick(t); if (c) out += c; } };
        dec.keyDown(t); run(t + 5000); dec.keyUp(t); run(t + 1000);
        char buf[96]; snprintf(buf, sizeof(buf), "steady carrier gives no letter (got '%s', %u wpm)", out.c_str(), dec.wpm());
        CHECK(out.find_first_not_of(' ') == std::string::npos && dec.wpm() == 20, buf);
    }
    // --- detector de envolvente: una senal limpia de 20 dB conserva la duracion de cada elemento; el ruido solo no da nada ---
    {
        Envelope env; env.begin(); env.setDotMs(60);
        uint32_t t = 0, downAt = 0, sum = 0; int marks = 0; bool keyed = false, falseKey = false;
        auto feed = [&](float dbm, uint32_t ms) {
            for (uint32_t i = 0; i < ms; i++, t++) {
                const bool on = env.update(dbm + (float)((t * 7919u) % 5u) * 0.5f - 1.0f, t);         // +-1 dB de rizado
                if (on != keyed) { keyed = on; if (on) downAt = t; else { sum += t - env.stretchMs() - downAt; marks++; } }
            }
        };
        feed(-118.0f, 3000);
        falseKey = keyed || marks > 0;
        for (int i = 0; i < 20; i++) { feed(-98.0f, 60); feed(-118.0f, 60); }
        feed(-118.0f, 300);
        const uint32_t avg = marks ? sum / (uint32_t)marks : 0;
        char buf[128]; snprintf(buf, sizeof(buf), "envelope: 20 dots of 60 ms (got %d marks of %u ms on average, noise keyed: %d)", marks, avg, falseKey ? 1 : 0);
        CHECK(!falseKey && marks == 20 && avg >= 54 && avg <= 66, buf);
        CHECK(env.valid() && env.peak() - env.noise() > 15.0f, "envelope: signal to noise of a 20 dB signal");
    }

    // --- manipulador yambico comun (aprs-core): peso de la raya, espaciado automatico y lo que sale se decodifica ---
    {
        auto keyed = [](int weight10, bool acs, const std::vector<std::pair<int, int>>& paddles, uint32_t totalMs, std::vector<uint32_t>& marks, std::vector<uint32_t>& gaps) {
            Keyer k; k.begin(20, KEYER_IAMBIC_B, weight10, acs);                 // punto de 60 ms
            Decoder dec; dec.begin(20, false);
            std::string out; bool on = false; uint32_t edge = 0, at = 0; size_t i = 0;
            for (uint32_t t = 0; t < totalMs; t++) {
                while (i + 1 < paddles.size() && t >= at + (uint32_t)paddles[i].second) { at += (uint32_t)paddles[i].second; i++; }
                const int p = (i < paddles.size() && t < at + (uint32_t)paddles[i].second) ? paddles[i].first : 0;
                const bool o = k.update(t, (p & 1) != 0, (p & 2) != 0);
                if (o != on) { if (on) marks.push_back(t - edge); else if (edge) gaps.push_back(t - edge); on = o; edge = t; if (o) dec.keyDown(t); else dec.keyUp(t); }
                const char c = dec.tick(t); if (c) out += c;
            }
            while (!out.empty() && out.back() == ' ') out.pop_back();
            return out;
        };
        std::vector<uint32_t> m, g;
        std::string r = keyed(30, false, {{2, 500}}, 1500, m, g);               // raya mantenida 0,5 s: tres rayas de 180 ms
        char buf[160]; snprintf(buf, sizeof(buf), "shared keyer: standard weight, dashes of 180 ms (got '%s', %u marks, first %u ms)", r.c_str(), (unsigned)m.size(), m.empty() ? 0u : m[0]);
        CHECK(r == "O" && m.size() == 3 && m[0] >= 178 && m[0] <= 182, buf);
        m.clear(); g.clear();
        r = keyed(40, false, {{2, 100}, {0, 400}, {1, 30}}, 1500, m, g);       // peso 4,0: raya de 240 ms; el punto y el espacio no cambian
        snprintf(buf, sizeof(buf), "shared keyer: weight 4.0 stretches only the dash (got '%s', %u and %u ms)", r.c_str(), m.size() > 0 ? m[0] : 0u, m.size() > 1 ? m[1] : 0u);
        CHECK(m.size() == 2 && m[0] >= 238 && m[0] <= 242 && m[1] >= 58 && m[1] <= 62, buf);
        m.clear(); g.clear();
        r = keyed(30, false, {{1, 30}, {0, 110}, {2, 30}}, 1500, m, g);         // punto y, 80 ms despues de acabar, raya: sin ACS, "A"
        std::string r2; { std::vector<uint32_t> m2, g2; r2 = keyed(30, true, {{1, 30}, {0, 110}, {2, 30}}, 1500, m2, g2);        // con ACS: dos letras, "ET"
            snprintf(buf, sizeof(buf), "shared keyer: auto character spacing holds the new letter for 3 dots (got '%s' and '%s', gap %u ms)", r.c_str(), r2.c_str(), g2.empty() ? 0u : g2[0]);
            CHECK(r == "A" && r2 == "ET" && !g2.empty() && g2[0] >= 178 && g2[0] <= 184, buf); }
    }

    // --- busqueda de centro: una estacion manipulando a +4 kHz se encuentra; una portadora fija no; en el centro no se busca ---
    {
        // nivel que da el receptor escuchando en `rx` (Hz): filtro de 4,8 kHz, ruido a -118 dBm con 1 dB de rizado
        auto level = [](int rx, int sigHz, bool keyDown, uint32_t t) {
            const bool in = rx - sigHz < 2400 && sigHz - rx < 2400;
            return (in && keyDown ? -100.0f : -118.0f) + (float)((t * 7919u) % 5u) * 0.5f - 1.0f;
        };
        auto dots = [](uint32_t t) { return (t / 60u) % 2u == 0u; };                       // puntos de 60 ms seguidos
        CentreSearch cs; cs.begin();
        int off = 0; bool everSwept = false;
        for (uint32_t t = 0; t < 40000; t++) { off = cs.update(level(off, 4000, dots(t), t), t, false); if (cs.sweeping()) everSwept = true; }
        char buf[160]; snprintf(buf, sizeof(buf), "centre search: keyed signal at +4 kHz found (held at %d Hz, sweeping %d)", cs.heldHz(), cs.sweeping() ? 1 : 0);
        CHECK(everSwept && cs.heldHz() >= 3250 && cs.heldHz() <= 4750, buf);
        cs.begin(); off = 0; bool heldOff = false;
        for (uint32_t t = 0; t < 40000; t++) { off = cs.update(level(off, -3000, true, t), t, false); if (!cs.sweeping() && t > 16000) heldOff = true; }
        CHECK(!heldOff && cs.heldHz() == 0, "centre search: a steady carrier is not taken for a station");
        cs.begin(); off = 0; bool moved = false;
        for (uint32_t t = 0; t < 40000; t++) { off = cs.update(level(off, 0, dots(t), t), t, dots(t)); if (off != 0 || cs.sweeping()) moved = true; }
        CHECK(!moved, "centre search: with a station on the frequency it does not move");
        cs.begin(); off = 0; int maxOff = 0, minOff = 0;
        for (uint32_t t = 0; t < 40000; t++) { off = cs.update(level(off, 50000, false, t), t, false); if (off > maxOff) maxOff = off; if (off < minOff) minOff = off; }
        snprintf(buf, sizeof(buf), "centre search: with nothing on the air it covers +-6 kHz and holds nowhere (%d..%d Hz)", minOff, maxOff);
        CHECK(maxOff == 6000 && minOff == -6000 && cs.heldHz() == 0 && cs.sweeping(), buf);
    }

    // --- rayas de potencia escalonada de la baliza CW: 10 dB menos cada una, nunca por debajo del minimo del chip ---
    CHECK(CWMorse::dashPowerDbm(22, 0, -9) == 22 && CWMorse::dashPowerDbm(22, 1, -9) == 12 && CWMorse::dashPowerDbm(22, 2, -9) == 2 && CWMorse::dashPowerDbm(22, 3, -9) == -8, "stepped dashes from 22 dBm");
    CHECK(CWMorse::dashPowerDbm(17, 3, -9) == -9 && CWMorse::dashPowerDbm(5, 2, -9) == -9 && CWMorse::dashPowerDbm(17, 2, 2) == 2, "stepped dashes clamp to the chip minimum");
    CHECK(CWMorse::dashPowerDbm(22, 9, -9) == -8, "stepped dashes: index past the last one");

    if (fails == 0) printf("All CW tests passed\n");
    else printf("%d CW test(s) FAILED\n", fails);
    return fails ? 1 : 0;
}
