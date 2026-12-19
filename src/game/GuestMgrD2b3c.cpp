#include <game/GuestMgrD2b3c.h>

namespace {

constexpr u32 kListSentinelOff = 0x2A0D0u;
constexpr u32 kListNextOff = 0x4u;
constexpr u32 kListCountOff = 0x8u;
constexpr u32 kFreeHeadOff = 0xCu;
constexpr u32 kNodeOwnerBack = 0xD8u;
constexpr u32 kDestroyFlag = 2u;

constexpr u32 kListUnlink = 0x029F1A70u;
constexpr u32 kOwnerDestroy = 0x024E29B8u;
constexpr u32 kPointedWordOff = 0x14u;
constexpr u32 kHeapFree = 0x029F1748u;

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

// Address: 0x024D9A50
void sub_024D9A50(void* mgr)
{
    const u32 list_ea = ptr_ea(mgr) + kListSentinelOff;
    u32 node_ea = guest_word(list_ea + kListNextOff);
    if (node_ea == list_ea)
        return;

    do
    {
        const u32 next_ea = guest_word(node_ea + kListNextOff);
        decomp::call<void>(kListUnlink, guest_ptr(node_ea));

        const u32 owner_ea = node_ea - kNodeOwnerBack;
        guest_word(list_ea + kListCountOff, guest_word(list_ea + kListCountOff) - 1u);
        decomp::call<void>(kOwnerDestroy, guest_ptr(owner_ea), kDestroyFlag);

        guest_word(owner_ea, guest_word(list_ea + kFreeHeadOff));
        guest_word(list_ea + kFreeHeadOff, owner_ea);
        node_ea = next_ea;
    } while (node_ea != list_ea);
}

// Address: 0x024E29B8
void sub_024E29B8(void* obj, u32 destroy_flag)
{
    const u32 obj_ea = ptr_ea(obj);
    if (obj_ea == 0u)
        return;

    const u32 pointed_ea = guest_word(obj_ea);
    if (pointed_ea != 0u)
        guest_word(pointed_ea + kPointedWordOff, 0u);

    if ((destroy_flag & 1u) != 0u)
        decomp::call<void>(kHeapFree, obj);
}
