#include <actor/ActorCreateMgrDeferredFloat.h>

#include <actor/ActorCreateParam.h>
#include <actor/ActorMgr.h>
#include <actor/Profile.h>
#include <actor/ProfileInfo.h>

extern "C" double vm_ldf32(uint32_t ea);

namespace {

constexpr u32 kActorXyBiasEa = 0x10000B04u;
constexpr u32 kSpawnZEa = 0x10000B34u;

}  // namespace

// Address: 0x02006040
void ActorCreateMgr::sub_02006040(
    u8* spawn_flag_ptr, u32 record_index, f32 pos_x, f32 pos_y)
{
    const f32 actor_xy_bias = static_cast<f32>(vm_ldf32(kActorXyBiasEa));
    const f32 spawn_z = static_cast<f32>(vm_ldf32(kSpawnZEa));

    ActorCreateParam param;
    param.param_0 = record_index << 12;
    param.profile = Profile::get(ProfileInfo::cProfileID_1AA);
    param.position.x = pos_x - actor_xy_bias;
    param.position.y = pos_y + actor_xy_bias;
    param.position.z = spawn_z;
    param._28 = spawn_flag_ptr;

    ActorMgr::instance()->createImmediately(param, ActorMgr::cCreateOption_ActiveLater);

    *spawn_flag_ptr |= 1u;
}
