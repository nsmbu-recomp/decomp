#include <effect/PtclMgr.h>

#include <effect/EffectGroupID.h>

namespace {

constexpr u32 kCleanUp = 0x022AC7B8u;
constexpr u32 kKillEmitterGroup = 0x02A80158u;
constexpr u32 kKillEmitter = 0x02A8001Cu;
constexpr u32 kAddPtclRemoveList = 0x02A77A6Cu;
constexpr u32 kRemovePtcl = 0x02A7771Cu;
constexpr u32 kGetParticleRemoveCallback = 0x02A8046Cu;
constexpr u32 kRemoveStripe = 0x02A776C4u;
constexpr u32 kListNodeErase = 0x029F1A70u;
constexpr u32 kCpuCore1 = 1u;
constexpr u32 kCpuCoreMax = 3u;
constexpr u32 kPtclTypeChild = 2u;
constexpr u32 kRemovePtclFrame = 0x38u;
constexpr u32 kParticleRemoveArgOff = 0x8u;
constexpr u32 kIsDrawDisableOff = 0x849u;
constexpr u32 kPtclSystemOff = 0x10u;
constexpr u32 kEffectsOff = 0x20u;
constexpr u32 kEffectsFirstOff = 0x24u;
constexpr u32 kEffectsCountOff = 0x28u;
constexpr u32 kListNodeNextOff = 0x4u;
constexpr u32 kListNodeListOff = 0xCu;
constexpr u32 kEmitterHeadOff = 0xDCu;
constexpr u32 kEmitterSetHeadOff = 0x1DCu;
constexpr u32 kEmitterSetTailOff = 0x2DCu;
constexpr u32 kEmitterNextOff = 0xE0u;
constexpr u32 kEmitterPrevOff = 0xDCu;
constexpr u32 kEmitterGroupIdOff = 0x1Cu;
constexpr u32 kEmitterSetOff = 0x20u;
constexpr u32 kEmitterSetCreateIdOff = 0x28u;
constexpr u32 kEmitterSetNumEmitterOff = 0x4u;
constexpr u32 kEmitterCalcOff = 0xE4u;
constexpr u32 kEmitterPtclNumOff = 0x14u;
constexpr u32 kEmitterChildPtclNumOff = 0x18u;
constexpr u32 kPtclHeadOff = 0xECu;
constexpr u32 kChildHeadOff = 0xF0u;
constexpr u32 kEmitterPtclTailOff = 0xF4u;
constexpr u32 kEmitterChildTailOff = 0xF8u;
constexpr u32 kPtclResOff = 0x144u;
constexpr u32 kPtclPrevOff = 0x148u;
constexpr u32 kPtclNextOff = 0x14Cu;
constexpr u32 kPtclEmitterOff = 0x150u;
constexpr u32 kPtclStripeOff = 0x154u;
constexpr u32 kPtclTypeOff = 0x158u;
constexpr u32 kPtclLifeOff = 0x4u;
constexpr u32 kPtclRemoveArrayOff = 0x414u;
constexpr u32 kPtclRemoveIdxOff = 0x420u;
constexpr u32 kNumFreeEmitterOff = 0x3E8u;
constexpr u32 kNumEmitterSetCalcOff = 0x55Cu;
constexpr u32 kStripeHeadOff = 0x430u;
constexpr u32 kStripeGroupIdOff = 0x5810u;
constexpr u32 kStripeResOff = 0x5814u;
constexpr u32 kStripePrevOff = 0x5870u;
constexpr u32 kStripeNextOff = 0x5874u;
constexpr u32 kEnableCallbackHiOff = 0x8A8u;
constexpr u32 kEnableCallbackLoOff = 0x8ACu;
constexpr u32 kParticleRemoveCallbackTableOff = 0x8F0u;
constexpr u32 kEmitterResOff = 0xE8u;
constexpr u32 kUserCallbackIdOff = 0x34u;
constexpr u32 kZoomScreenZoomOff = 0x10u;
constexpr u32 kZoomScreenWidthOff = 0x14u;
constexpr u32 kZoomScreenHeightOff = 0x18u;
constexpr u32 kZoomScreenLeftOff = 0x1Cu;
constexpr u32 kZoomScreenBottomOff = 0x20u;
constexpr u32 kScreenMinXOff = 0x0u;
constexpr u32 kScreenMinYOff = 0x4u;
constexpr u32 kScreenMaxXOff = 0x8u;
constexpr u32 kScreenMaxYOff = 0xCu;

u32 self_ea(const void* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

}  // namespace

// Address: 0x022AC7B8
void PtclMgr::cleanUp()
{
    const u32 self = self_ea(this);
    const u32 ptcl_system = decomp::be32(self + kPtclSystemOff);

    for (u8 group = 0; group < cEffectGroupID_Num; group++)
        decomp::call<void>(kKillEmitterGroup, ptcl_system, static_cast<u32>(group));

    const u32 list_ea = self + kEffectsOff;
    u32 node_ea = decomp::be32(self + kEffectsFirstOff);
    while (node_ea != list_ea)
    {
        const u32 next_ea = decomp::be32(node_ea + kListNodeNextOff);
        if (decomp::be32(node_ea + kListNodeListOff) != 0u)
        {
            decomp::be32(node_ea + kListNodeListOff) = 0u;
            decomp::call<void>(kListNodeErase, node_ea);
            decomp::be32(self + kEffectsCountOff) = decomp::be32(self + kEffectsCountOff) - 1u;
        }
        node_ea = next_ea;
    }
}

// Address: 0x022AD434
void PtclMgr::exitScene()
{
    decomp::call<void>(kCleanUp, this);
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(self_ea(this) + kIsDrawDisableOff)) = 1u;
}

// Address: 0x02A80158
void sub_02A80158(sead::ptcl::PtclSystem* ptcl_system, u32 group)
{
    const u32 self = self_ea(ptcl_system);
    const u32 group_off = group * 4u;
    u32 emitter_ea = decomp::be32(self + kEmitterHeadOff + group_off);
    while (emitter_ea != 0u)
    {
        decomp::call<void>(kKillEmitter, self, emitter_ea);
        emitter_ea = decomp::be32(emitter_ea + kEmitterNextOff);
    }
    decomp::be32(self + kEmitterSetTailOff + group_off) = 0u;
    decomp::be32(self + kEmitterSetHeadOff + group_off) = 0u;
}

// Address: 0x02A8001C
void sub_02A8001C(sead::ptcl::PtclSystem* ptcl_system, nw::eft::EmitterInstance* emitter)
{
    const u32 self = self_ea(ptcl_system);
    const u32 emitter_ea = self_ea(emitter);

    u32 ptcl_ea = decomp::be32(emitter_ea + kPtclHeadOff);
    while (ptcl_ea != 0u)
    {
        decomp::call<void>(kAddPtclRemoveList, self, ptcl_ea, kCpuCore1);
        ptcl_ea = decomp::be32(ptcl_ea + kPtclNextOff);
    }

    ptcl_ea = decomp::be32(emitter_ea + kChildHeadOff);
    while (ptcl_ea != 0u)
    {
        decomp::call<void>(kAddPtclRemoveList, self, ptcl_ea, kCpuCore1);
        ptcl_ea = decomp::be32(ptcl_ea + kPtclNextOff);
    }

    const u32 emitter_set_ea = decomp::be32(emitter_ea + kEmitterSetOff);
    decomp::be32(emitter_ea + kEmitterCalcOff) = 0u;
    decomp::be32(emitter_set_ea + kEmitterSetNumEmitterOff) =
        decomp::be32(emitter_set_ea + kEmitterSetNumEmitterOff) - 1u;
    decomp::be32(emitter_ea + kEmitterSetCreateIdOff) = 0xFFFFFFFFu;

    const u32 emitter_set_reload = decomp::be32(emitter_ea + kEmitterSetOff);
    if (decomp::be32(emitter_set_reload + kEmitterSetNumEmitterOff) == 0u)
    {
        decomp::be32(self + kNumEmitterSetCalcOff) =
            decomp::be32(self + kNumEmitterSetCalcOff) - 1u;
    }
    decomp::be32(self + kNumFreeEmitterOff) =
        decomp::be32(self + kNumFreeEmitterOff) + 1u;

    const u32 group = decomp::be32(emitter_ea + kEmitterGroupIdOff);
    const u32 next_ea = decomp::be32(emitter_ea + kEmitterNextOff);
    if (emitter_ea == decomp::be32(self + kEmitterHeadOff + group * 4u))
    {
        decomp::be32(self + kEmitterHeadOff + group * 4u) = next_ea;
        const u32 group_reload = decomp::be32(emitter_ea + kEmitterGroupIdOff);
        const u32 new_head = decomp::be32(self + kEmitterHeadOff + group_reload * 4u);
        if (new_head != 0u)
            decomp::be32(new_head + kEmitterPrevOff) = 0u;
    }
    else
    {
        u32 unlink_next = next_ea;
        if (unlink_next != 0u)
        {
            decomp::be32(unlink_next + kEmitterPrevOff) =
                decomp::be32(emitter_ea + kEmitterPrevOff);
            unlink_next = decomp::be32(emitter_ea + kEmitterNextOff);
        }
        decomp::be32(decomp::be32(emitter_ea + kEmitterPrevOff) + kEmitterNextOff) = unlink_next;
    }

    decomp::call<void>(kRemovePtcl, self);
}

// Address: 0x02A77A6C
void sub_02A77A6C(sead::ptcl::PtclSystem* ptcl_system, nw::eft::PtclInstance* ptcl, u32 core)
{
    const u32 self = self_ea(ptcl_system);
    const u32 ptcl_ea = self_ea(ptcl);
    const u32 core_off = core * 4u;

    const u32 idx = decomp::be32(self + kPtclRemoveIdxOff + core_off);
    const u32 array_ea = decomp::be32(self + kPtclRemoveArrayOff + core_off);
    decomp::be32(array_ea + idx * 4u) = ptcl_ea;

    const u32 idx_reload = decomp::be32(self + kPtclRemoveIdxOff + core_off);
    decomp::be32(self + kPtclRemoveIdxOff + core_off) = idx_reload + 1u;
    decomp::be32(ptcl_ea + kPtclLifeOff) = 0u;
}

// Address: 0x02A7771C
void sub_02A7771C(sead::ptcl::PtclSystem* ptcl_system)
{
    const u32 self = self_ea(ptcl_system);

    for (u32 core = 0; core < kCpuCoreMax; core++)
    {
        const u32 core_off = core * 4u;
        u32 idx = 0u;
        while (static_cast<s32>(idx) <
               static_cast<s32>(decomp::be32(self + kPtclRemoveIdxOff + core_off)))
        {
            const u32 array_ea = decomp::be32(self + kPtclRemoveArrayOff + core_off);
            const u32 ptcl_ea = decomp::be32(array_ea + idx * 4u);
            u32 emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);

            if (decomp::be32(ptcl_ea + kPtclTypeOff) == kPtclTypeChild)
            {
                decomp::be32(emitter_ea + kEmitterChildPtclNumOff) =
                    decomp::be32(emitter_ea + kEmitterChildPtclNumOff) - 1u;
            }
            else
            {
                decomp::be32(emitter_ea + kEmitterPtclNumOff) =
                    decomp::be32(emitter_ea + kEmitterPtclNumOff) - 1u;
            }

            emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
            if (decomp::be32(emitter_ea + kPtclHeadOff) == ptcl_ea)
            {
                decomp::be32(emitter_ea + kPtclHeadOff) =
                    decomp::be32(ptcl_ea + kPtclNextOff);
                emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                const u32 head_ea = decomp::be32(emitter_ea + kPtclHeadOff);
                if (head_ea != 0u)
                {
                    decomp::be32(head_ea + kPtclPrevOff) = 0u;
                    emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                }
                if (decomp::be32(emitter_ea + kEmitterPtclTailOff) == ptcl_ea)
                {
                    decomp::be32(emitter_ea + kEmitterPtclTailOff) = 0u;
                    emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                }
            }
            else if (decomp::be32(emitter_ea + kChildHeadOff) == ptcl_ea)
            {
                decomp::be32(emitter_ea + kChildHeadOff) =
                    decomp::be32(ptcl_ea + kPtclNextOff);
                emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                const u32 child_head_ea = decomp::be32(emitter_ea + kChildHeadOff);
                if (child_head_ea != 0u)
                {
                    decomp::be32(child_head_ea + kPtclPrevOff) = 0u;
                    emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                }
                if (decomp::be32(emitter_ea + kEmitterChildTailOff) == ptcl_ea)
                {
                    decomp::be32(emitter_ea + kEmitterChildTailOff) = 0u;
                    emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                }
            }
            else if (decomp::be32(emitter_ea + kEmitterPtclTailOff) == ptcl_ea)
            {
                decomp::be32(emitter_ea + kEmitterPtclTailOff) =
                    decomp::be32(ptcl_ea + kPtclPrevOff);
                emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                const u32 tail_ea = decomp::be32(emitter_ea + kEmitterPtclTailOff);
                if (tail_ea != 0u)
                {
                    decomp::be32(tail_ea + kPtclNextOff) = 0u;
                    emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                }
            }
            else if (decomp::be32(emitter_ea + kEmitterChildTailOff) == ptcl_ea)
            {
                decomp::be32(emitter_ea + kEmitterChildTailOff) =
                    decomp::be32(ptcl_ea + kPtclPrevOff);
                emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                const u32 child_tail_ea = decomp::be32(emitter_ea + kEmitterChildTailOff);
                if (child_tail_ea != 0u)
                {
                    decomp::be32(child_tail_ea + kPtclNextOff) = 0u;
                    emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
                }
            }
            else
            {
                u32 next_ea = decomp::be32(ptcl_ea + kPtclNextOff);
                if (next_ea != 0u)
                {
                    decomp::be32(next_ea + kPtclPrevOff) =
                        decomp::be32(ptcl_ea + kPtclPrevOff);
                    next_ea = decomp::be32(ptcl_ea + kPtclNextOff);
                }
                decomp::be32(decomp::be32(ptcl_ea + kPtclPrevOff) + kPtclNextOff) = next_ea;
                emitter_ea = decomp::be32(ptcl_ea + kPtclEmitterOff);
            }

            const u32 callback =
                decomp::call<u32>(kGetParticleRemoveCallback, self, emitter_ea);
            if (callback != 0u)
            {
                const u32 arg_ea =
                    decomp::guest_gpr(1) - kRemovePtclFrame + kParticleRemoveArgOff;
                decomp::be32(arg_ea) = ptcl_ea;
                decomp::call<void>(callback, arg_ea, emitter_ea);
            }

            const u32 stripe_ea = decomp::be32(ptcl_ea + kPtclStripeOff);
            decomp::be32(ptcl_ea + kPtclResOff) = 0u;
            if (stripe_ea != 0u)
            {
                decomp::call<void>(kRemoveStripe, self, stripe_ea);
                decomp::be32(ptcl_ea + kPtclStripeOff) = 0u;
            }

            decomp::be32(decomp::be32(self + kPtclRemoveArrayOff + core_off) + idx * 4u) = 0u;
            idx++;
        }
        decomp::be32(self + kPtclRemoveIdxOff + core_off) = 0u;
    }
}

// Address: 0x02A776C4
void sub_02A776C4(sead::ptcl::PtclSystem* ptcl_system, nw::eft::PtclStripe* stripe)
{
    const u32 self = self_ea(ptcl_system);
    const u32 stripe_ea = self_ea(stripe);
    const u32 group = decomp::be32(stripe_ea + kStripeGroupIdOff);
    const u32 head_slot = self + kStripeHeadOff + group * 4u;

    decomp::be32(stripe_ea + kStripeResOff) = 0u;

    u32 next_ea = decomp::be32(stripe_ea + kStripeNextOff);
    if (decomp::be32(head_slot) == stripe_ea)
    {
        decomp::be32(head_slot) = next_ea;
        if (next_ea != 0u)
            decomp::be32(next_ea + kStripePrevOff) = 0u;
        return;
    }

    if (next_ea != 0u)
    {
        decomp::be32(next_ea + kStripePrevOff) = decomp::be32(stripe_ea + kStripePrevOff);
        next_ea = decomp::be32(stripe_ea + kStripeNextOff);
    }
    decomp::be32(decomp::be32(stripe_ea + kStripePrevOff) + kStripeNextOff) = next_ea;
}

// Address: 0x02A8046C
u32 sub_02A8046C(sead::ptcl::PtclSystem* ptcl_system, nw::eft::EmitterInstance* emitter)
{
    const u32 self = self_ea(ptcl_system);
    const u32 enable_hi = decomp::be32(self + kEnableCallbackHiOff);
    const u32 enable_lo = decomp::be32(self + kEnableCallbackLoOff);

    if (static_cast<s32>(enable_hi) != -1 || static_cast<s32>(enable_lo) != -1)
        return decomp::be32(self + kParticleRemoveCallbackTableOff + enable_lo * 4u);

    const u32 res_ea = decomp::be32(self_ea(emitter) + kEmitterResOff);
    const u32 callback_id = decomp::be32(res_ea + kUserCallbackIdOff);
    if (static_cast<s32>(callback_id) == -1)
        return 0u;
    return decomp::be32(self + kParticleRemoveCallbackTableOff + callback_id * 4u);
}

// Address: 0x029ABCE0
void sub_029ABCE0(void* self, f32* zoom_out, f32* screen)
{
    const u32 obj_ea = self_ea(self);
    const u32 zoom_ea = self_ea(zoom_out);
    const u32 screen_ea = self_ea(screen);

    decomp::bef32(zoom_ea) = decomp::bef32(obj_ea + kZoomScreenZoomOff);

    const f32 left = decomp::bef32(obj_ea + kZoomScreenLeftOff);
    const f32 height = decomp::bef32(obj_ea + kZoomScreenHeightOff);
    const f32 bottom = decomp::bef32(obj_ea + kZoomScreenBottomOff);
    const f32 width = decomp::bef32(obj_ea + kZoomScreenWidthOff);
    const f32 min_y = bottom - height;
    const f32 max_x = left + width;
    const f32 max_y = min_y + height;

    decomp::bef32(screen_ea + kScreenMinXOff) = left;
    decomp::bef32(screen_ea + kScreenMinYOff) = min_y;
    decomp::bef32(screen_ea + kScreenMaxXOff) = max_x;
    decomp::bef32(screen_ea + kScreenMaxYOff) = max_y;
}
