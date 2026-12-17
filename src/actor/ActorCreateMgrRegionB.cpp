#include <actor/ActorCreateMgrRegionB.h>

#include <actor/ActorBase.h>
#include <actor/Profile.h>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>

#include <cstring>

extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kHalfwordWorldBiasEa = 0x10000AF0u;
constexpr u32 kSpawnRangeWordBiasEa = 0x10000B10u;
constexpr u32 kAreaOverlapProbeDeltaEa = 0x10000B00u;
constexpr u32 kSpawnFromMapActorData = 0x02004C84u;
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

f32 biasedDoubledWordMinusAf0(u32 raw_word)
{
    const u32 grid_units = (raw_word << 1u) ^ 0x80000000u;
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | grid_units;
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kHalfwordWorldBiasEa);
    return static_cast<f32>(biased);
}

f32 spawnRangeWordToWorldFloat(u32 raw_word)
{
    const f32 after_af0 = biasedDoubledWordMinusAf0(raw_word);
    const f32 b10 = static_cast<f32>(vm_ldf64(kSpawnRangeWordBiasEa));
    return after_af0 - b10;
}

sead::BoundBox2f buildDeferredSpawnProbeBox(
    const MapActorData* entry, const ActorCreateInfo* create_info)
{
    const f32 entry_y = biasedHalfwordToWorldFloat(entry->offset.y);
    const f32 prof_y = spawnRangeWordToWorldFloat(
        static_cast<u32>(create_info->spawn_range.half_size_y));
    const f32 prof_x = spawnRangeWordToWorldFloat(
        static_cast<u32>(create_info->spawn_range.half_size_x));

    const f32 axis_a = entry_y;
    const f32 axis_b = entry_y + prof_y;

    f32 probe_min_x;
    f32 probe_max_x;
    if (axis_a >= axis_b) {
        probe_min_x = axis_a;
        probe_max_x = axis_b;
    } else {
        probe_min_x = axis_b;
        probe_max_x = axis_a;
    }

    const f32 neg_entry_y = -entry_y;
    const f32 axis_c = neg_entry_y - prof_x;

    f32 probe_min_y;
    f32 probe_max_y;
    if (axis_c >= neg_entry_y) {
        probe_min_y = neg_entry_y;
        probe_max_y = axis_c;
    } else {
        probe_min_y = axis_c;
        probe_max_y = neg_entry_y;
    }

    sead::BoundBox2f probe;
    probe.set(sead::Vector2f(probe_min_x, probe_min_y), sead::Vector2f(probe_max_x, probe_max_y));
    return probe;
}

template <typename T>
T* guestPtr(u32 ea)
{
    return reinterpret_cast<T*>(static_cast<uintptr_t>(ea));
}

}  // namespace

// Address: 0x02005734
void ActorCreateMgr::spawnDeferredWalkListHigh_(MapActorWalkList* defer_list_high, u32 spawn_mode)
{
    if (*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + 0x24u) == 0u)
        return;

    if (defer_list_high->count == 0u)
        return;

    u32* slot_cursor = defer_list_high->slots;
    u32* const slot_end = slot_cursor + defer_list_high->count;
    if (slot_cursor == slot_end)
        return;

    const u8 file_index = CourseInfo::instance()->getFileNo();
    const u8 area_id = static_cast<u8>(CourseInfo::instance()->getAreaNo());

    const f32 area_overlap_delta = static_cast<f32>(vm_ldf64(kAreaOverlapProbeDeltaEa));

    if ((spawn_mode & 2u) != 0u) {
        while (slot_cursor != slot_end) {
            const MapActorWalkRecord* const triple =
                guestPtr<const MapActorWalkRecord>(*slot_cursor);

            const MapActorData* const entry =
                guestPtr<const MapActorData>(triple->entry_ptr);
            const ActorCreateInfo* const create_info =
                guestPtr<const ActorCreateInfo>(triple->profile_object_ptr);

            const sead::BoundBox2f probe_box =
                buildDeferredSpawnProbeBox(entry, create_info);

            CourseDataFile* const course_file = decomp::call<CourseDataFile*>(
                kCourseDataGetFile, CourseData::instance(), static_cast<s32>(file_index));
            u8 matched_area_id = 0u;
            (void)decomp::call<bool>(
                kFindAreaIdForOverlappingBox,
                course_file,
                &matched_area_id,
                &probe_box,
                area_overlap_delta);
            if (matched_area_id != area_id) {
                ++slot_cursor;
                continue;
            }

            u32 parent_id_word = 0u;
            (void)decomp::call<ActorBase*>(
                kSpawnFromMapActorData,
                this,
                guestPtr<u8>(triple->spawn_flag_ptr),
                entry,
                create_info,
                &parent_id_word);

            ++slot_cursor;
        }
        return;
    }

    while (slot_cursor != slot_end) {
        const MapActorWalkRecord* const triple =
            guestPtr<const MapActorWalkRecord>(*slot_cursor);

        u32 parent_id_word = 0u;
        (void)decomp::call<ActorBase*>(
            kSpawnFromMapActorData,
            this,
            guestPtr<u8>(triple->spawn_flag_ptr),
            guestPtr<const MapActorData>(triple->entry_ptr),
            guestPtr<const ActorCreateInfo>(triple->profile_object_ptr),
            &parent_id_word);

        ++slot_cursor;
    }
}