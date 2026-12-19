#include <actor/ActorCreateMgrPrefetchOverlap.h>

#include <math/seadBoundBox.h>

extern "C" double vm_ldf32(uint32_t ea);

namespace {

constexpr u32 kActorMgrInstanceEa = 0x101C30C8u;
constexpr u32 kActorMgrFindBeginOff = 0x6A24u;
constexpr u32 kActorMgrFindEndOff = 0x6A2Cu;
constexpr u32 kProfileIdActorBlockMakeDrcEa = 0x10004228u;

constexpr u32 kBlockMakeDrcRttiGuardEa = 0x101E9CB4u;
constexpr u32 kBlockMakeDrcRttiTypeInfoEa = 0x101E9CB8u;
constexpr u32 kBlockMakeDrcRttiVtableEa = 0x10000AD0u;

constexpr u32 kActorVtableOff = 0x4Cu;
constexpr u32 kActorCheckDerivedSlotOff = 0x0Cu;
constexpr u32 kActorPosXOff = 0x6Cu;
constexpr u32 kActorPosYOff = 0x70u;

constexpr u32 kPadYEa = 0x10000AF8u;
constexpr u32 kPadXEa = 0x10000AFCu;

constexpr u32 kGuestActorMgrFind = 0x02009B6Cu;
constexpr u32 kGuestMarkOverlappingBlockMakeDrc = 0x026B0C80u;

void orderMinMax(f32 a, f32 b, f32* out_min, f32* out_max)
{
    if (a < b) {
        *out_min = a;
        *out_max = b;
    } else {
        *out_min = b;
        *out_max = a;
    }
}

bool boxesOverlap(
    f32 actor_min_x,
    f32 actor_max_x,
    f32 actor_min_y,
    f32 actor_max_y,
    const sead::BoundBox2f* probe)
{
    const u32 probe_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(probe));
    if (decomp::bef32(probe_ea + 0u) > actor_max_x)
        return false;
    if (actor_min_x > decomp::bef32(probe_ea + 8u))
        return false;
    if (decomp::bef32(probe_ea + 4u) > actor_max_y)
        return false;
    if (actor_min_y > decomp::bef32(probe_ea + 0xCu))
        return false;
    return true;
}

}  // namespace

// Address: 0x020046C0
void sub_020046C0(ActorCreateMgr* mgr, const sead::BoundBox2f* probe)
{
    (void)mgr;

    const u32 actor_mgr_ea = decomp::be32(kActorMgrInstanceEa);
    const s32 profile_id = static_cast<s32>(decomp::be32(kProfileIdActorBlockMakeDrcEa));
    const u32 find_begin_ea = decomp::be32(actor_mgr_ea + kActorMgrFindBeginOff);

    u32 cursor_ea = decomp::call<u32>(
        kGuestActorMgrFind,
        reinterpret_cast<void*>(static_cast<uintptr_t>(actor_mgr_ea)),
        profile_id,
        reinterpret_cast<void*>(static_cast<uintptr_t>(find_begin_ea)));

    const u32 actor_mgr_ea_again = decomp::be32(kActorMgrInstanceEa);
    u32 find_end_ea = decomp::be32(actor_mgr_ea_again + kActorMgrFindEndOff);
    if (cursor_ea == find_end_ea)
        return;

    const f32 pad_y = static_cast<f32>(vm_ldf32(kPadYEa));
    const f32 pad_x = static_cast<f32>(vm_ldf32(kPadXEa));

    for (;;) {
        if (decomp::be32(kBlockMakeDrcRttiGuardEa) == 0u) {
            decomp::be32(kBlockMakeDrcRttiGuardEa) = 1u;
            decomp::be32(kBlockMakeDrcRttiTypeInfoEa) = kBlockMakeDrcRttiVtableEa;
        }

        const u32 actor_ea = decomp::be32(cursor_ea);
        if (actor_ea != 0u) {
            const u32 vtable_ea = decomp::be32(actor_ea + kActorVtableOff);
            const u32 check_derived_ea = decomp::be32(vtable_ea + kActorCheckDerivedSlotOff);
            if (decomp::call<s32>(
                    check_derived_ea,
                    reinterpret_cast<void*>(static_cast<uintptr_t>(actor_ea)),
                    reinterpret_cast<void*>(static_cast<uintptr_t>(kBlockMakeDrcRttiTypeInfoEa))) != 0
                && actor_ea != 0u) {
                const f32 pos_x = decomp::bef32(actor_ea + kActorPosXOff);
                const f32 pos_y = decomp::bef32(actor_ea + kActorPosYOff);

                f32 actor_min_x = 0.0f;
                f32 actor_max_x = 0.0f;
                f32 actor_min_y = 0.0f;
                f32 actor_max_y = 0.0f;
                orderMinMax(pos_x - pad_x, pos_x + pad_x, &actor_min_x, &actor_max_x);
                orderMinMax(pos_y - pad_y, pos_y + pad_y, &actor_min_y, &actor_max_y);

                if (boxesOverlap(
                        actor_min_x, actor_max_x, actor_min_y, actor_max_y, probe)) {
                    decomp::call<void>(
                        kGuestMarkOverlappingBlockMakeDrc,
                        reinterpret_cast<void*>(static_cast<uintptr_t>(actor_ea)));
                }
            }
        }

        const u32 actor_mgr_loop_ea = decomp::be32(kActorMgrInstanceEa);
        cursor_ea = decomp::call<u32>(
            kGuestActorMgrFind,
            reinterpret_cast<void*>(static_cast<uintptr_t>(actor_mgr_loop_ea)),
            profile_id,
            reinterpret_cast<void*>(static_cast<uintptr_t>(cursor_ea + 4u)));

        const u32 actor_mgr_end_ea = decomp::be32(kActorMgrInstanceEa);
        find_end_ea = decomp::be32(actor_mgr_end_ea + kActorMgrFindEndOff);
        if (cursor_ea == find_end_ea)
            return;
    }
}
