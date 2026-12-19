#include <actor/ActorCreateMgrFrameSuppressB.h>

#include <actor/ActorCreateMgr.h>
#include <scroll/BgScrollMgr.h>

extern "C" double vm_ldf32(uint32_t ea);

namespace {

constexpr u32 kScreenMotionEpsilonEa = 0x10000B38u;
constexpr u32 kScreenPrevMaxYOff = 0x44u;
constexpr u32 kScreenTopOff = 0x7Cu;

}  // namespace

// Address: 0x0200724C
u32 sub_0200724C(ActorCreateMgr* mgr)
{
    (void)mgr;

    BgScrollMgr* const scroll_mgr = BgScrollMgr::instance();
    const u32 ctx_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(scroll_mgr));
    const f32 prev_max_y = decomp::bef32(ctx_ea + kScreenPrevMaxYOff);
    const f32 screen_top = decomp::bef32(ctx_ea + kScreenTopOff);
    const f32 delta = screen_top - prev_max_y;
    const f32 abs_delta = (delta < 0.0f) ? -delta : delta;
    const f32 epsilon = static_cast<f32>(vm_ldf32(kScreenMotionEpsilonEa));
    if (abs_delta < epsilon)
        return 0u;

    const f32 prev_max_y_again = decomp::bef32(ctx_ea + kScreenPrevMaxYOff);
    if (!(screen_top > prev_max_y_again))
        return 2u;
    return 1u;
}
