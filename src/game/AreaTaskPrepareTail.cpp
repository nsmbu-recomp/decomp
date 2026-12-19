#include <game/AreaTaskPrepareTail.h>

namespace {

constexpr u32 kLockMutex = 0x02A18F20u;
constexpr u32 kUnlockMutex = 0x02A18F54u;
constexpr u32 kPrepareSlot = 0x029FF8D0u;
constexpr u32 kSlotCountEa = 0x105FA148u;
constexpr u32 kMutexOff = 0x5Cu;
constexpr u32 kHeapArrayOff = 0x44u;
constexpr u32 kHeapAdjustedOff = 0x54u;
constexpr u32 kHeapVtblOff = 0x0Cu;
constexpr u32 kHeapAdjustSlot = 0x2Cu;
constexpr u32 kHeapTryAllocSlot = 0x34u;
constexpr u32 kHeapFreeSlot = 0x3Cu;
constexpr u32 kAdjustAlign = 4u;

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u32 heap_vtbl_fn(u32 heap_ea, u32 slot_off)
{
    const u32 vtbl_ea = decomp::be32(heap_ea + kHeapVtblOff);
    return decomp::be32(vtbl_ea + slot_off);
}

}  // namespace

// Address: 0x029FF8D0
void sub_029FF8D0(AreaTask* area_task, u32 index, u32 adjust_slack)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(area_task));
    const u32 heap_count = decomp::be32(kSlotCountEa);
    const u32 heap_ea = (index < heap_count)
        ? decomp::be32(self_ea + kHeapArrayOff + index * 4u)
        : decomp::be32(self_ea + kHeapArrayOff);
    if (heap_ea == 0u)
        return;

    u8* const adjusted = reinterpret_cast<u8*>(
        static_cast<uintptr_t>(self_ea + kHeapAdjustedOff + index));
    if (*adjusted != 0u)
        return;

    *adjusted = 1u;

    void* const heap = guest_ptr(heap_ea);
    if (adjust_slack != 0u)
    {
        void* const slack_block = decomp::call<void*>(
            heap_vtbl_fn(heap_ea, kHeapTryAllocSlot), heap, adjust_slack, kAdjustAlign);
        decomp::call<void>(heap_vtbl_fn(heap_ea, kHeapAdjustSlot), heap);
        if (slack_block == nullptr)
            return;
        decomp::call<void>(heap_vtbl_fn(heap_ea, kHeapFreeSlot), heap, slack_block);
        return;
    }

    decomp::call<void>(heap_vtbl_fn(heap_ea, kHeapAdjustSlot), heap);
}

// Address: 0x029FF9DC
void sub_029FF9DC(AreaTask* area_task)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(area_task));
    void* const mutex = reinterpret_cast<void*>(
        static_cast<uintptr_t>(decomp::be32(self_ea + kMutexOff)));

    decomp::call<void>(kLockMutex, mutex);

    for (s32 index = 0; index < static_cast<s32>(decomp::be32(kSlotCountEa)); ++index)
    {
        decomp::call<void>(
            kPrepareSlot, area_task, static_cast<u32>(index), 0u);
    }

    decomp::call<void>(kUnlockMutex, mutex);
}
