#include <game/GuestMgrD2b88.h>

namespace {

constexpr u32 kSlotBaseOff = 0x10u;
constexpr u32 kSlotStride = 0x38u;
constexpr u32 kSlotCount = 5u;
constexpr u32 kSlotWord2COff = 0x2Cu;
constexpr u32 kUnregisterMgrEa = 0x101F8A50u;
constexpr u32 kUnregisterSlot = 0x02A52B38u;

u32 ptr_ea(const void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
}

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

void guest_word(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

}  // namespace

// Address: 0x024DE8D0
void sub_024DE8D0(void* mgr, u32 slot)
{
    const u32 slots_ea = ptr_ea(mgr) + kSlotBaseOff;
    const u32 index = slot < kSlotCount ? slot : 0u;
    const u32 slot_ea = slots_ea + index * kSlotStride;
    const u32 slot_ptr = guest_word(slot_ea);
    const u32 unregister_ea = guest_word(kUnregisterMgrEa);

    decomp::call<void>(kUnregisterSlot, guest_ptr(unregister_ea), guest_ptr(slot_ptr));

    guest_word(slot_ea, 0u);
    guest_word(slot_ea + kSlotWord2COff, 0u);
}
