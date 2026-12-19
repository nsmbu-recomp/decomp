#pragma once

#include <basis/seadTypes.h>

// Optional-placement factory for the 0x1FA0-byte Coin Edit hook stored at
// AreaTask+0xBDC. A null placement allocates; a failed allocation returns null.
// Constructs the 0x1EC-byte base, installs the derived vtable at +0x1E8, builds
// the StateMgr at +0x1F4, default-constructs the members through +0x24C, and
// array-constructs two 0xE9C layouts at +0x254. Area-enter setup calls this
// with a null placement when CourseTask player mode is 3.
// Address: 0x02582BF8
void* sub_02582BF8(void* placement);

// Area-enter init for the Coin Edit hook stored at AreaTask+0xBDC.
// Allocates the 0xEF0-byte AnimLayout, reads the Game archive and
// CoinEditScene.bflyt, then registers the shared anim, pane, and parts
// tables and binds the star-coin and coin parts panes.
// Address: 0x02582D64
void sub_02582D64(void* hook);

// Ready check for the Coin Edit hook stored at AreaTask+0xBDC.
// Returns 1 when the UtilCursorButtonMgr exec step at +0x1C is 0, or when
// that step is 1 and both bound cursor-button objects in the array at +0x0C
// have a clear flag byte at +0x7C. Any other exec step, or either flag set,
// returns 0. The Coin Edit menu tick 0x02580B04 calls this on the hook when
// CourseTask flags at +0x590 lack bit 2.
// Address: 0x02583E04
u32 sub_02583E04(void* hook);
