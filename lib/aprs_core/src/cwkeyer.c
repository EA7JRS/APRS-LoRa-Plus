// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Manuel - EA7JRS
// WaveX+ DM-32: Internal CW Iambic A/B keyer state machine.
#include "cwkeyer.h"

enum { ST_IDLE = 0, ST_DIT, ST_DAH, ST_SPACE };

static uint8_t  k_mode = CWK_STRAIGHT;
static uint16_t k_dit_ms = 80;		// 15 WPM default (1200 / 15)
static uint8_t  k_weight10 = 30;	// EA7JRS: dash/dot ratio in tenths (30 = 3:1)
static uint8_t  k_st = ST_IDLE;
static uint8_t  k_last = 0;		// 1 = dit, 2 = dah
static uint8_t  k_mem_dit, k_mem_dah;
static uint32_t k_rem;
static uint8_t  k_acs;			// EA7JRS: auto character spacing (hold a new character off until a 3-dit space)
static uint32_t k_gap = 60000;		// EA7JRS: ms since the last element ended (large at rest: the first element is not held)
void cwkeyer_acs(int on) { k_acs = on != 0; }

void cwkeyer_config(int mode, int wpm, int weight10)
{
	k_mode = (uint8_t)((mode >= 0 && mode <= 2) ? mode : CWK_STRAIGHT);
	if (wpm < 5) wpm = 5;
	if (wpm > 45) wpm = 45;
	k_dit_ms = (uint16_t)(1200 / wpm);
	if (weight10 < 20) weight10 = 20;		// EA7JRS: keep the dash sane (2.0..5.0)
	if (weight10 > 50) weight10 = 50;
	k_weight10 = (uint8_t)weight10;
}

void cwkeyer_reset(void)
{
	k_st = ST_IDLE;
	k_last = 0;
	k_mem_dit = 0;
	k_mem_dah = 0;
	k_rem = 0;
	k_gap = 60000;		// EA7JRS: no ACS hold on the first element after a reset
}

static void start_el(int el)
{
	k_last = (uint8_t)el;
	k_st = (uint8_t)(el == 1 ? ST_DIT : ST_DAH);
	k_rem = (uint32_t)(el == 1 ? k_dit_ms : (uint32_t)k_dit_ms * k_weight10 / 10u);	// EA7JRS: dash = dot * weight
	if (el == 1) k_mem_dit = 0; else k_mem_dah = 0;
}

int cwkeyer_tick(uint32_t ms, int dit_down, int dah_down)
{
	if (k_mode == CWK_STRAIGHT) {
		cwkeyer_reset();
		return (dit_down || dah_down) ? 1 : 0;
	}

	if (k_st != ST_DIT && k_st != ST_DAH && k_gap < 60000) k_gap += ms;	// EA7JRS: time since the last element ended (ACS)

	// Iambic B: the opposite paddle pressed during an element, or either one during the space after it, is remembered:
	// a squeeze let go gets one more, opposite element. Iambic A: only the paddles still held when the space ends count
	// (as the app's keyer, Cw.kt)
	if (k_mode == CWK_IAMBIC_B && (k_st == ST_DIT || k_st == ST_DAH)) {
		if (dit_down && k_st == ST_DAH) k_mem_dit = 1;
		if (dah_down && k_st == ST_DIT) k_mem_dah = 1;
	} else if (k_st == ST_SPACE && k_mode == CWK_IAMBIC_B) {
		if (dit_down) k_mem_dit = 1;
		if (dah_down) k_mem_dah = 1;
	}

	if (k_st != ST_IDLE) {
		if (ms < k_rem) {
			k_rem -= ms;
			return (k_st == ST_DIT || k_st == ST_DAH) ? 1 : 0;
		}
		k_rem = 0;
		if (k_st == ST_DIT || k_st == ST_DAH) {
			k_st = ST_SPACE;
			k_rem = k_dit_ms;
			k_gap = 0;		// EA7JRS: the element just ended; the inter-element space and any idle count toward ACS
			return 0;
		}
		// Finished inter-element space
		k_st = ST_IDLE;
	}

	// Choose next element: alternate if both pressed or opposite latched
	if (k_last == 1) {
		if (k_mem_dah || dah_down) { start_el(2); return 1; }
		if (k_mem_dit || dit_down) { start_el(1); return 1; }
	} else if (k_last == 2) {
		if (k_mem_dit || dit_down) { start_el(1); return 1; }
		if (k_mem_dah || dah_down) { start_el(2); return 1; }
	} else if (k_acs) {		// EA7JRS: a new character with ACS -- hold it off until a full 3-dit space, honouring a latched press
		if ((dit_down || dah_down || k_mem_dit || k_mem_dah) && k_gap < 3u * k_dit_ms) {
			if (dit_down) k_mem_dit = 1;
			if (dah_down) k_mem_dah = 1;
			return 0;
		}
		if (k_mem_dit || dit_down) { start_el(1); return 1; }
		if (k_mem_dah || dah_down) { start_el(2); return 1; }
	} else {
		if (dit_down) { start_el(1); if (k_mode == CWK_IAMBIC_B && dah_down) k_mem_dah = 1; return 1; }
		if (dah_down) { start_el(2); if (k_mode == CWK_IAMBIC_B && dit_down) k_mem_dit = 1; return 1; }
	}

	k_last = 0;
	k_mem_dit = 0;
	k_mem_dah = 0;
	return 0;
}
