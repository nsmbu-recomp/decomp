#pragma once

#include <basis/seadTypes.h>

// Remap a Bg unit halfword while SwitchFlagMgr P-switch type 0 is active.
// Loads SwitchFlagMgr::sInstance at 0x101DB06C, then calls the P-switch flag
// word helper 0x0269D70C and checkPSwitch type 0 at 0x0269BF04. A zero flag
// word or a clear type-0 bit returns `unit` unchanged. Otherwise 0x1E and
// 0x30 swap, and 0x2E becomes 0x2F. Called from Bg::sub_02685018 when remap
// is nonzero.
// Address: 0x0268EEF0
u32 sub_0268EEF0(u32 unit);
