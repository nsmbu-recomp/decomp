#pragma once

#include <basis/seadTypes.h>

// Optional-placement constructor for the 0x9490-byte Coin Edit menu manager.
// A null placement allocates; a failed allocation returns null. Constructs the
// 0x1EC-byte base, installs the derived vtable at +0x1E8, builds the StateMgr
// at +0x1FC, default-constructs the pane members through +0x25C, sets the flag
// bytes, and array-constructs ten 0xE9C layouts at +0x274. Returns the
// constructed instance. sub_0257FEBC calls this after allocating the singleton.
// Address: 0x0257FD40
void* sub_0257FD40(void* placement);

// Creates the singleton stored at 0x101D4EA4 when that slot is empty.
// Allocates 0x9490 bytes from the given heap with alignment 4, constructs
// the SingletonDisposer at +0x1EC (vtable 0x100CB944), records that disposer
// at 0x101D4EA8, then constructs the manager through 0x0257FD40 and stores
// the result. Returns the existing or newly created instance. AreaTask
// prepare helper 0x024B5CB8 calls this with a null heap when CourseTask
// player mode is 3.
// Address: 0x0257FEBC
void* sub_0257FEBC(void* heap);

// Area-enter init for the Coin Edit menu manager stored at 0x101D4EA4.
// When CourseTask player mode is not 3, sets the skip byte at +0x1E4 and
// returns. Otherwise clears that byte, builds CoinEditMenu.bflyt from the
// Game archive, registers the shared anim, pane, and parts name tables,
// and creates the five area and goal parts layouts. AreaTask::prepare
// setup_area_hooks calls this on the manager when that singleton is set.
// Address: 0x0257FFC0
void sub_0257FFC0(void* mgr);

// Menu calc tail for the Coin Edit manager. Copies the 0x30-byte global
// matrix of the parts pane at +0x248, writes that matrix's XY translation
// and the B-button pane size from +0x25C onto the stack, and registers
// touch slot 0 on TouchDrcMgr at 0x101E10C0 through 0x028975B4.
// sub_02580B04 always finishes with this call.
// Address: 0x02580A64
void sub_02580A64(void* mgr);

// Per-frame calculate for the Coin Edit menu manager stored at 0x101D4EA4.
// When the skip byte at +0x1E4 is set, returns immediately. Otherwise, if
// the +0x260 flag is set, runs the StateMethod at +0x20C and plays layout
// anim 0xE; when CourseTask flags at +0x590 lack bit 2 and the Coin Edit
// hook at AreaTask+0xBDC reports ready, calls 0x025BE30C. Compares the
// current StateID number with the manager StateID at 0x1020F7D8 and sets
// or clears the hook byte at +0x1F94, then always finishes with 0x02580A64.
// AreaTask::calc calls this on the manager when that singleton is set.
// Address: 0x02580B04
void sub_02580B04(void* mgr);
