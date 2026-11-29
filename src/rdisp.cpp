/* Copyright (C) 2026 Manuel - EA7JRS
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker).
 *
 * Pantalla remota: grabacion de lo que dibujan las paginas y troceo en paquetes BLE (ver include/rdisp.h). Los tres buffers
 * (el que se graba, el ultimo listo y el que se esta mandando) se reservan solo mientras alguien mira la pantalla.
 */
#include "rdisp.h"

#include <stdlib.h>
#include <string.h>

namespace RDISP {

    namespace {
        bool     wanted = false;
        uint8_t* rec = nullptr;         // trama que se graba
        uint8_t* ready = nullptr;       // ultima trama cerrada, esperando a mandarse
        uint8_t* sending = nullptr;     // la que se esta mandando
        size_t   recLen = 0, readyLen = 0, sendLen = 0, sendPos = 0, sendChunk = 0;
        bool     inFrame = false, recOver = false, readyFull = false;
        uint8_t  recFlags = 0, widgetDepth = 0, skipFrom = 0;   // skipFrom: nivel del dibujo cuyo interior no se graba
        uint8_t  sendId = 0;
        uint16_t sendPart = 0, sendParts = 0;
        uint32_t lastCrc = 0, lastReadyMs = 0;
        bool     haveLast = false, force = true;
        bool     light = false, colorSource = false, screenIsOn = true;

        const uint32_t MIN_GAP_MS = 200;        // como mucho 5 tramas por segundo
        const uint32_t KEEPALIVE_MS = 5000;     // la misma trama se repite cada 5 s (pantalla que se une tarde)

        uint32_t crc32(const uint8_t* d, size_t n) {
            uint32_t c = 0xFFFFFFFFu;
            for (size_t i = 0; i < n; i++) {
                c ^= d[i];
                for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
            }
            return ~c;
        }

        void freeAll() {
            free(rec); free(ready); free(sending);
            rec = ready = sending = nullptr;
            recLen = readyLen = sendLen = sendPos = 0;
            inFrame = readyFull = false;
            haveLast = false;
            force = true;
        }

        bool room(size_t n) {
            if (!inFrame || !rec || skipFrom) return false;
            if (recLen + n > FRAME_MAX) { recOver = true; return false; }
            return true;
        }
        void u8(uint8_t v) { rec[recLen++] = v; }
        void i16(int v) {
            if (v > 32767) v = 32767;
            if (v < -32768) v = -32768;
            const uint16_t u = (uint16_t)(int16_t)v;
            rec[recLen++] = (uint8_t)(u & 0xFF);
            rec[recLen++] = (uint8_t)(u >> 8);
        }
        void bytes(const uint8_t* d, size_t n) { memcpy(rec + recLen, d, n); recLen += n; }

        void shape4(uint8_t op, int a, int b, int c, int d, bool on) {
            if (!room(10)) return;
            u8(op); i16(a); i16(b); i16(c); i16(d); u8(on ? 1 : 0);
        }
        void shape3(uint8_t op, int a, int b, int c, bool on) {
            if (!room(8)) return;
            u8(op); i16(a); i16(b); i16(c); u8(on ? 1 : 0);
        }

        void closeFrame(uint32_t nowMs) {
            inFrame = false;
            if (!rec) return;
            if (recOver) rec[3] |= F_TRUNC;
            const uint32_t crc = crc32(rec, recLen);
            const bool changed = !haveLast || crc != lastCrc;
            const uint32_t since = nowMs - lastReadyMs;
            if (!force && !changed && since < KEEPALIVE_MS) return;
            if (!force && since < MIN_GAP_MS) return;           // demasiado seguidas: la siguiente pagina ya la llevara
            memcpy(ready, rec, recLen);
            readyLen = recLen;
            readyFull = true;
            lastCrc = crc;
            haveLast = true;
            lastReadyMs = nowMs;
            force = false;
        }
    }

    void setWanted(bool on) {
        if (on == wanted) { if (on) force = true; return; }
        wanted = on;
        if (!on) { freeAll(); return; }
        rec = (uint8_t*)malloc(FRAME_MAX);
        ready = (uint8_t*)malloc(FRAME_MAX);
        sending = (uint8_t*)malloc(FRAME_MAX);
        if (!rec || !ready || !sending) { wanted = false; freeAll(); return; }
        force = true;
    }

    bool recording() { return wanted && rec != nullptr; }

    void setLight(bool l) { light = l; }
    void setColorSource(bool c) { colorSource = c; }

    void screenOn(bool on, uint32_t nowMs) {
        if (on == screenIsOn) return;
        screenIsOn = on;
        if (!recording()) return;
        if (!on) {                                              // trama vacia con la marca de apagada
            frameBegin(0, 0);
            closeFrame(nowMs);
        }
        force = true;
    }

    void frameBegin(uint16_t width, uint16_t height) {
        if (!recording()) return;
        inFrame = true;
        recOver = false;
        widgetDepth = 0;
        skipFrom = 0;
        recLen = 0;
        recFlags = (light ? F_LIGHT : 0) | (colorSource ? F_COLOR : 0) | (screenIsOn ? 0 : F_OFF);
        u8(MAGIC0); u8(MAGIC1); u8(VERSION); u8(recFlags);
        rec[recLen++] = (uint8_t)(width & 0xFF); rec[recLen++] = (uint8_t)(width >> 8);
        rec[recLen++] = (uint8_t)(height & 0xFF); rec[recLen++] = (uint8_t)(height >> 8);
        u8(0);
    }

    void frameEnd(uint32_t nowMs) {
        if (!recording() || !inFrame) return;
        closeFrame(nowMs);
    }

    void ink(uint8_t i) { if (room(2)) { u8(OP_INK); u8(i); } }
    void fillRect(int x, int y, int w, int h, bool on) { shape4(OP_FILL_RECT, x, y, w, h, on); }
    void rect(int x, int y, int w, int h, bool on) { shape4(OP_RECT, x, y, w, h, on); }
    void line(int x0, int y0, int x1, int y1, bool on) { shape4(OP_LINE, x0, y0, x1, y1, on); }
    void circle(int x, int y, int r, bool on) { shape3(OP_CIRCLE, x, y, r, on); }
    void fillCircle(int x, int y, int r, bool on) { shape3(OP_FILL_CIRCLE, x, y, r, on); }

    void triangle(int x0, int y0, int x1, int y1, int x2, int y2, bool on) {
        if (!room(14)) return;
        u8(OP_TRIANGLE); i16(x0); i16(y0); i16(x1); i16(y1); i16(x2); i16(y2); u8(on ? 1 : 0);
    }

    void text(int x, int y, const char* s, uint8_t size, bool inverted) {
        if (!s) return;
        size_t n = strlen(s);
        if (n > 255) n = 255;
        if (!room(8 + n)) return;
        u8(OP_TEXT); i16(x); i16(y); u8(size); u8(inverted ? 1 : 0); u8((uint8_t)n);
        bytes((const uint8_t*)s, n);
    }

    // Los mapas de pixeles dentro de un dibujo con nombre no se mandan: la pantalla remota dibuja el suyo (simbolo APRS, luna)
    void icon4(int x, int y, int size, const uint16_t* colors, const uint8_t* alphas, const uint8_t* pixels, bool onInk) {
        if (!recording() || widgetDepth || size <= 0 || size > 64) return;
        const size_t px = ((size_t)size * size + 1) / 2;
        uint8_t used = 0;
        for (size_t k = 0; k < (size_t)size * size; k++) {
            const uint8_t v = (k & 1) ? (pixels[k >> 1] & 0x0F) : (pixels[k >> 1] >> 4);
            if (v > used) used = v;
        }
        if (!room(8 + used * 3 + px)) return;
        u8(OP_ICON4); i16(x); i16(y); u8((uint8_t)size); u8(onInk ? 1 : 0); u8(used);
        for (uint8_t k = 0; k < used; k++) {
            rec[recLen++] = (uint8_t)(colors[k] & 0xFF);
            rec[recLen++] = (uint8_t)(colors[k] >> 8);
            u8(alphas[k]);
        }
        bytes(pixels, px);
    }

    void bitmap2(int x, int y, int w, int h, const uint8_t* data) {
        if (!recording() || widgetDepth || w <= 0 || h <= 0 || w > 255 || h > 255) return;
        const size_t n = ((size_t)w * h + 3) / 4;
        if (!room(7 + n)) return;
        u8(OP_BITMAP2); i16(x); i16(y); u8((uint8_t)w); u8((uint8_t)h);
        bytes(data, n);
    }

    void image565(int x, int y, int w, int h, const uint16_t* data) {
        if (!recording() || widgetDepth || w <= 0 || h <= 0 || w > 255 || h > 255) return;
        const size_t n = (size_t)w * h * 2;
        if (!room(7 + n)) return;
        u8(OP_IMAGE565); i16(x); i16(y); u8((uint8_t)w); u8((uint8_t)h);
        for (size_t k = 0; k < (size_t)w * h; k++) { rec[recLen++] = (uint8_t)(data[k] & 0xFF); rec[recLen++] = (uint8_t)(data[k] >> 8); }
    }

    void widgetBegin(uint8_t kind, const int16_t* params, uint8_t n, const uint8_t* data, uint16_t dataLen, bool keepInside) {
        if (!inFrame || !rec) return;
        if (skipFrom) { widgetDepth++; return; }
        if (room(5 + 2 * (size_t)n + dataLen)) {
            u8(OP_WBEGIN); u8(kind); u8(n);
            for (uint8_t k = 0; k < n; k++) i16(params[k]);
            rec[recLen++] = (uint8_t)(dataLen & 0xFF); rec[recLen++] = (uint8_t)(dataLen >> 8);
            if (dataLen) bytes(data, dataLen);
        }
        widgetDepth++;
        if (!keepInside) skipFrom = widgetDepth;
    }

    void widgetEnd() {
        if (!inFrame || !rec || !widgetDepth) return;
        if (skipFrom && widgetDepth > skipFrom) { widgetDepth--; return; }
        if (skipFrom == widgetDepth) skipFrom = 0;
        widgetDepth--;
        if (room(1)) u8(OP_WEND);
    }

    void legacy(const char* header, const char* const* lines, uint8_t count, uint16_t width, uint16_t height, uint32_t nowMs) {
        if (!recording()) return;
        frameBegin(width, height);
        ink(1);                                                // INK_HEAD
        fillRect(0, 0, width, 9, true);
        text(2, 1, header, 1, true);
        ink(0);                                                // INK_TEXT
        for (uint8_t i = 0; i < count; i++) if (lines[i] && lines[i][0]) text(2, 12 + i * 10, lines[i], 1, false);
        frameEnd(nowMs);
    }

    void forceNext() { force = true; }

    bool pending() { return wanted && (sendPos < sendLen || readyFull); }

    size_t nextPacket(uint8_t* out, size_t max) {
        if (!wanted || max < 12) return 0;
        if (sendPos >= sendLen) {                               // la anterior acabo: la ultima lista, si hay
            if (!readyFull) return 0;
            memcpy(sending, ready, readyLen);
            sendLen = readyLen;
            readyFull = false;
            sendPos = 0;
            sendPart = 0;
            sendChunk = max - 5;
            sendParts = (uint16_t)((sendLen + sendChunk - 1) / sendChunk);
            if (sendParts == 0) sendParts = 1;
            sendId++;
        }
        const size_t n = (sendLen - sendPos < sendChunk) ? sendLen - sendPos : sendChunk;
        out[0] = sendId;
        out[1] = (uint8_t)(sendPart & 0xFF); out[2] = (uint8_t)(sendPart >> 8);
        out[3] = (uint8_t)(sendParts & 0xFF); out[4] = (uint8_t)(sendParts >> 8);
        sendPart++;
        memcpy(out + 5, sending + sendPos, n);
        sendPos += n;
        return n + 5;
    }

    const uint8_t* lastFrame(size_t& length) {
        length = readyFull ? readyLen : sendLen;
        return readyFull ? ready : sending;
    }
}
