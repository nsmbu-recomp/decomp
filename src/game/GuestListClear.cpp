#include <game/GuestListClear.h>

namespace {

constexpr u32 kListPrevOff = 0x0u;
constexpr u32 kListNextOff = 0x4u;
constexpr u32 kListCountOff = 0x8u;

u32 ptr_ea(const void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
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

// Address: 0x029F1E4C
void sub_029F1E4C(void* list)
{
    const u32 list_ea = ptr_ea(list);
    u32 node_ea = guest_word(list_ea + kListNextOff);
    while (node_ea != list_ea)
    {
        const u32 next_ea = guest_word(node_ea + kListNextOff);
        guest_word(node_ea + kListNextOff, 0u);
        guest_word(node_ea + kListPrevOff, 0u);
        node_ea = next_ea;
    }

    guest_word(list_ea + kListPrevOff, list_ea);
    guest_word(list_ea + kListNextOff, list_ea);
    guest_word(list_ea + kListCountOff, 0u);
}
