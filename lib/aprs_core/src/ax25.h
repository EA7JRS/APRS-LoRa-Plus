// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Manuel - EA7JRS
// aprs_fmt.c lee tambien tramas AX.25; el tracker le da texto (TNC2), asi que de ax25.h solo hacen falta estos huecos:
// con ellos, aprs_parse(0, 0, p) deja p vacio y el texto entra por aprs_parse_info. (Este fichero no es copia de aprs-core.)
#pragma once
#include <stdint.h>
static inline int  ax25_is_ui(const uint8_t* f, int len) { (void)f; (void)len; return 0; }
static inline int  ax25_addr_end(const uint8_t* f, int len) { (void)f; return len; }
static inline void ax25_get_addr(const uint8_t* f, char* out) { (void)f; out[0] = 0; }
