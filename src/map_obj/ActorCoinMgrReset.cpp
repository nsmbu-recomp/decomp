#include <map_obj/ActorCoinMgr.h>

namespace {

constexpr u32 kSpawnCountAOff = 0x8410u;
constexpr u32 kSpawnCountBOff = 0x8414u;

u32 self_ea(const void* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

}  // namespace

// Address: 0x026CA4F8
void ActorCoinMgr::sub_026CA4F8()
{
    const u32 mgr_ea = self_ea(this);
    decomp::be32(mgr_ea + kSpawnCountAOff) = 0u;
    decomp::be32(mgr_ea + kSpawnCountBOff) = 0u;
}

// Address: 0x026CA2C0
void ActorCoinMgr::sub_026CA2C0()
{
    const u32 mgr_ea = self_ea(this);
    for (u32 i = 0; i < 0x100u; ++i)
    {
        const u32 slot_ea = mgr_ea + 0x10u + i * 0x18u;
        decomp::be32(slot_ea + 0x0Cu) = 0u;
        decomp::be32(slot_ea + 0x10u) = 0u;
        *reinterpret_cast<u8*>(static_cast<uintptr_t>(slot_ea + 0x14u)) = 0u;
    }
}
