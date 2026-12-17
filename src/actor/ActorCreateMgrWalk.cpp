#include <actor/ActorCreateMgrWalk.h>

#include <actor/ActorBase.h>
#include <actor/MapActor.h>
#include <actor/Profile.h>
#include <game/CourseTask.h>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>
#include <math/seadBoundBox.h>
#include <scroll/BgScrollMgr.h>

#include <cstring>

extern "C" uint32_t vm_ld32(uint32_t ea);
extern "C" double vm_ldf32(uint32_t ea);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kMapActorTypeLimit = 0x2D4u;
constexpr u32 kAreaPartitionSlotMax = 0x64u;
constexpr u32 kPartitionTableBaseOff = 0xEB0u;
constexpr u32 kMidDeferCountOff = 0x20u;
constexpr u32 kHighDeferCountOff = 0x24u;
constexpr u32 kAreaWalkSlotCountOff = 0x28u;
constexpr u32 kInternalWalkCountOff = 0x1460u;
constexpr u32 kInternalWalkLimitOff = 0x1464u;
constexpr u32 kInternalWalkSlotsOff = 0x1468u;

constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr u32 kCourseTaskMode2AuxOff = 0x284u;

constexpr u32 kHalfwordWorldBiasEa = 0x10000AF0u;
constexpr u32 kSpawnRangeWordBiasEa = 0x10000B10u;
constexpr u32 kOverlapDeltaOneEa = 0x10000B00u;

constexpr u32 kVisMarginB24Ea = 0x10000B24u;
constexpr u32 kVisMarginB28Ea = 0x10000B28u;
constexpr u32 kVisMarginB2CEa = 0x10000B2Cu;
constexpr u32 kVisMarginB30Ea = 0x10000B30u;

constexpr u32 kGuestTryDeferHighMapActorEa = 0x020048C8u;
constexpr u32 kSpawnFromMapActorData = 0x02004C84u;
constexpr u32 kGuestQueueScrollDeferredSpawnEa = 0x020048D8u;
constexpr u32 kGuestWidenSpawnProbeEa = 0x02004924u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kFindAreaIdForOverlappingBox = 0x02699D88u;
constexpr u32 kMapActorProfileIdTableEa = 0x101ECD8Cu;
constexpr u32 kProfileGet = 0x02019774u;

struct WalkVisibilityBox
{
    f32 min_x;
    f32 max_x;
    f32 min_y;
    f32 max_y;
};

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

f32 packedSumMinusB10(u32 raw_sum)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | (raw_sum ^ 0x80000000u);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kSpawnRangeWordBiasEa);
    return static_cast<f32>(biased);
}

WalkVisibilityBox buildAreaEnterVisibilityBox(const BgScrollMgr* scroll_mgr)
{
    const u32 ctx_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(scroll_mgr));
    const f32 ctx_88 = decomp::bef32(ctx_ea + 0x88u);
    const f32 ctx_68 = decomp::bef32(ctx_ea + 0x68u);
    const f32 ctx_8c = decomp::bef32(ctx_ea + 0x8Cu);
    const f32 ctx_6c = decomp::bef32(ctx_ea + 0x6Cu);

    const f32 margin_b24 = static_cast<f32>(vm_ldf32(kVisMarginB24Ea));
    const f32 margin_b28 = static_cast<f32>(vm_ldf32(kVisMarginB28Ea));
    const f32 margin_b2c = static_cast<f32>(vm_ldf32(kVisMarginB2CEa));
    const f32 margin_b30 = static_cast<f32>(vm_ldf32(kVisMarginB30Ea));

    const f32 neg_8c = -ctx_8c;
    const f32 cand_x_lo = ctx_88 + margin_b24;
    const f32 cand_x_hi = ctx_88 + ctx_68 + margin_b2c;
    const f32 cand_y_lo = neg_8c - ctx_6c + margin_b28;
    const f32 cand_y_hi = neg_8c + margin_b30;

    WalkVisibilityBox out{};
    if (cand_x_lo < cand_x_hi) {
        out.min_x = cand_x_lo;
        out.max_x = cand_x_hi;
    } else {
        out.min_x = cand_x_hi;
        out.max_x = cand_x_lo;
    }

    if (cand_y_lo < cand_y_hi) {
        out.min_y = cand_y_lo;
        out.max_y = cand_y_hi;
    } else {
        out.min_y = cand_y_hi;
        out.max_y = cand_y_lo;
    }

    return out;
}

sead::BoundBox2f buildWalkAreaProbeBox(
    const MapActorData* entry, const ActorCreateInfo* create_info)
{
    const f32 entry_x = biasedHalfwordToWorldFloat(entry->offset.x);
    const f32 entry_y = biasedHalfwordToWorldFloat(entry->offset.y);
    const f32 prof_y = spawnRangeWordToWorldFloat(
        static_cast<u32>(create_info->spawn_range.half_size_y));
    const f32 prof_x = spawnRangeWordToWorldFloat(
        static_cast<u32>(create_info->spawn_range.half_size_x));

    const f32 axis_a = entry_x;
    const f32 axis_b = entry_x + prof_y;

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

bool mapActorSpawnBoxOverlapsVisibility(
    const MapActorData* entry,
    const ActorCreateInfo* create_info,
    const WalkVisibilityBox& vis)
{
    const u32 cull_lr =
        static_cast<u32>(create_info->cull_range.left + create_info->cull_range.right);
    const u32 cull_ud =
        static_cast<u32>(create_info->cull_range.up + create_info->cull_range.down);

    const f32 hx = packedSumMinusB10(static_cast<u32>(
        create_info->spawn_range.half_size_x + static_cast<s32>(cull_lr / 2u)));
    const f32 hy = packedSumMinusB10(static_cast<u32>(
        create_info->spawn_range.half_size_y + static_cast<s32>(cull_ud / 2u)));
    const f32 cx = packedSumMinusB10(static_cast<u32>(
        static_cast<u32>(entry->offset.x) + create_info->spawn_range.offset_x));
    const f32 cy = packedSumMinusB10(static_cast<u32>(
        static_cast<u32>(entry->offset.y) + create_info->spawn_range.offset_y));

    f32 spawn_min_x = hx - cx;
    f32 spawn_max_x = hx + cx;
    if (spawn_min_x > spawn_max_x) {
        const f32 swap = spawn_min_x;
        spawn_min_x = spawn_max_x;
        spawn_max_x = swap;
    }

    f32 spawn_min_y = -hy - cy;
    f32 spawn_max_y = -hy + cy;
    if (spawn_min_y > spawn_max_y) {
        const f32 swap = spawn_min_y;
        spawn_min_y = spawn_max_y;
        spawn_max_y = swap;
    }

    if (spawn_max_x > vis.max_x)
        return false;
    if (vis.min_x > spawn_max_x)
        return false;
    if (spawn_min_y > vis.max_y)
        return false;
    if (vis.min_y > spawn_max_y)
        return false;
    return true;
}

void pushWalkListRecord(
    MapActorWalkList* list,
    MapActorWalkRecord* record,
    u32 mgr_ea,
    u32 mgr_counter_off)
{
    if (list == nullptr || list->slots == nullptr)
        return;
    if (list->count >= list->limit)
        return;

    list->slots[list->count] =
        static_cast<u32>(reinterpret_cast<uintptr_t>(record));
    list->count += 1u;
    decomp::be32(mgr_ea + mgr_counter_off) =
        decomp::be32(mgr_ea + mgr_counter_off) + 1u;
}

void pushInternalWalkRecord(u32 mgr_ea, MapActorWalkRecord* record)
{
    const u32 count = decomp::be32(mgr_ea + kInternalWalkCountOff);
    const u32 limit = decomp::be32(mgr_ea + kInternalWalkLimitOff);
    if (count >= limit)
        return;

    const u32 slots_ea = decomp::be32(mgr_ea + kInternalWalkSlotsOff);
    decomp::be32(slots_ea + count * 4u) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(record));
    decomp::be32(mgr_ea + kInternalWalkCountOff) = count + 1u;
    decomp::be32(mgr_ea + kAreaWalkSlotCountOff) =
        decomp::be32(mgr_ea + kAreaWalkSlotCountOff) + 1u;
}

void stampWalkRecord(
    MapActorWalkRecord* record,
    u8* spawn_flag_ptr,
    const MapActorData* entry,
    const ActorCreateInfo* create_info)
{
    record->spawn_flag_ptr =
        static_cast<u32>(reinterpret_cast<uintptr_t>(spawn_flag_ptr));
    record->entry_ptr = static_cast<u32>(reinterpret_cast<uintptr_t>(entry));
    record->profile_object_ptr =
        static_cast<u32>(reinterpret_cast<uintptr_t>(create_info));
}

}  // namespace

// Address: 0x02004EC4
void ActorCreateMgr::walkMapActorsInBox_(
    u8* spawn_flag_ptr,
    MapActorData* entry_cursor,
    u32 remaining,
    u32 walk_mode,
    MapActorWalkList* defer_list_low,
    MapActorWalkRecord* defer_mid_scratch,
    MapActorWalkList* defer_list_high,
    MapActorWalkRecord* scratch_triple)
{
    if (remaining == 0u || entry_cursor == nullptr)
        return;

    BgScrollMgr* const scroll_mgr = BgScrollMgr::instance();
    const WalkVisibilityBox visibility =
        buildAreaEnterVisibilityBox(scroll_mgr);

    const u8 file_index = CourseInfo::instance()->getFileNo();
    const u8 area_id = static_cast<u8>(CourseInfo::instance()->getAreaNo());

    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    MapActorWalkRecord* partition_record = reinterpret_cast<MapActorWalkRecord*>(
        static_cast<uintptr_t>(mgr_ea + kPartitionTableBaseOff));
    const u32 area_slot = decomp::be32(mgr_ea + kAreaWalkSlotCountOff);
    if (area_slot < kAreaPartitionSlotMax) {
        partition_record = reinterpret_cast<MapActorWalkRecord*>(
            static_cast<uintptr_t>(
                mgr_ea + kPartitionTableBaseOff + area_slot * 12u));
    }

    MapActorWalkRecord* mid_stamp_cursor = defer_mid_scratch;

    spawn_flag_ptr -= 1;

    const f32 overlap_delta = static_cast<f32>(vm_ldf32(kOverlapDeltaOneEa));
    CourseDataFile* course_file = nullptr;

    while (remaining != 0u) {
        const u8 spawn_flag = *++spawn_flag_ptr;
        if ((spawn_flag & 1u) != 0u) {
            --remaining;
            entry_cursor =
                reinterpret_cast<MapActorData*>(reinterpret_cast<u8*>(entry_cursor) +
                                                sizeof(MapActorData));
            continue;
        }

        const u16 type_index = entry_cursor->type;
        if (type_index >= kMapActorTypeLimit) {
            --remaining;
            entry_cursor =
                reinterpret_cast<MapActorData*>(reinterpret_cast<u8*>(entry_cursor) +
                                                sizeof(MapActorData));
            continue;
        }

        const s32 profile_key = static_cast<s32>(
            vm_ld32(kMapActorProfileIdTableEa + static_cast<u32>(type_index) * 4u));
        Profile* const profile_slot = decomp::call<Profile*>(kProfileGet, profile_key);
        const u32 profile_slot_ea =
            static_cast<u32>(reinterpret_cast<uintptr_t>(profile_slot));
        const u32 create_info_ea = decomp::be32(profile_slot_ea + 8u);
        if (create_info_ea == 0u) {
            --remaining;
            entry_cursor =
                reinterpret_cast<MapActorData*>(reinterpret_cast<u8*>(entry_cursor) +
                                                sizeof(MapActorData));
            continue;
        }

        const ActorCreateInfo* create_info =
            reinterpret_cast<const ActorCreateInfo*>(static_cast<uintptr_t>(create_info_ea));
        const u16 profile_flags = static_cast<u16>(create_info->flag);

        if ((walk_mode & 1u) != 0u) {
            if ((profile_flags & 0x812u) != 0u && (profile_flags & 0x810u) != 0u) {
                if (decomp::call<u32>(kGuestTryDeferHighMapActorEa, this, entry_cursor) == 0u) {
                    --remaining;
                    entry_cursor =
                        reinterpret_cast<MapActorData*>(
                            reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
                    continue;
                }
                if ((profile_flags & static_cast<u16>(ActorCreateInfo::cFlag_Grouped)) == 0u) {
                    --remaining;
                    entry_cursor =
                        reinterpret_cast<MapActorData*>(
                            reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
                    continue;
                }
                stampWalkRecord(scratch_triple, spawn_flag_ptr, entry_cursor, create_info);
                pushWalkListRecord(defer_list_high, scratch_triple, mgr_ea, kHighDeferCountOff);
                scratch_triple =
                    reinterpret_cast<MapActorWalkRecord*>(reinterpret_cast<u8*>(scratch_triple) + 12);
                --remaining;
                entry_cursor =
                    reinterpret_cast<MapActorData*>(
                        reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
                continue;
            }
            if ((profile_flags & 0x812u) == 0u) {
                if ((profile_flags & static_cast<u16>(ActorCreateInfo::cFlag_Grouped)) != 0u) {
                    stampWalkRecord(mid_stamp_cursor, spawn_flag_ptr, entry_cursor, create_info);
                    pushWalkListRecord(defer_list_low, mid_stamp_cursor, mgr_ea, kMidDeferCountOff);
                    mid_stamp_cursor =
                        reinterpret_cast<MapActorWalkRecord*>(reinterpret_cast<u8*>(mid_stamp_cursor) +
                                                              12);
                    --remaining;
                    entry_cursor =
                        reinterpret_cast<MapActorData*>(
                            reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
                    continue;
                }
                if ((profile_flags & static_cast<u16>(ActorCreateInfo::cFlag_NoCoinEdit)) != 0u) {
                    stampWalkRecord(partition_record, spawn_flag_ptr, entry_cursor, create_info);
                    pushInternalWalkRecord(mgr_ea, partition_record);
                    partition_record =
                        reinterpret_cast<MapActorWalkRecord*>(reinterpret_cast<u8*>(partition_record) +
                                                              12);
                    --remaining;
                    entry_cursor =
                        reinterpret_cast<MapActorData*>(
                            reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
                    continue;
                }
                if ((profile_flags & static_cast<u16>(ActorCreateInfo::cFlag_GroupedScrollSetupDeferred)) !=
                    0u) {
                    decomp::call<void>(kGuestQueueScrollDeferredSpawnEa, this, entry_cursor);
                    --remaining;
                    entry_cursor =
                        reinterpret_cast<MapActorData*>(
                            reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
                    continue;
                }
                --remaining;
                entry_cursor =
                    reinterpret_cast<MapActorData*>(
                        reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
                continue;
            }
        } else if ((profile_flags & 0x0C16u) != 0u) {
            --remaining;
            entry_cursor =
                reinterpret_cast<MapActorData*>(
                    reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
            continue;
        }

        bool spawn_candidate = false;

        if ((walk_mode & 2u) == 0u) {
            spawn_candidate = true;
        } else {
            const sead::BoundBox2f probe =
                buildWalkAreaProbeBox(entry_cursor, create_info);
            if (course_file == nullptr) {
                course_file = decomp::call<CourseDataFile*>(
                    kCourseDataGetFile, CourseData::instance(), static_cast<s32>(file_index));
            }

            u8 matched_area_id = 0u;
            (void)decomp::call<bool>(
                kFindAreaIdForOverlappingBox,
                course_file,
                &matched_area_id,
                &probe,
                overlap_delta);
            spawn_candidate = (matched_area_id == area_id);
        }

        if (!spawn_candidate) {
            --remaining;
            entry_cursor =
                reinterpret_cast<MapActorData*>(
                    reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
            continue;
        }

        if ((profile_flags & 0x12u) != 0u) {
            --remaining;
            entry_cursor =
                reinterpret_cast<MapActorData*>(
                    reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
            continue;
        }

        decomp::call<void>(kGuestWidenSpawnProbeEa, this, entry_cursor,
                           static_cast<u32>(area_id));

        spawn_candidate =
            mapActorSpawnBoxOverlapsVisibility(entry_cursor, create_info, visibility);

        CourseTask* const course_task = CourseTask::instance();
        if (course_task != nullptr) {
            const u32 course_task_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_task));
            const u32 player_mode = decomp::be32(course_task_ea + kCourseTaskPlayerModeOff);
            if (player_mode == 3u) {
                if ((profile_flags & static_cast<u16>(ActorCreateInfo::cFlag_NoCoinEdit)) == 0u)
                    spawn_candidate = false;
            } else if (player_mode == 2u) {
                const u8 mode2_aux =
                    *reinterpret_cast<const u8*>(static_cast<uintptr_t>(course_task_ea) +
                                                 kCourseTaskMode2AuxOff);
                if (mode2_aux != 0u &&
                    (profile_flags & static_cast<u16>(ActorCreateInfo::cFlag_PakkunBlack)) != 0u) {
                    spawn_candidate = false;
                }
            }
        }

        if (spawn_candidate) {
            const u32 zero_parent = 0u;
            (void)decomp::call<ActorBase*>(
                kSpawnFromMapActorData, this, spawn_flag_ptr, entry_cursor, create_info, &zero_parent);
        }

        --remaining;
        entry_cursor =
            reinterpret_cast<MapActorData*>(
                reinterpret_cast<u8*>(entry_cursor) + sizeof(MapActorData));
    }
}