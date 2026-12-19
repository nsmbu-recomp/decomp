#pragma once

#include <basis/seadTypes.h>

// Area-enter reset for one Fukidashi slot (stride 0x17A4). Writes idle
// action 0x23 at +0x1774, -1 at +0x178C, and clears the flag bytes at
// +0x1798, +0x1799, and +0x179A. Clears the visible bit on each of the 24
// layout panes whose pointers sit at +0xEC4, writes 3 into the player word
// at +0xF74 (index from +0x1780, or word 0 when that index is 4 or more),
// then switches the StateMethod at +0x10 to the StateID at 0x10213F2C.
// AreaTask::prepare calls this once per slot at FukidashiMgr+0x10.
// Address: 0x025C8628
void sub_025C8628(void* slot);
