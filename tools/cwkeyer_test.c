// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Manuel - EA7JRS
#include <assert.h>
#include <stdio.h>
#include "cwkeyer.h"

int main(void)
{
	// 1. Straight mode mirrors paddle directly
	cwkeyer_config(CWK_STRAIGHT, 15, 30);
	assert(cwkeyer_tick(10, 0, 0) == 0);
	assert(cwkeyer_tick(10, 1, 0) == 1);
	assert(cwkeyer_tick(10, 0, 0) == 0);

	// 2. Iambic A at 15 WPM (dit = 80 ms, dah = 240 ms, space = 80 ms)
	cwkeyer_config(CWK_IAMBIC_A, 15, 30);
	cwkeyer_reset();
	assert(cwkeyer_tick(10, 1, 0) == 1); // start dit (80 ms)
	assert(cwkeyer_tick(70, 0, 0) == 1); // 10 ms left
	assert(cwkeyer_tick(10, 0, 0) == 0); // enters 80 ms space
	assert(cwkeyer_tick(80, 0, 0) == 0); // back to idle

	// 3. Iambic A squeeze alternates dit -> dah
	cwkeyer_reset();
	assert(cwkeyer_tick(10, 1, 1) == 1); // starts dit (80 ms), latches dah
	assert(cwkeyer_tick(80, 1, 1) == 0); // enters space (80 ms)
	assert(cwkeyer_tick(80, 1, 1) == 1); // starts dah (240 ms)
	assert(cwkeyer_tick(200, 0, 0) == 1); // still in dah (40 ms left)
	assert(cwkeyer_tick(40, 0, 0) == 0);  // enters space

	// 4. Iambic B completes squeeze with extra opposite element after release
	cwkeyer_config(CWK_IAMBIC_B, 20, 30); // dit = 60 ms, dah = 180 ms
	cwkeyer_reset();
	assert(cwkeyer_tick(10, 1, 1) == 1); // starts dit (60 ms), latches dah
	assert(cwkeyer_tick(60, 0, 0) == 0); // released during dit -> space (60 ms)
	assert(cwkeyer_tick(60, 0, 0) == 1); // Iambic B sends latched dah!

	// 4b. EA7JRS: iambic A stops at the element being sent when the squeeze is let go (it did as B); held, it alternates
	cwkeyer_config(CWK_IAMBIC_A, 20, 30);
	cwkeyer_reset();
	assert(cwkeyer_tick(10, 1, 1) == 1);	// dit, squeezed
	assert(cwkeyer_tick(60, 0, 0) == 0);	// let go during it: the space
	assert(cwkeyer_tick(60, 0, 0) == 0);	// and nothing more
	assert(cwkeyer_tick(200, 0, 0) == 0);
	cwkeyer_reset();
	assert(cwkeyer_tick(10, 1, 1) == 1);	// dit
	assert(cwkeyer_tick(60, 1, 1) == 0);
	assert(cwkeyer_tick(60, 1, 1) == 1);	// still held: the dah
	assert(cwkeyer_tick(180, 0, 0) == 0);	// let go during the dah: the space
	assert(cwkeyer_tick(60, 0, 0) == 0);	// no extra dit

	// 5. EA7JRS: weight (dash/dot ratio). dit stays 80 ms at 15 WPM; the dash scales.
	cwkeyer_config(CWK_IAMBIC_A, 15, 45);	// dash = 80 * 4.5 = 360 ms
	cwkeyer_reset();
	assert(cwkeyer_tick(10, 0, 1) == 1);	// start dah
	assert(cwkeyer_tick(350, 0, 0) == 1);	// 10 ms left (360 total)
	assert(cwkeyer_tick(10, 0, 0) == 0);	// enters space
	cwkeyer_config(CWK_IAMBIC_A, 15, 25);	// dash = 80 * 2.5 = 200 ms
	cwkeyer_reset();
	assert(cwkeyer_tick(10, 0, 1) == 1);
	assert(cwkeyer_tick(190, 0, 0) == 1);	// 10 ms left (200 total)
	assert(cwkeyer_tick(10, 0, 0) == 0);

	// 6. EA7JRS: ACS (auto character spacing). A new character is held off until a full 3-dit space
	// (dit 80 ms, character space 240 ms). The paddle is released between characters (k_last clears), then re-pressed.
	cwkeyer_config(CWK_IAMBIC_A, 15, 30);
	cwkeyer_acs(1);
	cwkeyer_reset();
	assert(cwkeyer_tick(10, 1, 0) == 1);	// character 1: dit
	assert(cwkeyer_tick(80, 0, 0) == 0);	// dit -> inter-element space
	assert(cwkeyer_tick(80, 0, 0) == 0);	// space -> idle, gap now 80 ms
	assert(cwkeyer_tick(10, 1, 0) == 0);	// next dit pressed early (gap 90 < 240): ACS holds it
	assert(cwkeyer_tick(100, 0, 0) == 0);	// still held (gap 190)
	assert(cwkeyer_tick(40, 0, 0) == 0);	// still held (gap 230)
	assert(cwkeyer_tick(10, 0, 0) == 1);	// gap 240 = 3 dits: the second character's dit starts
	// without ACS the same early press starts at once (right after the 1-dit space)
	cwkeyer_acs(0);
	cwkeyer_reset();
	assert(cwkeyer_tick(10, 1, 0) == 1);
	assert(cwkeyer_tick(80, 0, 0) == 0);
	assert(cwkeyer_tick(80, 0, 0) == 0);
	assert(cwkeyer_tick(10, 1, 0) == 1);	// no hold

	printf("cwkeyer_test: PASS (Straight, Iambic A/B, PARIS timing, weight, ACS ok)\n");
	return 0;
}
