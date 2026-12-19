#include <map_obj/ActorBlockMakeDRC.h>

namespace {

constexpr u32 kActorBgCollisionMgrInstanceEa = 0x101C9360u;
constexpr u32 kGuestRegisterTouchDrcHold = 0x02192BF4u;
constexpr u32 kActorIsActiveOff = 0x0Fu;
constexpr u32 kBoxBgCollisionOff = 0x17D8u;

}  // namespace

// Address: 0x026B0C80
void ActorBlockMakeDRC::sub_026B0C80()
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(self_ea + kActorIsActiveOff)) = 1u;

    const u32 mgr_ea = decomp::be32(kActorBgCollisionMgrInstanceEa);
    decomp::call<void>(
        kGuestRegisterTouchDrcHold,
        reinterpret_cast<void*>(static_cast<uintptr_t>(mgr_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(self_ea + kBoxBgCollisionOff)));
}
