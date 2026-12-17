#include <actor/ActorCreateMgrDeferred.h>

#include <actor/Profile.h>
#include <actor/ProfileInfo.h>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>
#include <math/seadBoundBox.h>
#include <scroll/BgScrollMgr.h>

#include <cstring>

extern "C" double vm_ldf32(uint32_t ea);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kDeferQueueBaseOff = 0x422u;
constexpr u32 kDeferSlotMax = 0x12Cu;
constexpr u32 kSpawnFlagTableOff = 0x30u;
constexpr u32 kSpawnFlagSlotCount = 1000u;

constexpr u32 kCourseDataGlobalEa = 0x101D15E0u;
constexpr u32 kCourseFileSlotStride = 0x984u;
constexpr u32 kCourseFileEmbeddedBaseOff = 0x10u;
constexpr u32 kFloatSpawnSliceBeginOff = 0x960u;
constexpr u32 kFloatSpawnSliceEndOff = 0x984u;
constexpr u32 kFloatSpawnRecordSize = 12u;

constexpr u32 kHalfwordWorldBiasEa = 0x10000AF0u;
constexpr u32 kSpawnRangeWordBiasEa = 0x10000B10u;

constexpr u32 kVisMarginB24Ea = 0x10000B24u;
constexpr u32 kVisMarginB28Ea = 0x10000B28u;
constexpr u32 kVisMarginB2CEa = 0x10000B2Cu;
constexpr u32 kVisMarginB30Ea = 0x10000B30u;

constexpr u32 kGuestClampedCourseFileIndex = 0x0200595Cu;
constexpr u32 kGuestSpawnDeferredActorCoin = 0x02005F54u;
constexpr u32 kGuestSpawnFloatSliceRecord = 0x02006040u;

struct DeferredVisibilityBox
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

f32 spawnRangeWordToWorldFloat(u32 raw_word)
{
    const u32 grid_units = (raw_word << 1u) ^ 0x80000000u;
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | grid_units;
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kHalfwordWorldBiasEa);
    const f32 after_af0 = static_cast<f32>(biased);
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

DeferredVisibilityBox buildDeferredEnterVisibilityBox(const BgScrollMgr* scroll_mgr)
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

    DeferredVisibilityBox out{};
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

sead::BoundBox2f buildDeferredRowProbeBox(
    u16 grid_x, u16 grid_y, const ActorCreateInfo* create_info)
{
    const f32 entry_x = biasedHalfwordToWorldFloat(grid_x);
    const f32 entry_y = biasedHalfwordToWorldFloat(grid_y);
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
    probe.min.x = probe_min_x;
    probe.min.y = probe_min_y;
    probe.max.x = probe_max_x;
    probe.max.y = probe_max_y;
    return probe;
}

bool deferredProbeOverlapsVisibility(
    const sead::BoundBox2f& probe, const DeferredVisibilityBox& vis)
{
    if (probe.max.x > vis.max_x)
        return false;
    if (vis.min_x > probe.max.x)
        return false;
    if (probe.min.y > vis.max_y)
        return false;
    if (vis.min_y > probe.max.y)
        return false;
    return true;
}

bool floatSliceRecordOverlapsVisibility(
    const u8* record,
    const ActorCreateInfo* create_info,
    const DeferredVisibilityBox& vis)
{
    const u32 cull_lr =
        static_cast<u32>(create_info->cull_range.left + create_info->cull_range.right);
    const u32 cull_ud =
        static_cast<u32>(create_info->cull_range.up + create_info->cull_range.down);

    const f32 hx = packedSumMinusB10(static_cast<u32>(
        create_info->spawn_range.half_size_x + static_cast<s32>(cull_lr / 2u)));
    const f32 hy = packedSumMinusB10(static_cast<u32>(
        create_info->spawn_range.half_size_y + static_cast<s32>(cull_ud / 2u)));

    const u32 record_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(record));
    const f32 pos_x = decomp::bef32(record_ea + 4u);
    const f32 pos_y = decomp::bef32(record_ea + 8u);

    const f32 leg_x = spawnRangeWordToWorldFloat(
        static_cast<u32>(create_info->spawn_range.offset_x));
    const f32 leg_y = spawnRangeWordToWorldFloat(
        static_cast<u32>(create_info->spawn_range.offset_y));

    const f32 center_x = pos_x + leg_x;
    const f32 center_y = pos_y + leg_y;

    f32 spawn_min_x = hx - center_x;
    f32 spawn_max_x = hx + center_x;
    if (spawn_min_x > spawn_max_x) {
        const f32 swap = spawn_min_x;
        spawn_min_x = spawn_max_x;
        spawn_max_x = swap;
    }

    f32 spawn_min_y = -hy - center_y;
    f32 spawn_max_y = -hy + center_y;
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

const ActorCreateInfo* createInfoFromProfileId(s32 profile_id)
{
    Profile* const profile_slot = Profile::get(profile_id);
    const u32 profile_slot_ea =
        static_cast<u32>(reinterpret_cast<uintptr_t>(profile_slot));
    const u32 create_info_ea = decomp::be32(profile_slot_ea + 8u);
    if (create_info_ea == 0u)
        return nullptr;
    return reinterpret_cast<const ActorCreateInfo*>(static_cast<uintptr_t>(create_info_ea));
}

u8* spawnFlagSlot(u8* spawn_flags, u32 spawn_flag_index)
{
    if (spawn_flag_index < kSpawnFlagSlotCount)
        return spawn_flags + spawn_flag_index;
    return spawn_flags;
}

u8* courseFileEmbeddedBase(CourseData* course_data, u32 file_index)
{
    u8* base =
        reinterpret_cast<u8*>(course_data) + kCourseFileEmbeddedBaseOff;
    if (file_index < 10u)
        base += file_index * kCourseFileSlotStride;
    return base;
}

const u8* deferredRowPointer(const u8* defer_base, u32 defer_index)
{
    if (defer_index < kDeferSlotMax)
        return defer_base + defer_index * 8u;
    return defer_base;
}

}  // namespace

// Address: 0x0200613C
void ActorCreateMgr::spawnAreaEnterDeferredQueuedRows_(u32 spawn_flag_index)
{
    BgScrollMgr* const scroll_mgr = BgScrollMgr::instance();
    const DeferredVisibilityBox visibility =
        buildDeferredEnterVisibilityBox(scroll_mgr);

    CourseInfo* const course_info = CourseInfo::instance();
    const u8 match_file = course_info->getFileNo();
    const u8 match_area = static_cast<u8>(course_info->getAreaNo());

    const u32 file_index = decomp::call<u32>(kGuestClampedCourseFileIndex, this);

    u8* const spawn_flags =
        reinterpret_cast<u8*>(this) + kSpawnFlagTableOff;
    u8* const defer_base =
        reinterpret_cast<u8*>(this) + kDeferQueueBaseOff;

    const ActorCreateInfo* const actor_coin_create_info =
        createInfoFromProfileId(ProfileInfo::cProfileID_ActorCoin);

    for (u32 defer_index = 0; defer_index <= kDeferSlotMax; ++defer_index) {
        const u8* const row = deferredRowPointer(defer_base, defer_index);
        if (row[0] == 0xFFu)
            break;

        u8 flag_byte;
        if (spawn_flag_index < kSpawnFlagSlotCount)
            flag_byte = spawn_flags[spawn_flag_index];
        else
            flag_byte = spawn_flags[0];
        if ((flag_byte & 1u) != 0u) {
            ++spawn_flag_index;
            continue;
        }

        if (row[0] != match_file || row[1] != match_area) {
            ++spawn_flag_index;
            continue;
        }

        if (actor_coin_create_info == nullptr) {
            ++spawn_flag_index;
            continue;
        }

        const u16 grid_x = decomp::be16(reinterpret_cast<uintptr_t>(row) + 4u);
        const u16 grid_y = decomp::be16(reinterpret_cast<uintptr_t>(row) + 6u);

        const sead::BoundBox2f probe =
            buildDeferredRowProbeBox(grid_x, grid_y, actor_coin_create_info);
        if (!deferredProbeOverlapsVisibility(probe, visibility)) {
            ++spawn_flag_index;
            continue;
        }

        u8* const spawn_flag_ptr = spawnFlagSlot(spawn_flags, spawn_flag_index);
        const f32 world_x = biasedHalfwordToWorldFloat(grid_x);
        const f32 world_y = biasedHalfwordToWorldFloat(grid_y);
        const f32 neg_world_y = -world_y;
        decomp::call<void>(
            kGuestSpawnDeferredActorCoin,
            this,
            spawn_flag_ptr,
            world_x,
            neg_world_y);

        ++spawn_flag_index;
    }

    CourseData* const course_data = reinterpret_cast<CourseData*>(
        static_cast<uintptr_t>(decomp::be32(kCourseDataGlobalEa)));
    u8* const course_file =
        courseFileEmbeddedBase(course_data, file_index);
    u8* record = course_file + kFloatSpawnSliceBeginOff;
    u8* const slice_end = course_file + kFloatSpawnSliceEndOff;

    const ActorCreateInfo* const float_profile_create_info =
        createInfoFromProfileId(ProfileInfo::cProfileID_1AA);

    u32 float_cursor = 0u;
    while (record < slice_end) {
        u8 flag_byte = 0u;
        if (record[0] == 0xFFu)
            goto advance_float_record;

        if (spawn_flag_index < kSpawnFlagSlotCount)
            flag_byte = spawn_flags[spawn_flag_index];
        else
            flag_byte = spawn_flags[0];
        if ((flag_byte & 1u) != 0u)
            goto advance_float_record;

        if (record[0] != match_file || record[1] != match_area)
            goto advance_float_record;

        if (float_profile_create_info == nullptr)
            goto advance_float_record;

        if (!floatSliceRecordOverlapsVisibility(
                record, float_profile_create_info, visibility)) {
            goto advance_float_record;
        }

        {
            u8* const spawn_flag_ptr =
                spawnFlagSlot(spawn_flags, spawn_flag_index);
            decomp::call<void>(
                kGuestSpawnFloatSliceRecord,
                this,
                spawn_flag_ptr,
                float_cursor);
        }

    advance_float_record:
        record += kFloatSpawnRecordSize;
        ++spawn_flag_index;
        ++float_cursor;
    }
}