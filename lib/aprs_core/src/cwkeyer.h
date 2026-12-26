// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Manuel - EA7JRS
// WaveX+ DM-32: Internal CW Iambic A/B keyer (PARIS timing: dit = 1200 / WPM ms).
#pragma once
#include <stdint.h>

enum { CWK_STRAIGHT = 0, CWK_IAMBIC_A = 1, CWK_IAMBIC_B = 2 };

// EA7JRS (Manuel, 2026-12-22): weight10 = the dash/dot ratio in tenths (25..45, 30 = the standard 3:1). It stretches or
// shrinks the dash against the dot; the dot and the spaces keep the WPM timing.
void cwkeyer_config(int mode, int wpm, int weight10);
void cwkeyer_acs(int on);		// EA7JRS: auto character spacing (hold a new character until a 3-dit space)
void cwkeyer_reset(void);
// Advance keyer by ms milliseconds with current dit/dah paddle states (0/1).
// Returns 1 when RF carrier should be keyed down, 0 when key up.
int  cwkeyer_tick(uint32_t ms, int dit_down, int dah_down);
