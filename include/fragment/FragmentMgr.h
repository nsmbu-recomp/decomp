#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include <effect/EffectID.h>

// vtbl Address: 0x100B6098
class FragmentMgr
{
    // Returns the FragmentMgr singleton, constructing it on first use from heap.
    // Live guest slots: sInstance 0x101D155C and
    // SingletonDisposer_::sStaticDisposer 0x101D1560. A null slot allocates
    // 0x3C bytes, constructs the disposer (vtable 0x100B6088), then runs
    // FragmentMgr::FragmentMgr at 0x024B0EFC. AreaTask::prepare calls this.
    // createInstance()                             Address: 0x024B0FBC
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D155C
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024B1A70
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1560
    // SingletonDisposer_::vtbl                     Address: 0x100b6088
    SEAD_SINGLETON_DISPOSER(FragmentMgr)

public:
    // Constructs FragmentMgr. A null this allocates 0x3C bytes through
    // operator new and returns without stores if that allocation fails.
    // Clears the unit-heap pointer, writes vtable 0x100B6098, constructs
    // two empty OffsetLists and sets each offset to 0, then clears the
    // pending-work byte.
    // Address: 0x024B0EFC
    FragmentMgr();
    // Creates FragmentUnitHeap (block size 0x7000, 240 blocks, alignment 4)
    // from heap and stores it at this+0x10. A null heap uses the current
    // default heap. AreaTask::prepare calls this after opening the
    // FragmentMgr archive.
    // Address: 0x024B1050
    void initialize(sead::Heap* heap);
    // Address: 0x024B15AC
    void createWaterSplashEff(const sead::Vector3f& pos, u8 layer, EffectID effect_id);
    // Address: 0x024B1754
    void createBigBlockFragEff(const sead::Vector3f& pos, s32);
};

// Creates a sead::UnitHeap with block_num blocks of block_size bytes.
// Locks the heap-tree mutex at 0x105EA164. Alignment is made absolute and
// raised to at least 4; a zero block size, a zero block count, or a
// non-power-of-two alignment returns null. A null parent uses the current
// heap from HeapMgr at 0x101E8040. The parent then allocates
// 0xA8 + aligned_block_size * block_num + alignment bytes with alignment 4.
// On success the UnitHeap constructor at 0x02A0D6E0 and the free-list init
// at 0x02A0D7DC run. The mutex is unlocked on every return.
// FragmentMgr::initialize calls this as (0x7000, 0xF0, name, 4, heap, false)
// to create FragmentUnitHeap. Returns the heap pointer, or null on failure.
// Address: 0x02A0D8B8
void* tryCreateWithBlockNum(u32 block_size, u32 block_num, void* name, s32 alignment, void* parent, u32 enable_lock);

// Constructs a sead::UnitHeap. A null this allocates 0xA8 bytes through
// operator new at 0x029F1594 and returns null if that allocation fails.
// The Heap constructor at 0x02A0CD5C then runs with the name, parent,
// heap address, size, forward direction 1, and enable_lock. The block
// size is stored at +0x90, the UnitHeap vtable 0x10191448 is written at
// +0x0C, and the area start, area size, free size, and free-list words
// at +0x94 through +0xA4 are cleared. tryCreateWithBlockNum calls this
// after the parent allocation. Returns the heap pointer, or null when a
// null this cannot be allocated.
// Address: 0x02A0D6E0
void* constructUnitHeap(void* self, void* name, void* parent, void* address, u32 size, u32 block_size, u32 enable_lock);

// Initializes a constructed sead::UnitHeap free list. If the heap lock
// flag at +0x8C is set, the heap mutex at +0x50 is locked. The block
// area starts at this+0xA8 and is aligned up to alignment; when flag is
// nonzero and that start is already aligned, the start advances by one
// alignment. The aligned block size is stored at +0x90, the area start
// at +0x94, the remaining heap size at +0x98, and the usable free size
// at +0x9C. Free-list init at 0x02A0D780 then chains the blocks. The
// mutex is unlocked when it was locked. tryCreateWithBlockNum calls
// this after constructUnitHeap with the alignment and flag 1.
// Address: 0x02A0D7DC
void sub_02A0D7DC(void* self, u32 alignment, u32 flag);

// Chains the UnitHeap free list after the aligned area fields are written.
// Divides the area size at +0x98 by the block size at +0x90, stores the
// area start at +0x94 as the free-list head at +0xA0 and the work pointer
// at +0xA4, links each block to the next, and writes a null next pointer
// on the last block. sub_02A0D7DC calls this after writing those fields.
// Address: 0x02A0D780
void sub_02A0D780(void* self);

// Looks up a live player for Bc finish. Takes a player index. Reads the
// FieldPlayerData is_entry byte on CourseTask at +0x138 with stride 0x48;
// an unsigned index of 4 or greater uses slot 0. When that byte is set,
// reads the PlayerMgr player pointer at +0x20. Returns null when the
// slot is not entered, the player pointer is null, or the scroll mode
// at player+0x27D0 is 1 or 3. Otherwise returns the player pointer.
// CourseTask at 0x101D15F0 and PlayerMgr at 0x101E6994 must already be
// live. sub_029AB164 calls this for each of the four player slots.
// Address: 0x029ADD04
void* sub_029ADD04(u32 player_no);

// Expands the Bc Y bounds to include y. Lowers the min bound at +0x34
// when y is smaller and raises the max bound at +0x38 when y is larger.
// When flag is 0, a min update also clears the byte at +0x14 and a max
// update clears the byte at +0x15. Bc finish init 0x029AB164 calls this
// for each live player and for each ring-1 float.
// Address: 0x029AB124
void sub_029AB124(void* self, u32 flag, f32 y);
