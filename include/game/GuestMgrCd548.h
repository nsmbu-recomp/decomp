#pragma once

#include <basis/seadTypes.h>

// Area-reenter reset for the guest manager singleton at 0x101CD548.
// Clears 100 word slots that start at this+0x10, writes 0xFF into the
// 100 bytes that start at this+0x1A0, then calls 0x022C91AC on the same
// manager. AreaTask::prepare calls this on the singleton when the area
// is re-entered.
// Address: 0x022C9218
void sub_022C9218(void* mgr);

// Tail reset for the guest manager singleton at 0x101CD548.
// Zeros the four bytes that start at this+0x204 and the four halfwords
// that start at this+0x208. Area-reenter reset sub_022C9218 calls this
// on the same manager after it clears the 100-slot tables. Makes no
// nested calls.
// Address: 0x022C91AC
void sub_022C91AC(void* mgr);
