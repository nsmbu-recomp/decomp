#pragma once

#include <basis/seadTypes.h>

// Clears a guest circular list whose sentinel is the list object itself.
// Walks from the sentinel next pointer, zeros each node's next and prev,
// then points the sentinel at itself and stores 0 in the count at +8.
// AreaTask::exit calls this on EventMgr+0x10.
// Address: 0x029F1E4C
void sub_029F1E4C(void* list);
