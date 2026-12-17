#include <actor/ActorCreateMgrRegionA.h>

#include <actor/ActorBase.h>
#include <actor/Profile.h>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>

#include <cstring>
#include <math/seadBoundBox.h>

extern "C" double vm_ldf32(uint32_t ea);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kMidDeferCountOff = 0x20u;
constexpr u32 kBiasAf0Ea = 0x10000AF0u;
constexpr u32 kBiasB10Ea = 0x10000B10u;
constexpr u32 kAreaOverlapDeltaEa = 0x10000B00u;
constexpr u32 kSpawnFromMapActorData = 0x02004C84u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kFindAreaIdForOverlappingBox = 0x02699D88u;

f64 ghsPackedU32ToF64(u32 value)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | (value ^ 0x80000000u);
    f64 out = 0.0;
    std::memcpy(&out, &bits, sizeof(out));
    return out;
}

f64 ghsPackedHalfwordToF64(u16 value)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | static_cast<u32>(value);
    f64 out = 0.0;
    std::memcpy(&out, &bits, sizeof(out));
    return out;
}

/// Entry offset halfwords and @c ActorCreateInfo spawn-range halves → overlap probe (walk overlap branch).
void buildMapActorSpawnProbeBox(
    sead::BoundBox2f* probe,
    const MapActorData* entry,
    const ActorCreateInfo* create_info)
{
    const f64 bias_af0 = vm_ldf64(kBiasAf0Ea);
    const f64 bias_b10 = vm_ldf64(kBiasB10Ea);

    const f64 entry_x_d = ghsPackedHalfwordToF64(entry->offset.x);
    const f64 entry_y_d = ghsPackedHalfwordToF64(entry->offset.y);
    const f32 entry_x_f = static_cast<f32>(entry_x_d - bias_af0);
    const f32 entry_y_f = static_cast<f32>(entry_y_d - bias_af0);

    const f64 prof_x_d =
        ghsPackedU32ToF64(static_cast<u32>(create_info->spawn_range.half_size_x) << 1u);
    const f64 prof_y_d =
        ghsPackedU32ToF64(static_cast<u32>(create_info->spawn_range.half_size_y) << 1u);

    const f32 prof_y_term =
        static_cast<f32>((prof_y_d - bias_af0) - bias_b10);
    const f32 prof_x_adj = static_cast<f32>(prof_x_d - bias_b10);

    const f32 max_x_cand = entry_x_f + prof_y_term;
    const f32 neg_entry_y_f = -entry_y_f;
    const f32 y_diff = neg_entry_y_f - prof_x_adj;

    f32 min_x = 0.0f;
    f32 max_x = 0.0f;
    f32 min_y = 0.0f;
    f32 max_y = 0.0f;

    if (entry_x_f >= max_x_cand) {
        min_x = entry_x_f;
        max_x = max_x_cand;
    } else {
        min_x = max_x_cand;
        max_x = entry_x_f;
    }

    if (y_diff >= neg_entry_y_f) {
        min_y = neg_entry_y_f;
        max_y = y_diff;
    } else {
        min_y = y_diff;
        max_y = neg_entry_y_f;
    }

    probe->set(sead::Vector2f(min_x, min_y), sead::Vector2f(max_x, max_y));
}

}  // namespace

// Address: 0x0200550C
void ActorCreateMgr::spawnDeferredWalkListMid_(MapActorWalkList* defer_list, u32 region_mode)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    if (decomp::be32(mgr_ea + kMidDeferCountOff) == 0u)
        return;

    if (defer_list == nullptr || defer_list->count == 0u || defer_list->slots == nullptr)
        return;

    const u8 file_index = CourseInfo::instance()->getFileNo();
    const u8 area_id = static_cast<u8>(CourseInfo::instance()->getAreaNo());

    u32* slot_cursor = defer_list->slots;
    u32* const slot_end = defer_list->slots + defer_list->count;

    if ((region_mode & 2u) != 0u) {
        const f32 overlap_delta = static_cast<f32>(vm_ldf32(kAreaOverlapDeltaEa));
        CourseDataFile* const course_file = decomp::call<CourseDataFile*>(
            kCourseDataGetFile, CourseData::instance(), static_cast<s32>(file_index));

        while (slot_cursor != slot_end) {
            const MapActorWalkRecord* triple =
                reinterpret_cast<const MapActorWalkRecord*>(*slot_cursor);

            const MapActorData* entry =
                reinterpret_cast<const MapActorData*>(static_cast<uintptr_t>(triple->entry_ptr));
            const ActorCreateInfo* create_info = reinterpret_cast<const ActorCreateInfo*>(
                static_cast<uintptr_t>(triple->profile_object_ptr));

            sead::BoundBox2f probe;
            buildMapActorSpawnProbeBox(&probe, entry, create_info);

            u8 matched_area_id = 0u;
            (void)decomp::call<bool>(
                kFindAreaIdForOverlappingBox, course_file, &matched_area_id, &probe, overlap_delta);

            if (matched_area_id == area_id) {
                const u32 zero_parent = 0u;
                (void)decomp::call<ActorBase*>(
                    kSpawnFromMapActorData,
                    this,
                    reinterpret_cast<u8*>(static_cast<uintptr_t>(triple->spawn_flag_ptr)),
                    entry,
                    create_info,
                    &zero_parent);
            }

            ++slot_cursor;
        }
        return;
    }

    const u32 zero_parent = 0u;
    while (slot_cursor != slot_end) {
        const MapActorWalkRecord* triple =
            reinterpret_cast<const MapActorWalkRecord*>(*slot_cursor);

        (void)decomp::call<ActorBase*>(
            kSpawnFromMapActorData,
            this,
            reinterpret_cast<u8*>(static_cast<uintptr_t>(triple->spawn_flag_ptr)),
            reinterpret_cast<const MapActorData*>(static_cast<uintptr_t>(triple->entry_ptr)),
            reinterpret_cast<const ActorCreateInfo*>(
                static_cast<uintptr_t>(triple->profile_object_ptr)),
            &zero_parent);

        ++slot_cursor;
    }
}