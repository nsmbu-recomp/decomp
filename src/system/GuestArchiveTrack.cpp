#include <system/GuestArchiveTrack.h>

namespace {

constexpr u32 kThreadMgrInstanceEa = 0x101E80A0u;
constexpr u32 kThreadMgrTlsKeyOff = 0x20u;
constexpr u32 kThreadCurrentHeapOff = 0x6Cu;
constexpr u32 kOSGetThreadSpecific = 0x02B07738u;

u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

void guest_word(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

u32 ea_of(const void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
}

void* ptr_of(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

} // namespace

// Address: 0x02A0D584
void* sub_02A0D584(void* heap_mgr, void* heap)
{
    (void)heap_mgr;

    const u32 thread_mgr = guest_word(kThreadMgrInstanceEa);
    const u32 tls_key = guest_word(thread_mgr + kThreadMgrTlsKeyOff);
    const u32 thread = ea_of(decomp::call<void*>(kOSGetThreadSpecific, tls_key));
    const u32 previous = guest_word(thread + kThreadCurrentHeapOff);
    guest_word(thread + kThreadCurrentHeapOff, ea_of(heap));
    return ptr_of(previous);
}

// Address: 0x02A0D554
void* sub_02A0D554(void* heap_mgr)
{
    (void)heap_mgr;

    const u32 thread_mgr = guest_word(kThreadMgrInstanceEa);
    const u32 tls_key = guest_word(thread_mgr + kThreadMgrTlsKeyOff);
    const u32 thread = ea_of(decomp::call<void*>(kOSGetThreadSpecific, tls_key));
    return ptr_of(guest_word(thread + kThreadCurrentHeapOff));
}

namespace {

constexpr u32 kLockArchiveMutex = 0x02A18F20u;
constexpr u32 kUnlockArchiveMutex = 0x02A18F54u;
constexpr u32 kInsertArchiveFreeBlock = 0x02A0A5F8u;
constexpr u32 kInsertOffsetListNode = 0x029F1A50u;
constexpr u32 kCoalesceArchiveFreeBlocks = 0x02A0A524u;
constexpr u32 kArchiveBlockOff = 0x18u;
constexpr u32 kArchiveSizeOff = 0x1Cu;
constexpr u32 kArchivePlaceFlagOff = 0x4Cu;
constexpr u32 kArchiveMutexOff = 0x50u;
constexpr u32 kArchiveFlagsOff = 0x8Cu;
constexpr u32 kArchiveFreeListOff = 0x94u;
constexpr u32 kArchiveFreeListNextOff = 0x98u;
constexpr u32 kArchiveFreeListBaseOff = 0xA0u;
constexpr u32 kArchiveObjectSize = 0xB4u;
constexpr u32 kArchiveFreeOverhead = 0xC4u;
constexpr u32 kOffsetListCountOff = 8u;
constexpr u32 kOffsetListNextOff = 4u;

} // namespace

// Address: 0x02A0A6A8
void sub_02A0A6A8(void* archive)
{
    const u32 self = ea_of(archive);
    u32 mutex = 0;
    if ((guest_word(self + kArchiveFlagsOff) & 1u) != 0)
    {
        mutex = self + kArchiveMutexOff;
        decomp::call<void>(kLockArchiveMutex, mutex);
    }

    u32 header = 0;
    if (static_cast<s32>(guest_word(self + kArchivePlaceFlagOff)) == 1)
        header = self + kArchiveObjectSize;
    else
        header = guest_word(self + kArchiveBlockOff);

    if (header != 0)
    {
        guest_word(header + 0u, 0);
        guest_word(header + 8u, 0);
        guest_word(header + 0xCu, 0);
        guest_word(header + 4u, 0);
        guest_word(header + 8u, guest_word(self + kArchiveSizeOff) - kArchiveFreeOverhead);
    }
    else
    {
        guest_word(8u, guest_word(self + kArchiveSizeOff) - kArchiveFreeOverhead);
    }

    decomp::call<void>(kInsertArchiveFreeBlock, self, header);

    if (mutex != 0)
        decomp::call<void>(kUnlockArchiveMutex, mutex);
}

// Address: 0x02A0A7A8
void sub_02A0A7A8(void* archive)
{
    sub_02A0A6A8(archive);
}

// Address: 0x02A0A5F8
void sub_02A0A5F8(void* archive, void* header)
{
    const u32 self = ea_of(archive);
    const u32 header_off = ea_of(header);
    const u32 base = guest_word(self + kArchiveFreeListBaseOff);
    const u32 list = self + kArchiveFreeListOff;
    const u32 sentinel_off = list - base;
    u32 node_off = guest_word(self + kArchiveFreeListNextOff) - base;

    if (node_off != sentinel_off)
    {
        for (;;)
        {
            if (node_off > header_off)
            {
                decomp::call<void>(kInsertOffsetListNode, node_off + base, header_off + base);
                guest_word(list + kOffsetListCountOff, guest_word(list + kOffsetListCountOff) + 1u);
                decomp::call<void>(kCoalesceArchiveFreeBlocks, self);
                return;
            }

            node_off = guest_word(node_off + base + kOffsetListNextOff) - base;
            if (node_off == sentinel_off)
                break;
        }
    }

    decomp::call<void>(kInsertOffsetListNode, list, header_off + base);
    guest_word(list + kOffsetListCountOff, guest_word(list + kOffsetListCountOff) + 1u);
    decomp::call<void>(kCoalesceArchiveFreeBlocks, self);
}

namespace {

constexpr u32 kUnlinkOffsetListNode = 0x029F1A70u;
constexpr u32 kOffsetListMemberOff = 0xCu;
constexpr u32 kFreeSizeOff = 8u;
constexpr u32 kFreeExtraOff = 0xCu;
constexpr u32 kFreeHeaderSize = 0x10u;

} // namespace

// Address: 0x02A0A524
void sub_02A0A524(void* archive)
{
    const u32 self = ea_of(archive);
    const u32 list = self + kArchiveFreeListOff;
    const u32 base = guest_word(self + kArchiveFreeListBaseOff);
    u32 sentinel_off = list - base;
    u32 node_off = guest_word(self + kArchiveFreeListNextOff) - base;

    if (node_off == sentinel_off)
        return;

    for (;;)
    {
        const u32 extra = guest_word(node_off + kFreeExtraOff);
        const u32 next_ptr = guest_word(node_off + base + kOffsetListNextOff);
        const u32 size = guest_word(node_off + kFreeSizeOff);
        const u32 next_off = next_ptr - base;

        if (next_off == sentinel_off)
            return;

        if (node_off + extra + kFreeHeaderSize + size == next_off)
        {
            const u32 next_size = guest_word(next_off + kFreeSizeOff);
            const u32 next_extra = guest_word(next_off + kFreeExtraOff);
            guest_word(node_off + kFreeSizeOff, size + next_size + next_extra + kFreeHeaderSize);

            decomp::call<void>(kUnlinkOffsetListNode, next_off + guest_word(list + kOffsetListMemberOff));

            sentinel_off = list - guest_word(list + kOffsetListMemberOff);
            guest_word(list + kOffsetListCountOff, guest_word(list + kOffsetListCountOff) - 1u);
            if (node_off == sentinel_off)
                return;
            continue;
        }

        node_off = next_off;
        if (node_off == sentinel_off)
            return;
    }
}

namespace {

constexpr u32 kListNodePrevOff = 0u;
constexpr u32 kListNodeNextOff = 4u;

} // namespace

// Address: 0x029F1A50
void sub_029F1A50(void* before, void* node)
{
    const u32 before_ea = ea_of(before);
    const u32 node_ea = ea_of(node);
    const u32 prev_ea = guest_word(before_ea + kListNodePrevOff);

    guest_word(before_ea + kListNodePrevOff, node_ea);
    guest_word(node_ea + kListNodeNextOff, before_ea);
    guest_word(node_ea + kListNodePrevOff, prev_ea);
    if (prev_ea != 0)
        guest_word(prev_ea + kListNodeNextOff, node_ea);
}
