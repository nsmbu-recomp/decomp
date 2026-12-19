#pragma once

#include <basis/seadTypes.h>

class Next;

// Area-enter reset for Next, the singleton stored at 0x101DB064.
// AreaTask::prepare calls this after Bg::initArea. Clears the scene-change
// request bytes, writes 0 to the fader/state word, and sets the wait timer
// to 180. Makes no nested calls.
// Address: 0x0269B16C
void sub_0269B16C(Next* self);
