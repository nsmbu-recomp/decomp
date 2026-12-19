#include <system/GuestArchiveOpen.h>

namespace {

constexpr u32 kArchiveMutexEa = 0x105FA164u;
constexpr u32 kHeapMgrInstanceEa = 0x101E8040u;
constexpr u32 kLockArchiveMutex = 0x02A18F20u;
constexpr u32 kUnlockArchiveMutex = 0x02A18F54u;
constexpr u32 kGetCurrentHeap = 0x02A0D554u;
constexpr u32 kConstructArchive = 0x02A0A40Cu;
constexpr u32 kFinishArchive = 0x02A0A7A8u;
constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kArchiveBaseCtor = 0x02A0CD5Cu;
constexpr u32 kIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kCriticalSectionCtor = 0x02A18E64u;
constexpr u32 kZeroCriticalSectionMutex = 0x02AFA55Cu;
constexpr u32 kOsInitMutex = 0x02B077D8u;
constexpr u32 kCriticalSectionVtableEa = 0x101A41DCu;
constexpr u32 kCriticalSectionSize = 0x3Cu;
constexpr u32 kCriticalSectionMutexOff = 0x10u;
constexpr u32 kCriticalSectionMutexSize = 0x2Cu;
constexpr u32 kPushBackChild = 0x02A0CCD8u;
constexpr u32 kInsertOffsetListNode = 0x029F1A50u;
constexpr u32 kArchiveVtableEa = 0x10191028u;
constexpr u32 kHeapNamableVtableEa = 0x10191218u;
constexpr u32 kHeapBaseVtableEa = 0x101912ACu;
constexpr u32 kMinArchiveBlock = 0xC4u;
constexpr u32 kArchiveObjectSize = 0xB4u;
constexpr u32 kHeapObjectSize = 0x90u;
constexpr u32 kOffsetListSize = 0x10u;
constexpr u32 kHeapFlagWordSize = 4u;
constexpr u32 kArchiveVtableOff = 0x0Cu;
constexpr u32 kHeapNameOff = 0x10u;
constexpr u32 kHeapNamableVtableOff = 0x14u;
constexpr u32 kHeapStartOff = 0x18u;
constexpr u32 kHeapSizeOff = 0x1Cu;
constexpr u32 kHeapParentOff = 0x20u;
constexpr u32 kHeapChildrenOff = 0x24u;
constexpr u32 kHeapChildCountOff = 0x2Cu;
constexpr u32 kHeapChildOffsetOff = 0x30u;
constexpr u32 kHeapListNodePrevOff = 0x34u;
constexpr u32 kHeapListNodeNextOff = 0x38u;
constexpr u32 kHeapDisposerListOff = 0x3Cu;
constexpr u32 kHeapDisposerCountOff = 0x44u;
constexpr u32 kHeapDisposerOffsetOff = 0x48u;
constexpr u32 kHeapDirectionWordOff = 0x48u;
constexpr u32 kHeapDirectionOff = 0x4Cu;
constexpr u32 kArchiveMutexOff = 0x50u;
constexpr u32 kArchiveFlagsOff = 0x8Cu;
constexpr u32 kHeapChildNodeOffset = 0x34u;
constexpr u32 kHeapDirectionWord = 4u;
constexpr u32 kHeapFlagInit = 4u;
constexpr u32 kArchiveField90Off = 0x90u;
constexpr u32 kArchiveList94Off = 0x94u;
constexpr u32 kArchiveFieldA0Off = 0xA0u;
constexpr u32 kArchiveListA4Off = 0xA4u;
constexpr u32 kArchiveFieldB0Off = 0xB0u;
constexpr u32 kHeapVtableOff = 0x0Cu;
constexpr u32 kHeapTryAllocSlot = 0x34u;
constexpr u32 kHeapMaxAllocatableSlot = 0x7Cu;
constexpr u32 kFindContainHeap = 0x02A0D45Cu;
constexpr u32 kAppendDisposer = 0x02A0D144u;
constexpr u32 kIDisposerVtableEa = 0x10190FA8u;
constexpr u32 kIDisposerSize = 0x10u;
constexpr u32 kIDisposerHeapOff = 0x00u;
constexpr u32 kIDisposerListPrevOff = 0x04u;
constexpr u32 kIDisposerListNextOff = 0x08u;
constexpr u32 kIDisposerVtableOff = 0x0Cu;
constexpr u32 kHeapFindContainHeap = 0x02A0CB90u;
constexpr u32 kRootHeapsEa = 0x105FA148u;
constexpr u32 kIndependentHeapsEa = 0x105FA1A0u;
constexpr u32 kPtrArrayPtrsOff = 8u;
constexpr u32 kHeapIsIncludeSlot = 0x84u;
constexpr u32 kOffsetListHeadOff = 4u;
constexpr u32 kListNodeNextOff = 4u;
constexpr u32 kRandomWordXOff = 0u;
constexpr u32 kRandomWordYOff = 4u;
constexpr u32 kRandomWordZOff = 8u;
constexpr u32 kRandomWordWOff = 0xCu;
constexpr u32 kVector3Length = 0x02AF96C4u;
constexpr u32 kVectorXOff = 0u;
constexpr u32 kVectorYOff = 4u;
constexpr u32 kVectorZOff = 8u;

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

void init_offset_list(u32 list_ea)
{
    decomp::be32(list_ea + 8u) = 0;
    decomp::be32(list_ea) = list_ea;
    decomp::be32(list_ea + 0xCu) = 0xFFFFFFFFu;
    decomp::be32(list_ea + 4u) = list_ea;
}

void construct_offset_list(u32 object, u32 offset)
{
    u32 list_ea = object + offset;
    if (list_ea == 0)
    {
        list_ea = ea_of(decomp::call<void*>(kOperatorNew, kOffsetListSize));
        if (static_cast<s32>(list_ea) == 0)
            return;
    }
    init_offset_list(list_ea);
}

void init_heap_flag_word(u32 object)
{
    u32 flag_ea = object + kArchiveFlagsOff;
    if (flag_ea == 0)
    {
        flag_ea = ea_of(decomp::call<void*>(kOperatorNew, kHeapFlagWordSize));
        if (static_cast<s32>(flag_ea) == 0)
            return;
    }
    decomp::be32(flag_ea) = kHeapFlagInit;
}

u32 find_contain_heap_in_array(u32 array_ea, u32 mem_block)
{
    const u32 count = guest_word(array_ea);
    const u32 ptrs = guest_word(array_ea + kPtrArrayPtrsOff);
    u32 it = ptrs;
    const u32 end = ptrs + (count << 2);
    while (it != end)
    {
        const u32 heap = guest_word(it);
        const u32 found = ea_of(decomp::call<void*>(kHeapFindContainHeap, heap, mem_block));
        if (static_cast<s32>(found) != 0)
            return found;
        it += 4u;
    }
    return 0;
}

} // namespace

// Address: 0x02A0A40C
void* sub_02A0A40C(void* archive, void* name, void* heap, void* block, u32 size, s32 flag, u32 extra)
{
    u32 self = ea_of(archive);
    if (static_cast<s32>(self) == 0)
    {
        self = ea_of(decomp::call<void*>(kOperatorNew, kArchiveObjectSize));
        if (static_cast<s32>(self) == 0)
            return nullptr;
    }

    decomp::call<void>(
        kArchiveBaseCtor,
        self,
        ea_of(name),
        ea_of(heap),
        ea_of(block),
        size,
        static_cast<u32>(flag),
        extra);

    decomp::be32(self + kArchiveField90Off) = 0;
    decomp::be32(self + kArchiveVtableOff) = kArchiveVtableEa;
    construct_offset_list(self, kArchiveList94Off);
    construct_offset_list(self, kArchiveListA4Off);

    u32 mutex = 0;
    if ((guest_word(self + kArchiveFlagsOff) & 1u) != 0)
    {
        mutex = self + kArchiveMutexOff;
        decomp::call<void>(kLockArchiveMutex, mutex);
    }

    decomp::be32(self + kArchiveFieldA0Off) = 0;
    decomp::be32(self + kArchiveFieldB0Off) = 0;
    if (mutex != 0)
        decomp::call<void>(kUnlockArchiveMutex, mutex);

    return ptr_of(self);
}

// Address: 0x02A0A7AC
void* sub_02A0A7AC(u32 size, void* name, void* heap, s32 flag, u32 extra)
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
    if (size <= kMinArchiveBlock)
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

    u32 archive = 0;
    if (flag == 1)
    {
        if (block != 0)
        {
            archive = ea_of(decomp::call<void*>(
                kConstructArchive, block, name, heap_ea, size, static_cast<u32>(flag), extra));
        }
    }
    else
    {
        const u32 object = block + size - kArchiveObjectSize;
        if (object != 0)
        {
            archive = ea_of(decomp::call<void*>(
                kConstructArchive, object, name, heap_ea, size, static_cast<u32>(flag), extra));
        }
    }

    decomp::call<void>(kFinishArchive, archive);
    unlock_archive_mutex();
    return ptr_of(archive);
}

// Address: 0x02A0CD5C
void* sub_02A0CD5C(void* heap_obj, void* name, void* heap, void* block, u32 size, s32 flag, u32 extra)
{
    u32 self = ea_of(heap_obj);
    if (static_cast<s32>(self) == 0)
    {
        self = ea_of(decomp::call<void*>(kOperatorNew, kHeapObjectSize));
        if (static_cast<s32>(self) == 0)
            return nullptr;
    }

    decomp::call<void>(kIDisposerCtor, self);

    decomp::be32(self + kHeapNamableVtableOff) = kHeapNamableVtableEa;
    const u32 name_word = guest_word(ea_of(name));
    decomp::be32(self + kHeapStartOff) = ea_of(block);
    decomp::be32(self + kHeapParentOff) = ea_of(heap);
    decomp::be32(self + kHeapNameOff) = name_word;
    decomp::be32(self + kArchiveVtableOff) = kHeapBaseVtableEa;
    decomp::be32(self + kHeapSizeOff) = size;
    construct_offset_list(self, kHeapChildrenOff);

    decomp::be32(self + kHeapListNodePrevOff) = 0;
    decomp::be32(self + kHeapListNodeNextOff) = 0;
    construct_offset_list(self, kHeapDisposerListOff);

    decomp::be32(self + kHeapDirectionOff) = static_cast<u32>(flag);
    decomp::call<void>(kCriticalSectionCtor, self + kArchiveMutexOff);
    init_heap_flag_word(self);

    u32 flags = guest_word(self + kArchiveFlagsOff);
    if (extra != 0)
        flags |= 1u;
    else
        flags &= ~1u;
    decomp::be32(self + kArchiveFlagsOff) = flags;

    u32 locked_mutex = 0;
    if ((flags & 1u) != 0)
    {
        locked_mutex = self + kArchiveMutexOff;
        decomp::call<void>(kLockArchiveMutex, locked_mutex);
    }

    decomp::be32(self + kHeapChildOffsetOff) = kHeapChildNodeOffset;
    decomp::be32(self + kHeapDirectionWordOff) = kHeapDirectionWord;

    if (static_cast<s32>(ea_of(heap)) != 0)
        decomp::call<void>(kPushBackChild, ea_of(heap), self);

    if (locked_mutex != 0)
        decomp::call<void>(kUnlockArchiveMutex, locked_mutex);

    return ptr_of(self);
}

// Address: 0x02A18E64
void* sub_02A18E64(void* critical_section)
{
    u32 self = ea_of(critical_section);
    if (static_cast<s32>(self) == 0)
    {
        self = ea_of(decomp::call<void*>(kOperatorNew, kCriticalSectionSize));
        if (static_cast<s32>(self) == 0)
            return nullptr;
    }

    decomp::call<void>(kIDisposerCtor, self);
    decomp::be32(self + kIDisposerVtableOff) = kCriticalSectionVtableEa;
    decomp::call<void>(kZeroCriticalSectionMutex, self + kCriticalSectionMutexOff, kCriticalSectionMutexSize);
    decomp::call<void>(kOsInitMutex, self + kCriticalSectionMutexOff);
    return ptr_of(self);
}

// Address: 0x02A0CCD8
void sub_02A0CCD8(void* heap, void* child)
{
    const u32 self = ea_of(heap);
    u32 mutex = 0;
    if ((guest_word(self + kArchiveFlagsOff) & 1u) != 0)
    {
        mutex = self + kArchiveMutexOff;
        decomp::call<void>(kLockArchiveMutex, mutex);
    }

    const u32 node = ea_of(child) + guest_word(self + kHeapChildOffsetOff);
    decomp::call<void>(kInsertOffsetListNode, self + kHeapChildrenOff, node);
    decomp::be32(self + kHeapChildCountOff) = guest_word(self + kHeapChildCountOff) + 1u;

    if (mutex != 0)
        decomp::call<void>(kUnlockArchiveMutex, mutex);
}

// Address: 0x02A0A2FC
void* sub_02A0A2FC(void* disposer)
{
    u32 self = ea_of(disposer);
    if (static_cast<s32>(self) == 0)
    {
        self = ea_of(decomp::call<void*>(kOperatorNew, kIDisposerSize));
        if (static_cast<s32>(self) == 0)
            return nullptr;
    }

    decomp::be32(self + kIDisposerHeapOff) = 0;
    decomp::be32(self + kIDisposerListNextOff) = 0;
    decomp::be32(self + kIDisposerVtableOff) = kIDisposerVtableEa;
    decomp::be32(self + kIDisposerListPrevOff) = 0;

    const u32 heap_mgr = guest_word(kHeapMgrInstanceEa);
    if (static_cast<s32>(heap_mgr) == 0)
        return ptr_of(self);

    const u32 heap = ea_of(decomp::call<void*>(kFindContainHeap, heap_mgr, self));
    decomp::be32(self + kIDisposerHeapOff) = heap;
    if (static_cast<s32>(heap) != 0)
        decomp::call<void>(kAppendDisposer, heap, self);

    return ptr_of(self);
}

// Address: 0x02A0D45C
void* sub_02A0D45C(void* heap_mgr, void* mem_block)
{
    (void)heap_mgr;

    decomp::call<void>(kLockArchiveMutex, kArchiveMutexEa);

    u32 found = find_contain_heap_in_array(kRootHeapsEa, ea_of(mem_block));
    if (static_cast<s32>(found) == 0)
        found = find_contain_heap_in_array(kIndependentHeapsEa, ea_of(mem_block));

    decomp::call<void>(kUnlockArchiveMutex, kArchiveMutexEa);
    return ptr_of(found);
}

// Address: 0x02A0CB90
void* sub_02A0CB90(void* heap, void* mem_block)
{
    const u32 self = ea_of(heap);
    const u32 block = ea_of(mem_block);

    decomp::call<void>(kLockArchiveMutex, kArchiveMutexEa);

    if (decomp::call<s32>(heap_method(self, kHeapIsIncludeSlot), self, block) == 0)
    {
        unlock_archive_mutex();
        return nullptr;
    }

    u32 mutex = 0;
    if ((guest_word(self + kArchiveFlagsOff) & 1u) != 0)
    {
        mutex = self + kArchiveMutexOff;
        decomp::call<void>(kLockArchiveMutex, mutex);
    }

    const u32 offset = guest_word(self + kHeapChildOffsetOff);
    const u32 sentinel = self + kHeapChildrenOff;
    const u32 end = sentinel - offset;
    u32 child = guest_word(sentinel + kOffsetListHeadOff) - offset;
    while (child != end)
    {
        if (decomp::call<s32>(heap_method(child, kHeapIsIncludeSlot), child, block) != 0)
        {
            const u32 found = ea_of(decomp::call<void*>(kHeapFindContainHeap, child, block));
            if (mutex != 0)
                decomp::call<void>(kUnlockArchiveMutex, mutex);
            unlock_archive_mutex();
            return ptr_of(found);
        }

        const u32 node = child + offset;
        child = guest_word(node + kListNodeNextOff) - offset;
    }

    if (mutex != 0)
        decomp::call<void>(kUnlockArchiveMutex, mutex);
    unlock_archive_mutex();
    return ptr_of(self);
}

// Address: 0x02A0D144
void sub_02A0D144(void* heap, void* disposer)
{
    const u32 self = ea_of(heap);
    u32 mutex = 0;
    if ((guest_word(self + kArchiveFlagsOff) & 1u) != 0)
    {
        mutex = self + kArchiveMutexOff;
        decomp::call<void>(kLockArchiveMutex, mutex);
    }

    const u32 node = ea_of(disposer) + guest_word(self + kHeapDisposerOffsetOff);
    decomp::call<void>(kInsertOffsetListNode, self + kHeapDisposerListOff, node);
    decomp::be32(self + kHeapDisposerCountOff) = guest_word(self + kHeapDisposerCountOff) + 1u;

    if (mutex != 0)
        decomp::call<void>(kUnlockArchiveMutex, mutex);
}

// Address: 0x02A0EF58
s32 sub_02A0EF58(u32 bits)
{
    bits = bits - ((bits >> 1) & 0x55555555u);
    bits = (bits & 0x33333333u) + ((bits >> 2) & 0x33333333u);
    bits = (bits + (bits >> 4)) & 0x0F0F0F0Fu;
    bits = bits + (bits >> 8);
    bits = bits + (bits >> 16);
    return static_cast<s32>(bits & 0x3Fu);
}

// Address: 0x02A13780
u32 sub_02A13780(void* random)
{
    const u32 self = ea_of(random);
    const u32 x = guest_word(self + kRandomWordXOff);
    const u32 y = guest_word(self + kRandomWordYOff);
    const u32 z = guest_word(self + kRandomWordZOff);
    const u32 w = guest_word(self + kRandomWordWOff);
    const u32 t = x ^ (x << 11);
    decomp::be32(self + kRandomWordXOff) = y;
    decomp::be32(self + kRandomWordYOff) = z;
    decomp::be32(self + kRandomWordZOff) = w;
    const u32 next = (w ^ (w >> 19)) ^ (t ^ (t >> 8));
    decomp::be32(self + kRandomWordWOff) = next;
    return next;
}

// Address: 0x0205A5F4
void sub_0205A5F4(void* vec)
{
    const u32 self = ea_of(vec);
    const f32 length = decomp::call<f32>(kVector3Length, self);
    if (length > 0.0f)
    {
        const f32 inv_length = 1.0f / length;
        decomp::bef32(self + kVectorXOff) = decomp::bef32(self + kVectorXOff) * inv_length;
        decomp::bef32(self + kVectorYOff) = decomp::bef32(self + kVectorYOff) * inv_length;
        decomp::bef32(self + kVectorZOff) = decomp::bef32(self + kVectorZOff) * inv_length;
    }
}

namespace {

struct RecipSqrtEntry
{
    u32 offset;
    u32 step;
};

constexpr RecipSqrtEntry kRecipSqrtTable[32] = {
    {0x1a7e800u, 0x568u}, {0x17cb800u, 0x4f3u}, {0x1552800u, 0x48du}, {0x130c000u, 0x435u},
    {0x10f2000u, 0x3e7u}, {0xeff000u, 0x3a2u},  {0xd2e000u, 0x365u},  {0xb7c000u, 0x32eu},
    {0x9e5000u, 0x2fcu},  {0x867000u, 0x2d0u},  {0x6ff000u, 0x2a8u},  {0x5ab800u, 0x283u},
    {0x46a000u, 0x261u},  {0x339800u, 0x243u},  {0x218800u, 0x226u},  {0x105800u, 0x20bu},
    {0x3ffa000u, 0x7a4u}, {0x3c29000u, 0x700u}, {0x38aa000u, 0x670u}, {0x3572000u, 0x5f2u},
    {0x3279000u, 0x584u}, {0x2fb7000u, 0x524u}, {0x2d26000u, 0x4ccu}, {0x2ac0000u, 0x47eu},
    {0x2881000u, 0x43au}, {0x2665000u, 0x3fau}, {0x2468000u, 0x3c2u}, {0x2287000u, 0x38eu},
    {0x20c1000u, 0x35eu}, {0x1f12000u, 0x332u}, {0x1d79000u, 0x30au}, {0x1bf4000u, 0x2e6u},
};

u64 bits_of_f64(double value)
{
    union
    {
        double d;
        u64 u;
    } bits;
    bits.d = value;
    return bits.u;
}

double f64_of_bits(u64 bits)
{
    union
    {
        double d;
        u64 u;
    } value;
    value.u = bits;
    return value.d;
}

double estimate_recip_sqrt(double input)
{
    u64 x = bits_of_f64(input);
    if ((x << 1) == 0)
        return f64_of_bits((x & 0x8000000000000000ull) | 0x7FF0000000000000ull);

    u32 exp = static_cast<u32>(x >> 52) & 0x7FFu;
    if (exp == 0x7FFu)
    {
        if ((x & 0xFFFFFFFFFFFFFull) == 0)
            return static_cast<s64>(x) < 0 ? f64_of_bits(0x7FF8000000000000ull) : 0.0;
        return input;
    }
    if (static_cast<s64>(x) < 0)
        return f64_of_bits(0x7FF8000000000000ull);

    const u32 idx = static_cast<u32>(x >> 48) & 0x1Fu;
    const u32 step_mul = static_cast<u32>(x >> 37) & 0x7FFu;
    const s32 sum = static_cast<s32>(kRecipSqrtTable[idx].offset - kRecipSqrtTable[idx].step * step_mul);
    exp = 1023u - ((exp - 1021u) >> 1);
    x &= ~(0x7FFull << 52);
    x |= static_cast<u64>(exp) << 52;
    x &= ~0xFFFFFFFFFFFFFull;
    x += static_cast<u64>(static_cast<u32>(sum)) << 26;
    return f64_of_bits(x);
}

} // namespace

// Address: 0x02AF96C4
f32 sub_02AF96C4(const void* vec)
{
    const u32 self = ea_of(vec);
    const f32 x = decomp::bef32(self + kVectorXOff);
    const f32 y = decomp::bef32(self + kVectorYOff);
    const f32 z = decomp::bef32(self + kVectorZOff);
    const f32 squared = (x * x + z * z) + y * y;
    if (squared == 0.0f)
        return squared;

    const f32 estimate = static_cast<f32>(estimate_recip_sqrt(static_cast<double>(squared)));
    const f32 refined = (3.0f - (estimate * estimate) * squared) * (estimate * 0.5f);
    return squared * refined;
}

namespace {

constexpr u32 kThreadMgrInstanceEa = 0x101E80A0u;
constexpr u32 kThreadMgrTlsKeyOff = 0x20u;
constexpr u32 kOSGetThreadSpecific = 0x02B07738u;
constexpr u32 kGraphicsVtableOff = 0x0Cu;
constexpr u32 kGraphicsHolderThreadOff = 0x10u;
constexpr u32 kGraphicsNestCountOff = 0x14u;
constexpr u32 kGraphicsCriticalSectionOff = 0x18u;
constexpr u32 kLockDrawContextImplSlot = 0x8Cu;
constexpr u32 kUnlockDrawContextImplSlot = 0x94u;

} // namespace

// Address: 0x02A07A54
void sub_02A07A54(void* graphics)
{
    const u32 self = ea_of(graphics);
    const u32 thread_mgr = guest_word(kThreadMgrInstanceEa);
    const u32 tls_key = guest_word(thread_mgr + kThreadMgrTlsKeyOff);
    const u32 thread = ea_of(decomp::call<void*>(kOSGetThreadSpecific, tls_key));
    const u32 owner = guest_word(self + kGraphicsHolderThreadOff);
    const s32 nest = static_cast<s32>(guest_word(self + kGraphicsNestCountOff));
    if (thread == owner && nest > 0)
    {
        decomp::be32(self + kGraphicsNestCountOff) = static_cast<u32>(nest + 1);
        return;
    }

    decomp::call<void>(kLockArchiveMutex, self + kGraphicsCriticalSectionOff);
    const u32 lock_impl = guest_word(guest_word(self + kGraphicsVtableOff) + kLockDrawContextImplSlot);
    decomp::call<void>(lock_impl, self);
    decomp::be32(self + kGraphicsHolderThreadOff) = thread;
    decomp::be32(self + kGraphicsNestCountOff) = 1u;
}

// Address: 0x02A07AF8
void sub_02A07AF8(void* graphics)
{
    const u32 self = ea_of(graphics);
    const u32 thread_mgr = guest_word(kThreadMgrInstanceEa);
    const u32 tls_key = guest_word(thread_mgr + kThreadMgrTlsKeyOff);
    decomp::call<void*>(kOSGetThreadSpecific, tls_key);

    const u32 nest = guest_word(self + kGraphicsNestCountOff) - 1u;
    decomp::be32(self + kGraphicsNestCountOff) = nest;
    if (nest != 0)
        return;

    decomp::be32(self + kGraphicsHolderThreadOff) = 0;
    const u32 unlock_impl = guest_word(guest_word(self + kGraphicsVtableOff) + kUnlockDrawContextImplSlot);
    decomp::call<void>(unlock_impl, self);
    decomp::call<void>(kUnlockArchiveMutex, self + kGraphicsCriticalSectionOff);
}

namespace {

constexpr u32 kLayerSetDisplayType = 0x02A37694u;
constexpr u32 kLayerInitRenderSteps = 0x02A386B8u;
constexpr u32 kLayerRendererOff = 0x10u;
constexpr u32 kLayerDisplayTypeOff = 0x54u;
constexpr u32 kLayerViewportOff = 0x14u;
constexpr u32 kLayerViewportYOff = 0x18u;
constexpr u32 kLayerViewportWidthOff = 0x1Cu;
constexpr u32 kLayerViewportHeightOff = 0x20u;
constexpr u32 kLayerViewportPostureOff = 0x24u;
constexpr u32 kLayerFlagsOff = 0x4Cu;
constexpr u32 kLayerIndexOff = 0x64u;
constexpr u32 kLayerFlagInit = 0x20u;
constexpr u32 kRendererDisplayStride = 0x6C4u;
constexpr u32 kRendererDisplayViewportXOff = 0x62Cu;
constexpr u32 kRendererDisplayViewportYOff = 0x630u;
constexpr u32 kRendererDisplayViewportWidthOff = 0x634u;
constexpr u32 kRendererDisplayViewportHeightOff = 0x638u;
constexpr u32 kRendererDisplayViewportPostureOff = 0x63Cu;
constexpr u32 kRendererLayerCountOff = 0xDA8u;
constexpr u32 kRendererLayerPtrsOff = 0xDACu;
constexpr u32 kRendererFlagOff = 0xDB0u;
constexpr u16 kRendererFlagLayerInit = 1u;

} // namespace

// Address: 0x02A3AEE8
void sub_02A3AEE8(void* renderer, void* layer, s32 layer_index, void* name, u32 display_type, void* heap)
{
    (void)name;

    const u32 renderer_ea = ea_of(renderer);
    const u32 layer_ea = ea_of(layer);
    decomp::be32(layer_ea + kLayerRendererOff) = renderer_ea;
    decomp::be32(layer_ea + kLayerIndexOff) = static_cast<u32>(layer_index);
    decomp::be32(layer_ea + kLayerFlagsOff) = guest_word(layer_ea + kLayerFlagsOff) | kLayerFlagInit;

    decomp::call<void>(kLayerSetDisplayType, layer_ea, display_type);
    decomp::call<void>(kLayerInitRenderSteps, layer_ea, ea_of(heap));

    const u32 display_ea = renderer_ea + display_type * kRendererDisplayStride;
    decomp::bef32(layer_ea + kLayerViewportOff) = decomp::bef32(display_ea + kRendererDisplayViewportXOff);
    decomp::bef32(layer_ea + kLayerViewportYOff) = decomp::bef32(display_ea + kRendererDisplayViewportYOff);
    decomp::bef32(layer_ea + kLayerViewportWidthOff) =
        decomp::bef32(display_ea + kRendererDisplayViewportWidthOff);
    decomp::bef32(layer_ea + kLayerViewportHeightOff) =
        decomp::bef32(display_ea + kRendererDisplayViewportHeightOff);
    decomp::be32(layer_ea + kLayerViewportPostureOff) =
        guest_word(display_ea + kRendererDisplayViewportPostureOff);

    u32 slot = guest_word(renderer_ea + kRendererLayerPtrsOff);
    if (static_cast<u32>(layer_index) < guest_word(renderer_ea + kRendererLayerCountOff))
        slot += static_cast<u32>(layer_index) << 2;
    decomp::be32(slot) = layer_ea;

    decomp::be16(renderer_ea + kRendererFlagOff) =
        static_cast<u16>(decomp::be16(renderer_ea + kRendererFlagOff) | kRendererFlagLayerInit);
}

// Address: 0x02A37694
void sub_02A37694(void* layer, u32 display_type)
{
    const u32 layer_ea = ea_of(layer);
    if (guest_word(layer_ea + kLayerDisplayTypeOff) == display_type)
        return;

    const u32 renderer_ea = guest_word(layer_ea + kLayerRendererOff);
    decomp::be32(layer_ea + kLayerDisplayTypeOff) = display_type;
    decomp::be16(renderer_ea + kRendererFlagOff) =
        static_cast<u16>(decomp::be16(renderer_ea + kRendererFlagOff) | kRendererFlagLayerInit);
}

namespace {

constexpr u32 kLayerVtableOff = 0x0Cu;
constexpr u32 kLayerGetRenderStepNumSlot = 0x24u;
constexpr u32 kLayerGetRenderStepNameSlot = 0x2Cu;
constexpr u32 kLayerInitializeSlot = 0x34u;
constexpr u32 kLayerRenderStepCountOff = 0x80u;
constexpr u32 kLayerRenderStepPtrsOff = 0x84u;
constexpr u32 kLayerDebugNameCountOff = 0x3C4u;
constexpr u32 kLayerDebugNamePtrsOff = 0x3C8u;
constexpr u32 kRenderStepSize = 0x414u;
constexpr u32 kRenderStepCtor = 0x02A3B484u;
constexpr u32 kLayerDebugUpdate = 0x02A37840u;
constexpr u32 kLayerDebugUpdateFlag = 3u;
constexpr u32 kFixedSafeString512Size = 0x20Cu;
constexpr u32 kFixedSafeString512Count = 2u;
constexpr u32 kFixedSafeString512Bytes = 0x418u;
constexpr u32 kBufferedSafeStringSize = 0x0Cu;
constexpr u32 kFixedSafeString512BufSize = 0x200u;
constexpr u32 kFixedSafeString512BufOff = 0x0Cu;
constexpr u32 kFixedSafeString512LastOff = 0x20Bu;
constexpr u32 kBufferedSafeStringVtblEa = 0x101B808Cu;
constexpr u32 kFixedSafeStringBaseVtblEa = 0x101B81F4u;
constexpr u32 kFixedSafeString512VtblEa = 0x101B820Cu;
constexpr u32 kLayerInitFrameSize = 0x30u;
constexpr u32 kLayerInitNameOutOff = 8u;
constexpr u32 kHeapAllocAlign = 4u;

void guest_store_byte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

u32 layer_method(u32 layer_ea, u32 slot)
{
    return guest_word(guest_word(layer_ea + kLayerVtableOff) + slot);
}

u32 resolve_layer_heap(u32 heap_ea)
{
    if (static_cast<s32>(heap_ea) != 0)
        return heap_ea;
    return ea_of(decomp::call<void*>(kGetCurrentHeap, guest_word(kHeapMgrInstanceEa)));
}

u32 heap_try_alloc(u32 heap_ea, u32 size)
{
    return ea_of(decomp::call<void*>(
        heap_method(heap_ea, kHeapTryAllocSlot), heap_ea, size, kHeapAllocAlign));
}

void construct_fixed_safe_string_512(u32 self)
{
    u32 buffered = self;
    if (static_cast<s32>(buffered) == 0)
        buffered = ea_of(decomp::call<void*>(kOperatorNew, kBufferedSafeStringSize));
    if (static_cast<s32>(buffered) != 0)
    {
        decomp::be32(buffered + 8u) = kFixedSafeString512BufSize;
        decomp::be32(buffered) = self + kFixedSafeString512BufOff;
        decomp::be32(buffered + 4u) = kBufferedSafeStringVtblEa;
        guest_store_byte(self + kFixedSafeString512LastOff, 0);
    }

    const u32 top = guest_word(self);
    decomp::be32(self + 4u) = kFixedSafeStringBaseVtblEa;
    guest_store_byte(top, 0);
    decomp::be32(self + 4u) = kFixedSafeString512VtblEa;
}

} // namespace

// Address: 0x02A386B8
void sub_02A386B8(void* layer, void* heap)
{
    const u32 layer_ea = ea_of(layer);
    const u32 heap_arg = ea_of(heap);
    const s32 step_count =
        decomp::call<s32>(layer_method(layer_ea, kLayerGetRenderStepNumSlot), layer_ea);

    if (step_count > 0)
    {
        const u32 step_heap = resolve_layer_heap(heap_arg);
        const u32 steps = heap_try_alloc(step_heap, static_cast<u32>(step_count) * kRenderStepSize);
        s32 remain = step_count;
        if (remain <= 0)
            remain = 1;
        u32 offset = 0;
        while (remain != 0)
        {
            const u32 step = steps + offset;
            if (step != 0)
                decomp::call<void>(kRenderStepCtor, step);
            remain -= 1;
            offset += kRenderStepSize;
        }
        if (steps != 0)
        {
            decomp::be32(layer_ea + kLayerRenderStepPtrsOff) = steps;
            decomp::be32(layer_ea + kLayerRenderStepCountOff) = static_cast<u32>(step_count);
        }
    }

    const u32 name_heap = resolve_layer_heap(heap_arg);
    const u32 names = heap_try_alloc(name_heap, kFixedSafeString512Bytes);
    u32 name_offset = 0;
    s32 name_remain = static_cast<s32>(kFixedSafeString512Count);
    while (name_remain != 0)
    {
        const u32 name = names + name_offset;
        if (name != 0)
            construct_fixed_safe_string_512(name);
        name_remain -= 1;
        name_offset += kFixedSafeString512Size;
    }
    if (names != 0)
    {
        decomp::be32(layer_ea + kLayerDebugNamePtrsOff) = names;
        decomp::be32(layer_ea + kLayerDebugNameCountOff) = kFixedSafeString512Count;
    }

    const u32 stored_count = guest_word(layer_ea + kLayerRenderStepCountOff);
    const u32 stored_steps = guest_word(layer_ea + kLayerRenderStepPtrsOff);
    const u32 stored_end = stored_steps + stored_count * kRenderStepSize;
    const u32 name_out = decomp::guest_gpr(1) - kLayerInitFrameSize + kLayerInitNameOutOff;
    u32 step = stored_steps;
    while (step != stored_end)
    {
        const u32 index = (step - stored_steps) / kRenderStepSize;
        decomp::call<void>(
            layer_method(layer_ea, kLayerGetRenderStepNameSlot), layer_ea, name_out, index);
        step += kRenderStepSize;
    }

    decomp::call<void>(kLayerDebugUpdate, layer_ea, kLayerDebugUpdateFlag);
    decomp::call<void>(layer_method(layer_ea, kLayerInitializeSlot), layer_ea, heap_arg);
}
