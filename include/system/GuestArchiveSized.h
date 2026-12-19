#pragma once

#include <basis/seadTypes.h>

// Constructs a sized heap object. A null this allocates 0x98 bytes through
// operator new at 0x029F1594 and returns null if that allocation fails. The
// base constructor at 0x02A0CD5C then runs with the name, parent heap, block,
// size, flag, and extra. The vtable at 0x10191158 is written at +0x0C, and
// the 8-byte tail at +0x90 is zeroed by 0x02AFA55C. Load sized archive
// sub_02A0C1FC calls this after the heap allocation. Returns the object.
// Address: 0x02A0C0C0
void* sub_02A0C0C0(void* self, void* name, void* heap, void* block, u32 size, s32 flag, u32 extra);

// Returns the usable start of a sized heap. The start block at +0x18 is
// returned unless the direction word at +0x4C is 1, in which case the
// 0x98-byte heap object at the front of the block is skipped. Finish helper
// sub_02A0C188 stores the result at +0x90.
// Address: 0x02A0C150
void* sub_02A0C150(void* self);

// Returns the usable end of a sized heap. The start block at +0x18 is added
// to the size at +0x1C. When the direction word at +0x4C is not 1, the
// 0x98-byte heap object at the back of the block is excluded. Finish helper
// sub_02A0C188 stores the result at +0x94.
// Address: 0x02A0C168
void* sub_02A0C168(void* self);

// Finishes a sized heap after construction. When the flag word at +0x8C has
// bit 0 set, the mutex at +0x50 is locked. The usable start from 0x02A0C150
// is stored at +0x90 and the usable end from 0x02A0C168 is stored at +0x94.
// The mutex is unlocked when it was locked. Load sized archive sub_02A0C1FC
// calls this after construction, including when the construct pointer is
// null.
// Address: 0x02A0C188
void sub_02A0C188(void* self);

// Creates a named heap from a sized block. Locks the archive mutex at
// 0x105FA164. A null heap is replaced with the current heap from HeapMgr at
// 0x101E8040. A zero size is replaced with the heap max-allocatable size for
// alignment 4. The size is rounded up to 4 and must be at least 0x98. The heap
// then allocates that many bytes with alignment flag*4. When flag is 1 the
// object is constructed at the block start; otherwise it is constructed at
// block+size-0x98. After a successful allocation the finish helper at
// 0x02A0C188 runs, including when the construct pointer is null. The mutex is
// unlocked on every return. AreaTask::prepare calls this as
// (0x4000, name, 0, 1, 0) to create the dialog heap. Returns the heap pointer,
// or null on failure.
// Address: 0x02A0C1FC
void* sub_02A0C1FC(u32 size, void* name, void* heap, s32 flag, u32 extra);
