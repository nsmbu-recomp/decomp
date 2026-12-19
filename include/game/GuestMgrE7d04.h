#pragma once

#include <basis/seadTypes.h>
#include <sound/SndSceneMgr.h>

// SndSceneMgr notify for a switch-flag change. Guest singleton is at
// 0x101E7D04. Both gate helpers must accept this and flags; the flag
// halfword at +0x18 is then updated. A set apply-gate byte with flags
// 0x10 returns early. Flags with bits 0x200 or 0x400 refresh SndBgmMgr;
// every other flag set runs the follow-up at 0x029C2498.
// Address: 0x029C2650
void sub_029C2650(SndSceneMgr* self, u32 flags);

// Apply a pending SndSceneMgr BGM scene byte. When the applied byte at
// +0x1a differs from the pending byte at +0x1b, SndBgmMgr 0x029B8CF8
// runs with 1 if the apply-gate byte is set and the applied byte is not
// -1, otherwise with 0, then the pending byte is copied onto +0x1a.
// When the two bytes already match and the pending byte has bit 0x08,
// the same helper runs with 0.
// Address: 0x029C2498
void sub_029C2498(SndSceneMgr* self);

// First gate for a SndSceneMgr switch-flag notify. Returns 1 when the
// scene word at +0x14 is 0x11 or 0x18 and flags is below 0x1002;
// otherwise returns 0. sub_029C2650 calls this before the second gate.
// Address: 0x029C2360
u32 sub_029C2360(SndSceneMgr* self, u32 flags);

// Second gate for a SndSceneMgr switch-flag notify. Loads the SndBgmMgr
// singleton and returns 0 when its stream id at +0x10 is 0x16 or 0x10
// and flags is not 1; otherwise returns 1. The SndSceneMgr this pointer
// is unused. sub_029C2650 calls this after sub_029C2360.
// Address: 0x029C238C
u32 sub_029C238C(SndSceneMgr* self, u32 flags);

// Update the SndSceneMgr switch-flag halfword at +0x18. A nonzero set
// argument ORs flags into that halfword; a zero set argument clears those
// bits. If bit 0 of the result is clear, the applied BGM byte at +0x1a
// becomes -1 and +0x1b, +0x1c, and the halfword are zeroed. Otherwise the
// new halfword is stored, bit 0x10 is copied to +0x34, and when the low
// bits excluding 0x10 changed the highest remaining low-bit value is
// written to the pending BGM byte at +0x1b. Flags 4 with a nonzero set
// argument rewrites a pending 8 to 4. The high byte of the halfword OR 1
// is then stored at +0x1c. sub_029C2650 calls this after both gates with
// set 0.
// Address: 0x029C23C0
void sub_029C23C0(SndSceneMgr* self, u32 flags, u32 set);

// Scene follow-up gate for SndBgmMgr::sub_029B8CF8. Returns 1 when the
// SndSceneMgr flag byte at +0x2c has any bit set besides bit 0; otherwise
// returns 0. The BGM apply path calls 0x029C2EE4 only when this returns
// nonzero.
// Address: 0x029C1E14
u32 sub_029C1E14(SndSceneMgr* self);

// Scene follow-up apply for SndBgmMgr::sub_029B8CF8. Loads the
// SndAudioMgr singleton at 0x101E7C84 and forwards to 0x029B4660 with
// arguments 10 and 1. The SndSceneMgr this pointer is unused. The BGM
// apply path calls this only when sub_029C1E14 returns nonzero.
// Address: 0x029C2EE4
void sub_029C2EE4(SndSceneMgr* self);
