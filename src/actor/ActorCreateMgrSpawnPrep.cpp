#include <actor/ActorCreateMgrSpawnPrep.h>

#include <game_info/CourseInfo.h>
#include <map/CourseData.h>
#include <math/seadBoundBox.h>

#include <cstring>

extern "C" double vm_ldf32(uint32_t ea);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kMapActorProfileIdTableEa = 0x101ECD8Cu;
constexpr u32 kActorStatusInstanceEa = 0x101C30D0u;
constexpr u32 kActorStatusSpawnXOff = 0x10u;

constexpr u32 kHalfwordWorldBiasEa = 0x10000AF0u;
constexpr u32 kAreaOverlapDeltaEa = 0x10000B00u;
constexpr u32 kActorXyBiasEa = 0x10000B04u;

constexpr u32 kGuestProfile113to116ProbeEa = 0x0200C98Cu;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kFindAreaIdForOverlappingBox = 0x02699D88u;

f32 biasedHalfwordToWorldFloat(u16 raw)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | static_cast<u32>(raw);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kHalfwordWorldBiasEa);
    return static_cast<f32>(biased);
}

}  // namespace

// Address: 0x02004924
void ActorCreateMgr::sub_02004924(MapActorData* entry, u32 area_id)
{
    const u32 profile_slot_ea =
        kMapActorProfileIdTableEa + static_cast<u32>(entry->type) * 4u;
    if (decomp::call<u32>(
            kGuestProfile113to116ProbeEa,
            reinterpret_cast<const void*>(static_cast<uintptr_t>(profile_slot_ea))) == 0u)
        return;

    const f32 world_x = biasedHalfwordToWorldFloat(entry->offset.x);
    const f32 world_y = biasedHalfwordToWorldFloat(entry->offset.y);
    const f32 neg_world_y = -world_y;

    sead::BoundBox2f probe;
    probe.set(world_x, neg_world_y, world_x, neg_world_y);

    const u8 file_index = CourseInfo::instance()->getFileNo();
    CourseDataFile* const course_file = decomp::call<CourseDataFile*>(
        kCourseDataGetFile, CourseData::instance(), static_cast<s32>(file_index));

    u8 matched_area_id = 0u;
    const f32 overlap_delta = static_cast<f32>(vm_ldf32(kAreaOverlapDeltaEa));
    (void)decomp::call<bool>(
        kFindAreaIdForOverlappingBox,
        course_file,
        &matched_area_id,
        &probe,
        overlap_delta);
    if (static_cast<u32>(matched_area_id) != area_id)
        return;

    const f32 spawn_x = biasedHalfwordToWorldFloat(entry->offset.x);
    const f32 actor_xy_bias = static_cast<f32>(vm_ldf32(kActorXyBiasEa));
    const u32 actor_status_ea = decomp::be32(kActorStatusInstanceEa);
    decomp::bef32(actor_status_ea + kActorStatusSpawnXOff) = spawn_x - actor_xy_bias;
}
