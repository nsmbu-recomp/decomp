#include <actor/ActorCreateMgrDeferredCoin.h>

#include <actor/ActorCreateParam.h>
#include <actor/ActorMgr.h>
#include <actor/Profile.h>

extern "C" double vm_ldf32(uint32_t ea);

namespace {

constexpr u32 kMapObjXyStepEa = 0x10000AE8u;
constexpr u32 kActorCoinSpawnZEa = 0x10000B34u;

}  // namespace

// Address: 0x02005F54
void ActorCreateMgr::sub_02005F54(u8* spawn_flag_ptr, f32 pos_x, f32 pos_y)
{
    const f32 map_obj_step = static_cast<f32>(vm_ldf32(kMapObjXyStepEa));
    const f32 spawn_x = pos_x - map_obj_step;
    const f32 spawn_y = pos_y + map_obj_step;
    const f32 spawn_z = static_cast<f32>(vm_ldf32(kActorCoinSpawnZEa));

    ActorCreateParam param;
    param.param_0 = 0;
    param.param_1 = 0;
    param.parent_id = ActorUniqueID(0);
    param.profile = Profile::get(ProfileInfo::cProfileID_ActorCoin);
    param.position.x = spawn_x;
    param.position.y = spawn_y;
    param.position.z = spawn_z;
    param.angle = 0;
    param.param_ex_0.course.layer = 0;
    param.param_ex_0.course.switch_flag_0 = 0;
    param.param_ex_0.course.switch_flag_1 = 0;
    param.param_ex_1.course.movement_id = 0;
    param.param_ex_1.course.link_id = 0;
    param.param_ex_1.course.init_state_flag = 0;
    param._28 = spawn_flag_ptr;

    ActorMgr::instance()->createImmediately(param, ActorMgr::cCreateOption_ActiveLater);

    *spawn_flag_ptr |= 1u;
}
