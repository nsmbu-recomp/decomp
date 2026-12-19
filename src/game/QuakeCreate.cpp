#include <game/Quake.h>

// Address: 0x024C47B4
Quake* Quake::createInstance(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101D1660u;
    constexpr u32 kStaticDisposerEa = 0x101D1664u;
    constexpr u32 kSingletonDisposerVtbl = 0x100B7CF0u;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<Quake*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x58u, heap, 4u);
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
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x024C46CCu, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<Quake*>(static_cast<uintptr_t>(constructed_ea));
}

// Constructs the Quake object. A null this allocates 0x58 bytes; a failed
// allocation returns without initializing. Zeros the two 0x14 blocks at
// +0x10 and +0x24, clears the flag and nearby fields, sets mOffset to
// (0, 0), and writes 0.0 into the float slots from +0x10 through +0x34.
// Address: 0x024C46CC
Quake::Quake()
{
    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x58u));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return;
        }
    }

    decomp::call<void>(0x02AFA55Cu, reinterpret_cast<void*>(obj + 0x10u), 0x14u);
    decomp::call<void>(0x02AFA55Cu, reinterpret_cast<void*>(obj + 0x24u), 0x14u);

    const f32 zero = 0.0f;
    const u32 obj_ea = static_cast<u32>(obj);
    u8* const bytes = reinterpret_cast<u8*>(obj);

    decomp::be32(obj_ea + 0x44u) = 0u;
    decomp::be32(obj_ea + 0x3Cu) = 0u;
    bytes[0x40] = 0;
    bytes[0x41] = 0;
    decomp::be32(obj_ea + 0x38u) = 0u;
    decomp::be32(obj_ea + 0x48u) = 0u;

    uintptr_t offset = obj + 0x4Cu;
    if (static_cast<u32>(offset) == 0u)
    {
        offset = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 8u));
        if (offset != 0)
        {
            const u32 offset_ea = static_cast<u32>(offset);
            decomp::bef32(offset_ea + 4u) = zero;
            decomp::bef32(offset_ea) = zero;
        }
    }
    else
    {
        const u32 offset_ea = static_cast<u32>(offset);
        decomp::bef32(offset_ea + 4u) = zero;
        decomp::bef32(offset_ea) = zero;
    }

    decomp::bef32(obj_ea + 0x24u) = zero;
    decomp::bef32(obj_ea + 0x30u) = zero;
    decomp::bef32(obj_ea + 0x18u) = zero;
    decomp::bef32(obj_ea + 0x34u) = zero;
    decomp::be32(obj_ea + 0x54u) = 0u;
    decomp::bef32(obj_ea + 0x28u) = zero;
    decomp::bef32(obj_ea + 0x14u) = zero;
    decomp::bef32(obj_ea + 0x1Cu) = zero;
    decomp::bef32(obj_ea + 0x20u) = zero;
    decomp::bef32(obj_ea + 0x10u) = zero;
    decomp::bef32(obj_ea + 0x2Cu) = zero;

    decomp::set_guest_gpr(3, obj_ea);
}
