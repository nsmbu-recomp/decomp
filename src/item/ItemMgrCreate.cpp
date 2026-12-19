#include <item/ItemMgr.h>

// Address: 0x0251DE24
ItemMgr* ItemMgr::createInstance(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101D2F80u;
    constexpr u32 kStaticDisposerEa = 0x101D2F84u;
    constexpr u32 kSingletonDisposerVtbl = 0x100C0E50u;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<ItemMgr*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x10u, heap, 4u);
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
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x0251DDF8u, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<ItemMgr*>(static_cast<uintptr_t>(constructed_ea));
}

// Address: 0x0251DDF8
ItemMgr::ItemMgr()
{
    if (static_cast<uintptr_t>(decomp::guest_gpr(3)) == 0)
        (void)decomp::call<void*>(0x029F1594u, 0x10u);
}
