#include <system/GuestArchiveSized.h>

namespace {

constexpr u32 kArchiveMutexEa = 0x105FA164u;
constexpr u32 kHeapMgrInstanceEa = 0x101E8040u;
constexpr u32 kLockArchiveMutex = 0x02A18F20u;
constexpr u32 kUnlockArchiveMutex = 0x02A18F54u;
constexpr u32 kGetCurrentHeap = 0x02A0D554u;
constexpr u32 kConstructHeap = 0x02A0C0C0u;
constexpr u32 kFinishHeap = 0x02A0C188u;
constexpr u32 kHeapStartAddress = 0x02A0C150u;
constexpr u32 kHeapEndAddress = 0x02A0C168u;
constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kBaseConstructHeap = 0x02A0CD5Cu;
constexpr u32 kZeroHeapTail = 0x02AFA55Cu;
constexpr u32 kSizedHeapVtableEa = 0x10191158u;
constexpr u32 kMinHeapBlock = 0x98u;
constexpr u32 kHeapObjectSize = 0x98u;
constexpr u32 kHeapVtableOff = 0x0Cu;
constexpr u32 kHeapStartOff = 0x18u;
constexpr u32 kHeapSizeOff = 0x1Cu;
constexpr u32 kHeapDirectionOff = 0x4Cu;
constexpr u32 kHeapMutexOff = 0x50u;
constexpr u32 kHeapFlagsOff = 0x8Cu;
constexpr u32 kHeapTailOff = 0x90u;
constexpr u32 kHeapEndOff = 0x94u;
constexpr u32 kHeapTailSize = 8u;
constexpr u32 kHeapTryAllocSlot = 0x34u;
constexpr u32 kHeapMaxAllocatableSlot = 0x7Cu;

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

u32 heap_method(u32 heap_ea, u32 slot)
{
    return guest_word(guest_word(heap_ea + kHeapVtableOff) + slot);
}

void unlock_archive_mutex()
{
    decomp::call<void>(kUnlockArchiveMutex, kArchiveMutexEa);
}

} // namespace

// Address: 0x02A0C0C0
void* sub_02A0C0C0(void* self, void* name, void* heap, void* block, u32 size, s32 flag, u32 extra)
{
    u32 object = ea_of(self);
    if (static_cast<s32>(object) == 0)
    {
        object = ea_of(decomp::call<void*>(kOperatorNew, kHeapObjectSize));
        if (static_cast<s32>(object) == 0)
            return nullptr;
    }

    decomp::call<void>(
        kBaseConstructHeap,
        ptr_of(object),
        name,
        heap,
        block,
        size,
        static_cast<u32>(flag),
        extra);

    decomp::be32(object + kHeapVtableOff) = kSizedHeapVtableEa;
    decomp::call<void>(kZeroHeapTail, ptr_of(object + kHeapTailOff), kHeapTailSize);
    return ptr_of(object);
}

// Address: 0x02A0C188
void sub_02A0C188(void* self)
{
    const u32 object = ea_of(self);
    u32 mutex = 0;
    if ((guest_word(object + kHeapFlagsOff) & 1u) != 0)
    {
        mutex = object + kHeapMutexOff;
        decomp::call<void>(kLockArchiveMutex, mutex);
    }

    decomp::be32(object + kHeapTailOff) =
        ea_of(decomp::call<void*>(kHeapStartAddress, ptr_of(object)));
    decomp::be32(object + kHeapEndOff) =
        ea_of(decomp::call<void*>(kHeapEndAddress, ptr_of(object)));

    if (mutex != 0)
        decomp::call<void>(kUnlockArchiveMutex, mutex);
}

// Address: 0x02A0C1FC
void* sub_02A0C1FC(u32 size, void* name, void* heap, s32 flag, u32 extra)
{
    decomp::call<void>(kLockArchiveMutex, kArchiveMutexEa);

    u32 heap_ea = ea_of(heap);
    if (static_cast<s32>(heap_ea) == 0)
    {
        heap_ea = ea_of(decomp::call<void*>(kGetCurrentHeap, guest_word(kHeapMgrInstanceEa)));
        if (static_cast<s32>(heap_ea) == 0)
        {
            unlock_archive_mutex();
            return nullptr;
        }
    }

    if (static_cast<s32>(size) == 0)
        size = decomp::call<u32>(heap_method(heap_ea, kHeapMaxAllocatableSlot), heap_ea, 4u);

    size = (size + 3u) & ~3u;
    if (size < kMinHeapBlock)
    {
        unlock_archive_mutex();
        return nullptr;
    }

    const u32 block = ea_of(decomp::call<void*>(
        heap_method(heap_ea, kHeapTryAllocSlot),
        heap_ea,
        size,
        static_cast<u32>(flag) << 2));
    if (block == 0)
    {
        unlock_archive_mutex();
        return nullptr;
    }

    u32 object = 0;
    if (flag == 1)
    {
        if (block != 0)
        {
            object = ea_of(decomp::call<void*>(
                kConstructHeap, block, name, heap_ea, size, static_cast<u32>(flag), extra));
        }
    }
    else
    {
        const u32 placed = block + size - kHeapObjectSize;
        if (placed != 0)
        {
            object = ea_of(decomp::call<void*>(
                kConstructHeap, placed, name, heap_ea, size, static_cast<u32>(flag), extra));
        }
    }

    decomp::call<void>(kFinishHeap, object);
    unlock_archive_mutex();
    return ptr_of(object);
}

// Address: 0x02A0C150
void* sub_02A0C150(void* self)
{
    const u32 object = ea_of(self);
    const u32 start = guest_word(object + kHeapStartOff);
    if (static_cast<s32>(guest_word(object + kHeapDirectionOff)) != 1)
        return ptr_of(start);
    return ptr_of(start + kHeapObjectSize);
}

// Address: 0x02A0C168
void* sub_02A0C168(void* self)
{
    const u32 object = ea_of(self);
    u32 size = guest_word(object + kHeapSizeOff);
    if (static_cast<s32>(guest_word(object + kHeapDirectionOff)) != 1)
        size -= kHeapObjectSize;
    return ptr_of(guest_word(object + kHeapStartOff) + size);
}
