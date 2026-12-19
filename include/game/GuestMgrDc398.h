#pragma once

#include <basis/seadTypes.h>

// Area-enter placement for the ChibiYoshiMgr singleton at 0x101DC398.
// Returns immediately when the Yoshi ring at +0x18 is empty. Otherwise it
// clears spawn words, switches the StateMethod at +0x148, looks up the
// CourseData NextGoto for file_no and next_goto (following
// chibi_yoshi_next_goto when that byte is set), stores the entrance type at
// +0x128, and either runs the special-course placer 0x02743368 or buckets
// each Yoshi and calls the actor enter virtual at vtable +0x39C.
// AreaTask::prepare calls this with file_no, next_goto, and enter_fresh.
// Address: 0x027435B4
void sub_027435B4(void* mgr, u32 file_no, u32 next_goto, u32 enter_fresh);

// Area-exit teardown for the ChibiYoshiMgr singleton at 0x101DC398.
// Switches the StateMethod at +0x148, then walks the Yoshi ring at +0x18
// and calls each actor virtual at vtable +0x3A4.
// AreaTask::exit calls this on the singleton.
// Address: 0x02743AEC
void sub_02743AEC(void* mgr);

// Special-course baby Yoshi placement for the ChibiYoshiMgr singleton at
// 0x101DC398. Walks the four PlayerMgr slots, skips inactive or special
// players, and enters one ring Yoshi per remaining player at type 0x22.
// Extra players reuse the first ring actor. sub_027435B4 calls this with
// the manager and file_no on the special-course path.
// Address: 0x02743368
void sub_02743368(void* mgr, u32 file_no);
