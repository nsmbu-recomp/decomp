#include <actor/ActorCreateMgrPrefetch.h>

#include <actor/ActorCreateMgr.h>
#include <map/CourseData.h>

#include <cstring>
#include <math/seadBoundBox.h>

extern "C" double vm_ldf32(uint32_t ea);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kMapActorGridBiasEa = 0x10000B10u;
constexpr u32 kMapObjPrefetchMarginEa = 0x10000B04u;
constexpr u32 kGuestMapObjPrefetchOverlap = 0x020046C0u;

f32 mapActorGridToWorldFloat(s32 grid_units)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) |
        (static_cast<u32>(grid_units) ^ 0x80000000u);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kMapActorGridBiasEa);
    return static_cast<f32>(biased);
}

}  // namespace

// Address: 0x02007294
void sub_02007294(ActorCreateMgr* mgr, const MapActorData* entry)
{
    const u32 entry_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(entry));
    const u16 grid_x = decomp::be16(entry_ea + 2u);
    const u16 grid_y = decomp::be16(entry_ea + 4u);

    const f32 world_x = mapActorGridToWorldFloat(static_cast<s32>(grid_x));
    const f32 world_y_neg = mapActorGridToWorldFloat(-static_cast<s32>(grid_y));
    const f32 margin = static_cast<f32>(vm_ldf32(kMapObjPrefetchMarginEa));
    const f32 world_x_plus = world_x + margin;
    const f32 world_y_minus = world_y_neg - margin;

    sead::BoundBox2f probe{};
    if (world_x >= world_x_plus) {
        probe.min.x = world_x_plus;
        probe.max.x = world_x;
    } else {
        probe.min.x = world_x;
        probe.max.x = world_x_plus;
    }

    if (world_y_minus < world_y_neg) {
        probe.min.y = world_y_minus;
        probe.max.y = world_y_neg;
    } else {
        probe.min.y = world_y_neg;
        probe.max.y = world_y_minus;
    }

    decomp::call<void>(kGuestMapObjPrefetchOverlap, mgr, &probe);
}
