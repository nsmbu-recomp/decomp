#include <distant_view/DistantViewMgr.h>

// Address: 0x022A76E0
DistantViewMgr* DistantViewMgr::createInstance(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101CD394u;
    constexpr u32 kStaticDisposerEa = 0x101CD398u;
    constexpr u32 kSingletonDisposerVtbl = 0x10058464u;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<DistantViewMgr*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x1460u, heap, 4u);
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
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x022A72E8u, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<DistantViewMgr*>(static_cast<uintptr_t>(constructed_ea));
}
