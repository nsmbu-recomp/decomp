#pragma once

#include <basis/seadTypes.h>

// Area-exit slot clear for the guest manager singleton at 0x101D2B88.
// Indices 0 through 4 select that 0x38-byte slot at this+0x10; a larger
// index uses slot 0. Unregisters the slot pointer with 0x02A52B38 on the
// singleton at 0x101F8A50, then zeros the pointer and the word at
// slot+0x2C. AreaTask::exit calls this with index 3 when the word at
// this+0xB8 is nonzero.
// Address: 0x024DE8D0
void sub_024DE8D0(void* mgr, u32 slot);
