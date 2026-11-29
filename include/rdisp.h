/* Copyright (C) 2026 Manuel - EA7JRS
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker).
 *
 * Pantalla remota (APRS LoRa+ Display y otras): graba lo que dibujan las paginas (lienzo de PAGES_W x PAGES_H, con el color
 * de cada trazo) y lo deja en tramas binarias para mandarlas por BLE (caracteristica ...0006 del servicio de control). La
 * pantalla remota lo vuelve a dibujar a su tamano. Los dibujos con nombre (brujula, simbolo APRS, luna, cielo GNSS, bateria)
 * van entre WBEGIN y WEND con sus datos: quien los conoce los dibuja a su manera y se salta lo de dentro; quien no, pinta los
 * trazos. Formato: docs/BLE_CONTROL.md, apartado «Pantalla remota». C++ puro (sin Arduino): se prueba en el PC.
 */
#ifndef RDISP_H_
#define RDISP_H_

#include <stddef.h>
#include <stdint.h>

namespace RDISP {

    // Ordenes de la trama (cada una empieza por su codigo; enteros de 16 bits con signo, little endian)
    enum Op : uint8_t {
        OP_INK = 1,         // u8 tinta (PagesInk)
        OP_FILL_RECT = 2,   // x y w h, u8 on
        OP_RECT = 3,        // x y w h, u8 on
        OP_LINE = 4,        // x0 y0 x1 y1, u8 on
        OP_CIRCLE = 5,      // x y r, u8 on
        OP_FILL_CIRCLE = 6, // x y r, u8 on
        OP_TRIANGLE = 7,    // x0 y0 x1 y1 x2 y2, u8 on
        OP_TEXT = 8,        // x y, u8 tamano, u8 invertido, u8 largo, bytes (fuente clasica 6x8 de Adafruit GFX)
        OP_ICON4 = 9,       // x y, u8 lado, u8 sobre la tinta, u8 n colores, n x (u16 RGB565, u8 alfa), (lado*lado+1)/2 bytes
        OP_BITMAP2 = 10,    // x y, u8 ancho, u8 alto, (ancho*alto+3)/4 bytes (2 bits por pixel, colores del logo)
        OP_IMAGE565 = 11,   // x y, u8 ancho, u8 alto, ancho*alto u16
        OP_WBEGIN = 16,     // u8 tipo, u8 n, n x i16, u16 largo, bytes de datos
        OP_WEND = 17,
    };

    enum Widget : uint8_t {
        W_COMPASS = 1,      // cx cy r rumbo*10 demora*10 (-1 sin destino) flags (1 rumbo arriba, 2 norte verdadero, 4 rumbo valido)
        W_SYMBOL = 2,       // x y ancho alto tabla simbolo flags (1 sobre la tinta / seleccionado)
        W_MOON = 3,         // cx cy r iluminada*1000 elongacion*10 flags (1 creciente, 2 hemisferio sur)
        W_SKY = 4,          // cx cy r n; datos: n x (sistema, elevacion, u16 azimut, snr, usado)
        W_BATTERY = 5,      // x y ancho alto porcentaje (-1 = USB) flags
    };

    enum Flag : uint8_t { F_LIGHT = 1, F_COLOR = 2, F_OFF = 4, F_TRUNC = 8 };   // tema claro, origen a color, pantalla apagada, trama cortada

    const uint8_t MAGIC0 = 'R', MAGIC1 = 'D', VERSION = 1;
    const size_t  FRAME_MAX = 6144;     // trama mas larga; lo que no cabe se descarta (marca F_TRUNC)
    const size_t  HEADER = 9;           // 'R' 'D' version flags u16 ancho u16 alto u8 reservado

    // ---- quien mira
    void setWanted(bool on);            // suscripcion a ...0006 (con el enlace emparejado)
    bool recording();                   // hay que grabar

    // ---- grabacion (las llaman las primitivas de display.cpp y las paginas)
    void frameBegin(uint16_t width, uint16_t height);
    void frameEnd(uint32_t nowMs);      // cierra; si cambio (o toca refrescar) queda lista para enviar
    void setLight(bool light);
    void setColorSource(bool color);
    void screenOn(bool on, uint32_t nowMs);
    void ink(uint8_t i);
    void fillRect(int x, int y, int w, int h, bool on);
    void rect(int x, int y, int w, int h, bool on);
    void line(int x0, int y0, int x1, int y1, bool on);
    void circle(int x, int y, int r, bool on);
    void fillCircle(int x, int y, int r, bool on);
    void triangle(int x0, int y0, int x1, int y1, int x2, int y2, bool on);
    void text(int x, int y, const char* s, uint8_t size, bool inverted);
    void icon4(int x, int y, int size, const uint16_t* colors, const uint8_t* alphas, const uint8_t* pixels, bool onInk);
    void bitmap2(int x, int y, int w, int h, const uint8_t* data);
    void image565(int x, int y, int w, int h, const uint16_t* data);
    // keepInside = false: lo de dentro no se graba (la luna, que se pinta pixel a pixel); la pantalla remota tiene que conocer
    // ese dibujo para verlo
    void widgetBegin(uint8_t kind, const int16_t* params, uint8_t n, const uint8_t* data = nullptr, uint16_t dataLen = 0, bool keepInside = true);
    void widgetEnd();
    // Pantalla de los menus antiguos (displayShow): cabecera y lineas como una pagina
    void legacy(const char* header, const char* const* lines, uint8_t count, uint16_t width, uint16_t height, uint32_t nowMs);

    // ---- envio: paquetes de la ultima trama lista ([id u8][parte u16][partes u16] + datos)
    void   forceNext();                 // la proxima trama se manda aunque no cambie
    bool   pending();
    size_t nextPacket(uint8_t* out, size_t max);     // 0 = nada que mandar

    // ---- para las pruebas
    const uint8_t* lastFrame(size_t& length);
}

#endif
