#pragma once

#include <basis/seadTypes.h>

class AreaTask;

// Adjusts one task heap slot on this. Picks the HeapArray pointer at
// this+0x44+index*4, or the heap at this+0x44 when index is past the
// root-heap count at 0x105FA148. Returns when that heap is null or the
// adjusted flag at this+0x54+index is already set. Marks the flag, then
// calls Heap::adjust through the heap vtable at +0x0C. When adjust_slack
// is nonzero, first allocates that many bytes with alignment 4 and frees
// the block after adjust so the heap keeps that slack. 0x029FF9DC calls
// this once per slot with a zero slack.
// Address: 0x029FF8D0
void sub_029FF8D0(AreaTask* area_task, u32 index, u32 adjust_slack);

// Locks the mutex object stored at this+0x5C, then walks the signed slot
// count at 0x105FA148. For each index from 0 up to that count it calls
// 0x029FF8D0 on this with the index and a zero extra argument, and reloads
// the count after every slot. Unlocks the same mutex afterward.
// AreaTask::prepare calls this on the AreaTask this pointer near the end
// of prepare.
// Address: 0x029FF9DC
void sub_029FF9DC(AreaTask* area_task);
