#include <actor/ActorCreateMgrFrameSuppressA.h>

#include <actor/ActorCreateMgr.h>

extern "C" double vm_ldf32(uint32_t ea);

namespace {

constexpr u32 kBgScrollMgrInstanceEa = 0x101E7C54u;
constexpr u32 kScreenPrevMinXOff = 0x38u;
constexpr u32 kScreenLeftOff = 0x70u;
constexpr u32 kScreenMoveEpsilonEa = 0x10000B38u;

}  // namespace

// Address: 0x02007204
u32 sub_02007204(ActorCreateMgr* mgr)
{
    (void)mgr;

    const u32 scroll_mgr = decomp::be32(kBgScrollMgrInstanceEa);
    const f32 prev_min_x = decomp::bef32(scroll_mgr + kScreenPrevMinXOff);
    const f32 screen_left = decomp::bef32(scroll_mgr + kScreenLeftOff);
    const f32 delta = screen_left - prev_min_x;
    const f32 abs_delta = (delta < 0.0f) ? -delta : delta;
    const f32 epsilon = static_cast<f32>(vm_ldf32(kScreenMoveEpsilonEa));

    if (abs_delta < epsilon)
        return 0u;
    if (screen_left <= prev_min_x)
        return 1u;
    return 2u;
}
