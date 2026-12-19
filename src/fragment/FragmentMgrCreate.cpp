#include <fragment/FragmentMgr.h>

#include <heap/seadHeap.h>

// Address: 0x024B0FBC
FragmentMgr* FragmentMgr::createInstance(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101D155Cu;
    constexpr u32 kStaticDisposerEa = 0x101D1560u;
    constexpr u32 kSingletonDisposerVtbl = 0x100B6088u;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<FragmentMgr*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x3Cu, heap, 4u);
    const u32 allocated_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(allocated));

    if (allocated_ea != 0)
    {
        decomp::call<void>(0x02A0A2FCu, allocated);
        decomp::be32(allocated_ea + 0xCu) = kSingletonDisposerVtbl;
    }

    decomp::be32(kStaticDisposerEa) = allocated_ea;

    u32 constructed_ea = allocated_ea;
    if (allocated_ea != 0)
        constructed_ea = static_cast<u32>(
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x024B0EFCu, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<FragmentMgr*>(static_cast<uintptr_t>(constructed_ea));
}

// Address: 0x024B1050
void FragmentMgr::initialize(sead::Heap* heap)
{
    constexpr u32 kTryCreateWithBlockNum = 0x02A0D8B8u;
    constexpr u32 kFragmentUnitHeapNameEa = 0x100B5FDCu;
    constexpr u32 kSafeStringVtableEa = 0x100B5F7Cu;
    constexpr u32 kFrameSize = 0x18u;
    constexpr u32 kStackSafeStringOff = 8u;
    constexpr u32 kUnitHeapOff = 0x10u;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 frame_sp = decomp::guest_gpr(1) - kFrameSize;
    const u32 name_ea = frame_sp + kStackSafeStringOff;

    decomp::be32(name_ea) = kFragmentUnitHeapNameEa;
    decomp::be32(name_ea + 4u) = kSafeStringVtableEa;

    void* const unit_heap = decomp::call<void*>(
        kTryCreateWithBlockNum,
        0x7000u,
        0xF0u,
        reinterpret_cast<void*>(static_cast<uintptr_t>(name_ea)),
        4,
        heap,
        false);
    decomp::be32(self_ea + kUnitHeapOff) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(unit_heap));
}

// Address: 0x024B0EFC
FragmentMgr::FragmentMgr()
{
    constexpr u32 kOperatorNew = 0x029F1594u;
    constexpr u32 kFragmentMgrVtbl = 0x100B6098u;
    constexpr u32 kObjectBytes = 0x3Cu;
    constexpr u32 kListBytes = 0x10u;
    constexpr u32 kUnitHeapOff = 0x10u;
    constexpr u32 kActiveListOff = 0x14u;
    constexpr u32 kActiveListOffsetOff = 0x20u;
    constexpr u32 kPendingListOff = 0x24u;
    constexpr u32 kPendingListOffsetOff = 0x30u;
    constexpr u32 kPendingWorkOff = 0x34u;
    constexpr u32 kVtblOff = 0x38u;

    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(kOperatorNew, kObjectBytes));
        if (obj == 0)
            return;
    }

    const u32 self_ea = static_cast<u32>(obj);
    decomp::be32(self_ea + kUnitHeapOff) = 0;
    decomp::be32(self_ea + kVtblOff) = kFragmentMgrVtbl;

    uintptr_t active_list = obj + kActiveListOff;
    if (static_cast<u32>(active_list) == 0u)
    {
        active_list = reinterpret_cast<uintptr_t>(decomp::call<void*>(kOperatorNew, kListBytes));
        if (active_list != 0)
        {
            const u32 list_ea = static_cast<u32>(active_list);
            decomp::be32(list_ea + 8u) = 0;
            decomp::be32(list_ea) = list_ea;
            decomp::be32(list_ea + 0xCu) = static_cast<u32>(-1);
            decomp::be32(list_ea + 4u) = list_ea;
        }
    }
    else
    {
        const u32 list_ea = static_cast<u32>(active_list);
        decomp::be32(list_ea + 8u) = 0;
        decomp::be32(list_ea) = list_ea;
        decomp::be32(list_ea + 0xCu) = static_cast<u32>(-1);
        decomp::be32(list_ea + 4u) = list_ea;
    }

    uintptr_t pending_list = obj + kPendingListOff;
    if (static_cast<u32>(pending_list) == 0u)
    {
        pending_list = reinterpret_cast<uintptr_t>(decomp::call<void*>(kOperatorNew, kListBytes));
        if (pending_list != 0)
        {
            const u32 list_ea = static_cast<u32>(pending_list);
            decomp::be32(list_ea + 8u) = 0;
            decomp::be32(list_ea) = list_ea;
            decomp::be32(list_ea + 0xCu) = static_cast<u32>(-1);
            decomp::be32(list_ea + 4u) = list_ea;
        }
    }
    else
    {
        const u32 list_ea = static_cast<u32>(pending_list);
        decomp::be32(list_ea + 8u) = 0;
        decomp::be32(list_ea) = list_ea;
        decomp::be32(list_ea + 0xCu) = static_cast<u32>(-1);
        decomp::be32(list_ea + 4u) = list_ea;
    }

    decomp::be32(self_ea + kPendingListOffsetOff) = 0;
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(self_ea + kPendingWorkOff)) = 0;
    decomp::be32(self_ea + kActiveListOffsetOff) = 0;
}

namespace {

constexpr u32 kHeapTreeMutexEa = 0x105EA164u;
constexpr u32 kHeapMgrInstanceEa = 0x101E8040u;
constexpr u32 kLockHeapTreeMutex = 0x02A18F20u;
constexpr u32 kUnlockHeapTreeMutex = 0x02A18F54u;
constexpr u32 kGetCurrentHeap = 0x02A0D554u;
constexpr u32 kUnitHeapCtor = 0x02A0D6E0u;
constexpr u32 kUnitHeapInit = 0x02A0D7DCu;
constexpr u32 kHeapVtableOff = 0x0Cu;
constexpr u32 kHeapTryAllocSlot = 0x34u;
constexpr u32 kUnitHeapObjectSize = 0xA8u;
constexpr u32 kMinAlignment = 4u;
constexpr u32 kAllocAlignment = 4u;
constexpr u32 kInitFlag = 1u;

u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

u32 ea_of(const void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
}

void* ptr_of(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

s32 abs_s32(s32 value)
{
    const u32 bits = static_cast<u32>(value);
    if (value < 0)
        return static_cast<s32>(0u - bits);
    return value;
}

u32 heap_try_alloc(u32 heap_ea)
{
    return guest_word(guest_word(heap_ea + kHeapVtableOff) + kHeapTryAllocSlot);
}

void unlock_heap_tree_mutex()
{
    decomp::call<void>(kUnlockHeapTreeMutex, kHeapTreeMutexEa);
}

} // namespace

// Address: 0x02A0D8B8
void* tryCreateWithBlockNum(u32 block_size, u32 block_num, void* name, s32 alignment, void* parent, u32 enable_lock)
{
    decomp::call<void>(kLockHeapTreeMutex, kHeapTreeMutexEa);

    s32 align = abs_s32(alignment);
    if (static_cast<s32>(block_num) == 0 || static_cast<s32>(block_size) == 0)
    {
        unlock_heap_tree_mutex();
        return nullptr;
    }

    if (align < static_cast<s32>(kMinAlignment))
        align = static_cast<s32>(kMinAlignment);

    const s32 align_for_pow2 = abs_s32(align);
    if ((static_cast<u32>(align_for_pow2) & (static_cast<u32>(align_for_pow2) - 1u)) != 0)
    {
        unlock_heap_tree_mutex();
        return nullptr;
    }

    u32 parent_ea = ea_of(parent);
    if (static_cast<s32>(parent_ea) == 0)
    {
        parent_ea = ea_of(decomp::call<void*>(kGetCurrentHeap, guest_word(kHeapMgrInstanceEa)));
        if (static_cast<s32>(parent_ea) == 0)
        {
            unlock_heap_tree_mutex();
            return nullptr;
        }
    }

    const u32 align_u = static_cast<u32>(align);
    const u32 aligned_block_size = (block_size + align_u - 1u) & ~(align_u - 1u);
    const u32 heap_size = aligned_block_size * block_num + align_u + kUnitHeapObjectSize;

    u32 unit_heap_ea = ea_of(decomp::call<void*>(
        heap_try_alloc(parent_ea),
        parent_ea,
        heap_size,
        kAllocAlignment));
    if (unit_heap_ea == 0)
    {
        unlock_heap_tree_mutex();
        return nullptr;
    }

    if (unit_heap_ea != 0)
    {
        unit_heap_ea = ea_of(decomp::call<void*>(
            kUnitHeapCtor,
            unit_heap_ea,
            ea_of(name),
            parent_ea,
            unit_heap_ea,
            heap_size,
            block_size,
            enable_lock));
    }

    decomp::call<void>(kUnitHeapInit, unit_heap_ea, align_u, kInitFlag);
    unlock_heap_tree_mutex();
    return ptr_of(unit_heap_ea);
}

// Address: 0x02A0D6E0
void* constructUnitHeap(void* self, void* name, void* parent, void* address, u32 size, u32 block_size, u32 enable_lock)
{
    constexpr u32 kOperatorNew = 0x029F1594u;
    constexpr u32 kHeapCtor = 0x02A0CD5Cu;
    constexpr u32 kUnitHeapVtbl = 0x10191448u;
    constexpr u32 kHeapDirectionForward = 1u;
    constexpr u32 kObjectSize = 0xA8u;
    constexpr u32 kVtableOff = 0x0Cu;
    constexpr u32 kBlockSizeOff = 0x90u;
    constexpr u32 kAreaStartOff = 0x94u;
    constexpr u32 kAreaSizeOff = 0x98u;
    constexpr u32 kFreeSizeOff = 0x9Cu;
    constexpr u32 kFreeListFreeOff = 0xA0u;
    constexpr u32 kFreeListWorkOff = 0xA4u;

    u32 self_ea = ea_of(self);
    if (static_cast<s32>(self_ea) == 0)
    {
        self_ea = ea_of(decomp::call<void*>(kOperatorNew, kObjectSize));
        if (static_cast<s32>(self_ea) == 0)
            return nullptr;
    }

    decomp::call<void>(
        kHeapCtor,
        ptr_of(self_ea),
        name,
        parent,
        address,
        size,
        kHeapDirectionForward,
        enable_lock);

    decomp::be32(self_ea + kBlockSizeOff) = block_size;
    decomp::be32(self_ea + kAreaSizeOff) = 0;
    decomp::be32(self_ea + kVtableOff) = kUnitHeapVtbl;
    decomp::be32(self_ea + kFreeListFreeOff) = 0;
    decomp::be32(self_ea + kAreaStartOff) = 0;
    decomp::be32(self_ea + kFreeListWorkOff) = 0;
    decomp::be32(self_ea + kFreeSizeOff) = 0;
    return ptr_of(self_ea);
}

// Address: 0x02A0D7DC
void sub_02A0D7DC(void* self, u32 alignment, u32 flag)
{
    constexpr u32 kLockMutex = 0x02A18F20u;
    constexpr u32 kUnlockMutex = 0x02A18F54u;
    constexpr u32 kFreeListInit = 0x02A0D780u;
    constexpr u32 kHeapSizeOff = 0x1Cu;
    constexpr u32 kMutexOff = 0x50u;
    constexpr u32 kFlagOff = 0x8Cu;
    constexpr u32 kBlockSizeOff = 0x90u;
    constexpr u32 kAreaStartOff = 0x94u;
    constexpr u32 kAreaSizeOff = 0x98u;
    constexpr u32 kFreeSizeOff = 0x9Cu;
    constexpr u32 kObjectSize = 0xA8u;
    constexpr u32 kEnableLockBit = 1u;

    const u32 self_ea = ea_of(self);
    u32 mutex_ea = 0;
    if ((guest_word(self_ea + kFlagOff) & kEnableLockBit) != 0)
    {
        mutex_ea = self_ea + kMutexOff;
        decomp::call<void>(kLockMutex, ptr_of(mutex_ea));
    }

    const u32 area_unaligned = self_ea + kObjectSize;
    u32 area_start = (area_unaligned + alignment - 1u) & ~(alignment - 1u);
    if (static_cast<s32>(flag) != 0 && area_start == area_unaligned)
        area_start += alignment;

    const u32 block_size = guest_word(self_ea + kBlockSizeOff);
    const u32 heap_size = guest_word(self_ea + kHeapSizeOff);
    const u32 aligned_block_size = (block_size + alignment - 1u) & ~(alignment - 1u);
    const u32 area_size = heap_size - (area_start - self_ea);
    const u32 block_num = area_size / aligned_block_size;
    const u32 free_size = aligned_block_size * block_num;

    decomp::be32(self_ea + kAreaSizeOff) = area_size;
    decomp::be32(self_ea + kAreaStartOff) = area_start;
    decomp::be32(self_ea + kBlockSizeOff) = aligned_block_size;
    decomp::be32(self_ea + kFreeSizeOff) = free_size;

    decomp::call<void>(kFreeListInit, ptr_of(self_ea));

    if (static_cast<s32>(mutex_ea) != 0)
        decomp::call<void>(kUnlockMutex, ptr_of(mutex_ea));
}

// Address: 0x02A0D780
void sub_02A0D780(void* self)
{
    constexpr u32 kBlockSizeOff = 0x90u;
    constexpr u32 kAreaStartOff = 0x94u;
    constexpr u32 kAreaSizeOff = 0x98u;
    constexpr u32 kFreeListFreeOff = 0xA0u;
    constexpr u32 kFreeListWorkOff = 0xA4u;

    const u32 self_ea = ea_of(self);
    const u32 block_size = guest_word(self_ea + kBlockSizeOff);
    const u32 area_size = guest_word(self_ea + kAreaSizeOff);
    const u32 block_num = area_size / block_size;

    const s32 signed_block_size = static_cast<s32>(block_size);
    const s32 shifted_words = signed_block_size >> 2;
    u32 block_words = static_cast<u32>(shifted_words);
    if (signed_block_size < 0 && (block_size & 3u) != 0)
        block_words += 1u;

    const u32 area_start = guest_word(self_ea + kAreaStartOff);
    decomp::be32(self_ea + kFreeListFreeOff) = area_start;

    if (static_cast<s32>(block_num - 1u) > 0)
    {
        const u32 stride = block_words << 2;
        u32 node = area_start;
        u32 next = area_start + stride;
        u32 remaining = block_num - 1u;
        while (remaining != 0)
        {
            decomp::be32(node) = next;
            node = next;
            next += stride;
            remaining -= 1u;
        }
    }

    const u32 last_off = (block_words * (block_num - 1u)) << 2;
    decomp::be32(area_start + last_off) = 0;
    decomp::be32(self_ea + kFreeListWorkOff) = area_start;
}

// Address: 0x029ADD04
void* sub_029ADD04(u32 player_no)
{
    constexpr u32 kCourseTaskInstanceEa = 0x101D15F0u;
    constexpr u32 kPlayerMgrInstanceEa = 0x101E6994u;
    constexpr u32 kPlayerDataOff = 0x138u;
    constexpr u32 kPlayerDataStride = 0x48u;
    constexpr u32 kPlayerObjectOff = 0x20u;
    constexpr u32 kScrollModeOff = 0x27D0u;
    constexpr u32 kPlayerCount = 4u;
    constexpr u32 kScrollModeSkipA = 1u;
    constexpr u32 kScrollModeSkipB = 3u;

    const u32 course_task_ea = decomp::be32(kCourseTaskInstanceEa);
    u32 player_data_ea = course_task_ea + kPlayerDataOff;
    if (player_no < kPlayerCount)
        player_data_ea += player_no * kPlayerDataStride;

    const u8 is_entry =
        *reinterpret_cast<const u8*>(static_cast<uintptr_t>(player_data_ea));
    if (is_entry == 0)
        return nullptr;

    const u32 player_mgr_ea = decomp::be32(kPlayerMgrInstanceEa);
    u32 player_slot_ea = player_mgr_ea + kPlayerObjectOff;
    if (player_no < kPlayerCount)
        player_slot_ea += player_no * 4u;

    const u32 player_ea = decomp::be32(player_slot_ea);
    if (player_ea == 0)
        return nullptr;

    const u32 scroll_mode = decomp::be32(player_ea + kScrollModeOff);
    if (scroll_mode == kScrollModeSkipA || scroll_mode == kScrollModeSkipB)
        return nullptr;

    return reinterpret_cast<void*>(static_cast<uintptr_t>(player_ea));
}

// Address: 0x029AB124
void sub_029AB124(void* self, u32 flag, f32 y)
{
    constexpr u32 kBcBoundMinYOff = 0x34u;
    constexpr u32 kBcBoundMaxYOff = 0x38u;
    constexpr u32 kBcFlag14Off = 0x14u;
    constexpr u32 kBcFlag15Off = 0x15u;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    const f32 min_y = decomp::bef32(self_ea + kBcBoundMinYOff);
    const f32 max_y = decomp::bef32(self_ea + kBcBoundMaxYOff);
    if (min_y > y)
    {
        decomp::bef32(self_ea + kBcBoundMinYOff) = y;
        if (flag == 0u)
            *reinterpret_cast<u8*>(static_cast<uintptr_t>(self_ea + kBcFlag14Off)) = 0;
    }

    if (max_y < y)
    {
        decomp::bef32(self_ea + kBcBoundMaxYOff) = y;
        if (flag == 0u)
            *reinterpret_cast<u8*>(static_cast<uintptr_t>(self_ea + kBcFlag15Off)) = 0;
    }
}
