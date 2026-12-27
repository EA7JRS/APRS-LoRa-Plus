/* Copyright (C) 2026 Manuel - EA7JRS
 * Morse (CW) encoder with PARIS timing. See cw_morse.h
 * Part of AIS/LoRa APRS Tracker - Manuel Canca EA7JRS (based on LoRa APRS Tracker by Ricardo Guzman CA2RXU, GPL-3.0)
 */
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "cw_morse.h"
extern "C" {
#include "cwkeyer.h"
}

namespace CWMorse {

    namespace {
        struct Entry { char c; const char* p; };
        const Entry TABLE[] = {
            {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},  {'E', "."},    {'F', "..-."}, {'G', "--."},
            {'H', "...."}, {'I', ".."},   {'J', ".---"}, {'K', "-.-"},  {'L', ".-.."}, {'M', "--"},   {'N', "-."},
            {'O', "---"},  {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"},    {'U', "..-"},
            {'V', "...-"}, {'W', ".--"},  {'X', "-..-"}, {'Y', "-.--"}, {'Z', "--.."},
            {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
            {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
            {'.', ".-.-.-"}, {',', "--..--"}, {'?', "..--.."}, {'/', "-..-."}, {'=', "-...-"}, {'+', ".-.-."},
            {'-', "-....-"}, {'@', ".--.-."}, {':', "---..."}, {'\'', ".----."}, {'(', "-.--."}, {')', "-.--.-"},
            {'"', ".-..-."}
        };
    }

    const char* pattern(char c) {
        c = (char)toupper((unsigned char)c);
        for (size_t i = 0; i < sizeof(TABLE) / sizeof(TABLE[0]); i++) if (TABLE[i].c == c) return TABLE[i].p;
        return nullptr;
    }

    char charForPattern(const char* p) {
        for (size_t i = 0; i < sizeof(TABLE) / sizeof(TABLE[0]); i++) if (strcmp(TABLE[i].p, p) == 0) return TABLE[i].c;
        return 0;
    }

    static uint8_t clampWpm(uint8_t wpm) {
        return wpm < WPM_MIN ? WPM_MIN : (wpm > WPM_MAX ? WPM_MAX : wpm);
    }

    int dashPowerDbm(int baseDbm, uint8_t index, int minDbm) {
        const int p = baseDbm - DASH_STEP_DB * (int)(index < DASHES_MAX ? index : DASHES_MAX - 1);
        return p < minDbm ? minDbm : p;
    }

    uint32_t dotMs(uint8_t wpm) {
        return 1200u / clampWpm(wpm);
    }

    uint32_t totalMs(const char* text, uint8_t wpm) {
        uint32_t dot = dotMs(wpm), units = 0;
        for (const char* t = text; *t; t++) {
            if (*t == ' ') { units += 4; continue; }                // 7 units between words: 3 of the previous letter + 4
            const char* p = pattern(*t);
            if (!p) continue;
            for (const char* e = p; *e; e++) units += (*e == '-' ? 3 : 1) + 1;   // element + 1 unit gap
            units += 2;                                                         // letter gap = 3 units in total
        }
        return units * dot;
    }

    bool send(const char* text, uint8_t wpm, const Hooks& h, uint8_t gapWpm) {
        uint32_t dot = dotMs(wpm);
        uint32_t gapDot = (gapWpm == 0 || gapWpm >= wpm) ? dot : dotMs(gapWpm);
        size_t total = strlen(text);
        if (h.progress) h.progress(h.ctx, 0, total, "", 0);
        for (size_t i = 0; text[i]; i++) {
            if (text[i] == ' ') {
                if (!h.wait(h.ctx, 4 * gapDot)) { h.key(h.ctx, false); return false; }
                if (h.progress) h.progress(h.ctx, i + 1, total, " ", 0);
                continue;
            }
            const char* p = pattern(text[i]);
            if (!p) { if (h.progress) h.progress(h.ctx, i + 1, total, "", 0); continue; }
            for (uint8_t e = 0; p[e]; e++) {
                h.key(h.ctx, true);
                bool ok = h.wait(h.ctx, (p[e] == '-' ? 3 : 1) * dot);
                h.key(h.ctx, false);
                if (!ok) return false;
                if (p[e + 1] != 0) {                            // gap inside the letter (the last one is counted in the letter gap)
                    if (!h.wait(h.ctx, dot)) return false;
                } else {
                    if (h.progress) h.progress(h.ctx, i + 1, total, p, e + 1);   // key is up: time to redraw the screen
                    if (!h.wait(h.ctx, 3 * gapDot)) return false;
                }
            }
        }
        return true;
    }


    // ---- Keyer --------------------------------------------------------------------------------------------------------------

    void Keyer::begin(uint8_t wpm, KeyerMode m, int weight10, bool acs) {
        if (weight10 < WEIGHT_MIN || weight10 > WEIGHT_MAX) weight10 = WEIGHT_STD;
        cwkeyer_config(m == KEYER_IAMBIC_B ? CWK_IAMBIC_B : CWK_IAMBIC_A, wpm, weight10);
        cwkeyer_acs(acs ? 1 : 0);
        cwkeyer_reset();
        last = 0; started = false;
    }

    bool Keyer::update(uint32_t now, bool dit, bool dah) {
        uint32_t ms = started ? now - last : 0;
        if (ms > 50) ms = 50;                               // a stalled loop does not swallow elements whole
        last = now; started = true;
        return cwkeyer_tick(ms, dit ? 1 : 0, dah ? 1 : 0) != 0;
    }

    // ---- Decoder ------------------------------------------------------------------------------------------------------------

    void Decoder::begin(uint8_t wpm, bool adapt) {
        unit = dotMs(wpm); dotAvg = unit; dashAvg = 3u * unit;
        down = false; downAt = upAt = 0; spacePending = false; len = 0; pat[0] = 0; adaptive = adapt;
        histN = histAt = 0; qHead = qTail = 0;
    }

    uint8_t Decoder::wpm() const { return (uint8_t)(1200u / (unit ? unit : 1)); }
    uint32_t Decoder::dotLen() const { return dotAvg; }
    uint32_t Decoder::dashLen() const { return dashAvg; }

    void Decoder::push(char c) {
        const uint8_t next = (uint8_t)((qTail + 1) % sizeof(queue));
        if (next == qHead) return;                              // llena: no cabe (no pasa con MAX_EL elementos)
        queue[qTail] = c; qTail = next;
    }

    // Punto y raya a partir de las ultimas duraciones. Con las dos clases a la vista (la mas larga casi el doble de la mas corta) se
    // parten por la media geometrica y cada una da su media; con una sola, se arrima a la que tenga mas cerca.
    void Decoder::learn(uint32_t d) {
        if (d > dashAvg * 2 && d > dotAvg * 6) return;          // larguisima (portadora, manipulador atascado): no desajusta nada
        hist[histAt] = (uint16_t)(d > 65535u ? 65535u : d);
        histAt = (uint8_t)((histAt + 1) % HIST);
        if (histN < HIST) histN++;
        uint32_t lo = 0xFFFFFFFFu, hi = 0;
        for (uint8_t i = 0; i < histN; i++) { if (hist[i] < lo) lo = hist[i]; if (hist[i] > hi) hi = hist[i]; }
        if (hi * 10u >= lo * 18u) {
            uint32_t dots = 0, dashes = 0, nDot = 0, nDash = 0;
            for (uint8_t i = 0; i < histN; i++) {
                if ((uint32_t)hist[i] * hist[i] < lo * hi) { dots += hist[i]; nDot++; } else { dashes += hist[i]; nDash++; }
            }
            if (nDot)  dotAvg  = (dotAvg + 3u * (dots / nDot)) / 4u;
            if (nDash) dashAvg = (dashAvg + 3u * (dashes / nDash)) / 4u;
        } else if (d * d < dotAvg * dashAvg) {
            dotAvg = (dotAvg * 7u + d * 3u) / 10u;
        } else {
            dashAvg = (dashAvg * 7u + d * 3u) / 10u;
        }
        const uint32_t lowest = 1200u / WPM_MAX, highest = 1200u / WPM_MIN;
        if (dotAvg < lowest)  dotAvg = lowest;
        if (dotAvg > highest) dotAvg = highest;
        if (dashAvg < dotAvg * 2u) dashAvg = dotAvg * 2u;      // la raya se mantiene en una banda razonable alrededor del punto
        if (dashAvg > dotAvg * 5u) dashAvg = dotAvg * 5u;
        unit = dotAvg;                                          // la velocidad (WPM) se deriva del punto
    }

    void Decoder::preview() {                                   // lo que se ve mientras llega la letra (lo definitivo, al acabarla)
        const uint32_t split = (dotAvg + dashAvg) / 2u;
        uint8_t from = 0;
        for (uint8_t i = 1; i < len; i++) if ((uint32_t)gap[i] >= dotAvg * 2u) from = i;      // solo la ultima letra del grupo
        uint8_t n = 0;
        for (uint8_t i = from; i < len && n < sizeof(pat) - 1; i++) pat[n++] = dur[i] >= split ? '-' : '.';
        pat[n] = 0;
    }

    void Decoder::keyDown(uint32_t now) { if (!down) { down = true; downAt = now; } }

    void Decoder::keyUp(uint32_t now) {
        if (!down) return;
        down = false;
        uint32_t d = now - downAt;
        if (d < 12) return;                                     // rebote de contacto o pico de ruido (< 12 ms; un punto a 40 WPM dura 30 ms)
        if (adaptive && 3u * d < dotAvg) return;                // pico de ruido muy corto para esta velocidad: ningun elemento real baja de 1/3 de punto (evita que el CW lento aprenda "puntos" falsos)
        const uint32_t before = len ? downAt - upAt : 0;
        upAt = now;
        if (d > 2000u && d > dashAvg * 4u) { len = 0; pat[0] = 0; return; }    // portadora sostenida: no es una letra
        if (len == MAX_EL) finish();                            // sin sitio: se cierra lo que hay
        dur[len] = (uint16_t)(d > 65535u ? 65535u : d);
        gap[len] = (uint16_t)(before > 65535u ? 65535u : before);
        len++;
        if (adaptive) learn(d);
        preview();
    }

    // La letra ha acabado: los elementos pasan a puntos y rayas con lo que ya se sabe de la velocidad, y si en el grupo hay huecos
    // de letra (2 puntos o mas) o de palabra (5 o mas) se parte por ellos.
    void Decoder::finish() {
        const uint32_t split = adaptive ? (dotAvg + dashAvg) / 2u : unit * 2u;
        char p[10]; uint8_t n = 0;
        for (uint8_t i = 0; i < len; i++) {
            if (i > 0 && (uint32_t)gap[i] >= dotAvg * 2u) {
                p[n] = 0; const char c = n ? charForPattern(p) : 0; push(c ? c : '*'); n = 0;
                if ((uint32_t)gap[i] >= dotAvg * 5u) push(' ');
            }
            if (n < sizeof(p) - 1) p[n++] = dur[i] >= split ? '-' : '.';
        }
        if (n) { p[n] = 0; const char c = charForPattern(p); push(c ? c : '*'); }
        len = 0; pat[0] = 0;
    }

    char Decoder::tick(uint32_t now) {
        if (qHead != qTail) { const char c = queue[qHead]; qHead = (uint8_t)((qHead + 1) % sizeof(queue)); return c; }
        if (down) return 0;
        uint32_t quiet = now - upAt;
        if (len > 0 && quiet >= unit * 5 / 2) {                  // 2.5 units: letter complete
            finish();
            spacePending = true;
            const char c = queue[qHead]; qHead = (uint8_t)((qHead + 1) % sizeof(queue));
            return c;
        }
        if (len == 0 && spacePending && quiet >= unit * 11 / 2) {     // 5.5 units: word gap
            spacePending = false;
            return ' ';
        }
        return 0;
    }


    // ---- Envelope -----------------------------------------------------------------------------------------------------------

    void Envelope::begin() {
        smooth = noiseDb = peakDb = 0; dtAvg = 1.0f; head = count = 0; last = clock = changeAt = 0;
        winMs = 30; holdMs = 10; on = raw = false; init = false;
    }

    void Envelope::setDotMs(uint32_t dot) {
        uint32_t w = dot / 3u, h = dot / 6u;
        winMs  = (uint16_t)(w < 4u ? 4u : (w > 60u ? 60u : w));
        holdMs = (uint16_t)(h < 3u ? 3u : (h > 15u ? 15u : h));
    }

    // En potencia, a 3 decimas del camino entre el ruido y la senal. Mas arriba se pierde la senal en cuanto se desvanece unos dB;
    // mas abajo, cada elemento se alarga (la media tarda en subir y en bajar) y las letras se pegan. Medido con tools/cw_rx_bench.cpp.
    float Envelope::threshold() const {
        const float n = powf(10.0f, noiseDb / 10.0f), s = powf(10.0f, peakDb / 10.0f);
        return 10.0f * log10f(n + (s - n) * 0.3f);
    }

    bool Envelope::update(float rssi) { return update(rssi, clock + 1u); }

    bool Envelope::update(float rssi, uint32_t now) {
        float dt = init ? (float)(now - last) : 1.0f;
        if (dt < 0.0f) dt = 0.0f;
        if (dt > 50.0f) dt = 50.0f;
        last = clock = now;
        dtAvg += 0.05f * ((dt < 0.2f ? 0.2f : dt) - dtAvg);
        ring[head] = powf(10.0f, rssi / 10.0f + 12.0f);          // potencia (referida a -120 dBm, para no ir a numeros diminutos)
        head = (uint8_t)((head + 1) % RING);
        if (count < RING) count++;
        int n = (int)((float)winMs / dtAvg + 0.5f);
        if (n < 1) n = 1;
        if (n > count) n = count;
        float sum = 0;
        for (int i = 1; i <= n; i++) sum += ring[(uint8_t)((head + RING - i) % RING)];
        smooth = 10.0f * log10f(sum / (float)n + 1e-9f) - 120.0f;
        if (!init) { noiseDb = peakDb = smooth; init = true; return false; }
        // suelo de ruido: baja en decimas de segundo, sube muy despacio; pico: sube enseguida y decae en un par de segundos (QSB)
        if (smooth < noiseDb) noiseDb += (dt / (dt + 150.0f))  * (smooth - noiseDb);
        else                  noiseDb += (dt / (dt + 6000.0f)) * (smooth - noiseDb);
        const float fallTau = winMs > 25u ? (float)winMs * 100.0f : 2500.0f;   // CW lento (<~16 WPM): el pico decae mas despacio para que el umbral no baje en los huecos largos y el ruido no cuele elementos
        if (smooth > peakDb)  peakDb  += (dt / (dt + 15.0f))    * (smooth - peakDb);
        else                  peakDb  += (dt / (dt + fallTau))  * (smooth - peakDb);
        if (peakDb < noiseDb) peakDb = noiseDb;
        if (!valid()) { on = raw = false; return false; }
        const float thr = threshold(), hyst = 0.5f;
        const bool was = raw;
        if (!raw && smooth > thr + hyst) raw = true;
        else if (raw && smooth < thr - hyst) raw = false;
        if (raw != was) changeAt = now;
        if (raw != on && now - changeAt >= holdMs) on = raw;     // el cambio vale cuando se ha sostenido: igual en los dos flancos
        return on;
    }

    // ---- CentreSearch -------------------------------------------------------------------------------------------------------

    void CentreSearch::begin(int stepHz, int spanHz, uint32_t idleMs) {
        step = stepHz < 250 ? 250 : stepHz;
        int each = spanHz / step; if (each < 1) each = 1;
        steps = 1 + 2 * each; if (steps > MAX_STEPS) steps = MAX_STEPS;
        idle = idleMs; offset = held = 0; idx = 0; sweep = false; started = false; lastSignal = stepAt = 0; sm = -150.0f;
    }

    void CentreSearch::enter(int i, uint32_t now) {
        idx = i; offset = stepOffset(i); stepAt = now; maxDb[i] = -200.0f; minDb[i] = 200.0f; sm = -150.0f;
    }

    // End of a round: the noise is the middle one of the steps' lowest levels; among the steps with a keyed signal the
    // strongest wins, and the receiver goes to the middle of the steps that heard it within 6 dB (the filter is three steps wide)
    void CentreSearch::finish(uint32_t now) {
        float lows[MAX_STEPS];
        for (int i = 0; i < steps; i++) lows[i] = minDb[i];
        for (int i = 1; i < steps; i++) { const float v = lows[i]; int j = i; while (j > 0 && lows[j - 1] > v) { lows[j] = lows[j - 1]; j--; } lows[j] = v; }
        const float noise = lows[steps / 2];
        int best = -1;
        for (int i = 0; i < steps; i++) {
            if (maxDb[i] - noise < MIN_OVER_NOISE_DB || maxDb[i] - minDb[i] < MIN_SWING_DB) continue;
            if (best < 0 || maxDb[i] > maxDb[best]) best = i;
        }
        if (best < 0) { enter(0, now); return; }                    // nothing: another round
        long sum = 0; int n = 0;
        const int at = stepOffset(best);
        for (int i = 0; i < steps; i++) {
            const int o = stepOffset(i);
            if (o < at - 2 * step || o > at + 2 * step) continue;
            if (maxDb[i] >= maxDb[best] - 6.0f && maxDb[i] - minDb[i] >= MIN_SWING_DB) { sum += o; n++; }
        }
        held = offset = n ? (int)(sum / n) : at;
        sweep = false; lastSignal = now;                            // stays there for idleMs at least
    }

    int CentreSearch::update(float levelDbm, uint32_t nowMs, bool signal) {
        if (!started) { started = true; lastSignal = nowMs; }
        if (!sweep) {
            if (signal) lastSignal = nowMs;
            else if (nowMs - lastSignal >= idle) { sweep = true; enter(0, nowMs); }
            return offset;
        }
        const uint32_t in = nowMs - stepAt;
        if (in >= SETTLE_MS) {                                      // the first readings after moving are the synthesiser settling
            sm = sm < -140.0f ? levelDbm : sm + (levelDbm - sm) * 0.125f;
            if (in >= SETTLE_MS + 20) { if (sm > maxDb[idx]) maxDb[idx] = sm; if (sm < minDb[idx]) minDb[idx] = sm; }
        }
        if (in >= DWELL_MS) { if (idx + 1 < steps) enter(idx + 1, nowMs); else finish(nowMs); }
        return offset;
    }

}
