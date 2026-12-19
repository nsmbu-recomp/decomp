#include <actor/AttentionMgr.h>

// Address: 0x0200CC0C
AttentionMgr* AttentionMgr::createInstance(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101C30E8u;
    constexpr u32 kStaticDisposerEa = 0x101C30ECu;
    constexpr u32 kSingletonDisposerVtbl = 0x10001354u;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<AttentionMgr*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x24u, heap, 4u);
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
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x0200CB88u, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<AttentionMgr*>(static_cast<uintptr_t>(constructed_ea));
}

// Constructs the AttentionMgr singleton.
// A null this allocates the 0x24 object; a failed allocation returns without constructing.
// Writes the class vtable, default-constructs mLookatList, then sets the list node offset.
// Nested operator new stays as decomp::call.
// Address: 0x0200CB88
AttentionMgr::AttentionMgr()
{
    constexpr u32 kOperatorNew = 0x029F1594u;
    constexpr u32 kAttentionMgrVtbl = 0x10001364u;
    constexpr u32 kLookatListOff = 0x10u;
    constexpr u32 kLookatListBytes = 0x10u;
    constexpr u32 kVtblOff = 0x20u;
    constexpr u32 kLookatListOffsetOff = 0x1Cu;

    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(kOperatorNew, 0x24u));
        if (obj == 0)
            return;
    }

    const u32 self_ea = static_cast<u32>(obj);
    decomp::be32(self_ea + kVtblOff) = kAttentionMgrVtbl;

    uintptr_t list = obj + kLookatListOff;
    if (static_cast<u32>(list) == 0u)
        list = reinterpret_cast<uintptr_t>(decomp::call<void*>(kOperatorNew, kLookatListBytes));

    if (list != 0)
    {
        const u32 list_ea = static_cast<u32>(list);
        decomp::be32(list_ea + 4u) = list_ea;
        decomp::be32(list_ea) = list_ea;
        decomp::be32(list_ea + 8u) = 0u;
        decomp::be32(list_ea + 0xCu) = 0xFFFFFFFFu;
    }

    decomp::be32(self_ea + kLookatListOffsetOff) =
        static_cast<u32>(offsetof(AttentionLookat, mListNode));
}
