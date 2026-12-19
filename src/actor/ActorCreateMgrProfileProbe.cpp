#include <actor/ActorCreateMgrProfileProbe.h>

#include <actor/ActorBase.h>
#include <actor/ProfileInfo.h>

// Address: 0x0200C98C
bool sub_0200C98C(const s32* profile_id)
{
    const u32 profile_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(profile_id));
    const s32 id = static_cast<s32>(decomp::be32(profile_ea));
    return id == ProfileInfo::cProfileID_113 ||
           id == ProfileInfo::cProfileID_114 ||
           id == ProfileInfo::cProfileID_115 ||
           id == ProfileInfo::cProfileID_116;
}

// Address: 0x0200C9E0
bool sub_0200C9E0(const ActorBase* actor)
{
    const s32 profile_id = decomp::call<s32>(0x02002C80u, actor);
    const u32 profile_slot_ea = decomp::guest_gpr(1) - 0x10u + 8u;
    decomp::be32(profile_slot_ea) = static_cast<u32>(profile_id);
    return decomp::call<bool>(
        0x0200C98Cu,
        reinterpret_cast<const s32*>(static_cast<uintptr_t>(profile_slot_ea)));
}
