#pragma once

#include <basis/seadTypes.h>

// Area-exit teardown for the guest manager singleton at 0x101D2B3C.
// Walks the circular list whose sentinel sits at this+0x2A0D0, unlinks
// each node, decrements the list count, destroys the owning object at
// node-0xD8 through 0x024E29B8 with flag 2, then pushes that owner onto
// the free list at sentinel+0xC. AreaTask::exit calls this first on the
// singleton.
// Address: 0x024D9A50
void sub_024D9A50(void* mgr);

// List-owner teardown. A null object returns immediately. When the
// pointer at the object is non-null, clears the word at that pointed
// object +0x14. When destroy-flag bit 0 is set, tail-calls the heap
// free at 0x029F1748. Area-exit walk sub_024D9A50 calls this on each
// list owner with flag 2.
// Address: 0x024E29B8
void sub_024E29B8(void* obj, u32 destroy_flag);
