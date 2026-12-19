#pragma once

#include <basis/seadTypes.h>

// Flag update for the guest manager singleton at 0x101D2E00.
// The second argument selects a bit in the byte at this+0xA2D. A zero
// third argument clears that bit and returns. A nonzero third argument
// sets the bit, then calls 0x02510C44 with indices 0 through 3, and
// stops GamePad rumble when MainGame's single-player DRC byte at +0x14
// is set. AreaTask::exit calls this on the singleton with 1 and 0.
// Address: 0x025113B8
void sub_025113B8(void* mgr, u32 bit, u32 enable);

// Stop Wii Remote rumble on one WPAD channel. The manager pointer is
// unused. Channel 0 returns without the motor call when MainGame's
// single-player DRC byte at +0x14 is set. Otherwise this tail-calls
// WPADControlMotor with the channel index and command 0.
// Address: 0x02510C44
void sub_02510C44(void* mgr, u32 index);
