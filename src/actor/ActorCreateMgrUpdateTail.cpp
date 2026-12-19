#include <actor/ActorCreateMgrUpdateTail.h>

#include <actor/ActorCreateMgr.h>
#include <actor/Profile.h>
#include <actor/ProfileInfo.h>
#include <game_info/CourseInfo.h>
#include <scroll/BgScrollMgr.h>

#include <cstring>

extern "C" double vm_ldf32(uint32_t ea);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kDeferQueueBaseOff = 0x422u;
constexpr u32 kDeferSlotMax = 0x12Cu;
constexpr u32 kSpawnFlagTableOff = 0x30u;
constexpr u32 kSpawnFlagSlotCount = 0x3E8u;

constexpr u32 kCourseDataHolderEa = 0x101D15E0u;
constexpr u32 kFloatSpawnSliceBeginOff = 0x960u;
constexpr u32 kFloatSpawnSliceEndOff = 0x984u;
constexpr u32 kFloatSpawnRecordSize = 12u;
constexpr u32 kDeferRecordSize = 8u;

constexpr u32 kCourseInfoMatchFileOff = 0x12u;
constexpr u32 kCourseInfoMatchAreaOff = 0x14u;

constexpr u32 kHalfwordWorldBiasEa = 0x10000AF0u;
constexpr u32 kSpawnRangeWordBiasEa = 0x10000B10u;

constexpr u32 kVisMarginB28Ea = 0x10000B28u;
constexpr u32 kVisMarginB3CEa = 0x10000B3Cu;
constexpr u32 kVisMarginB40Ea = 0x10000B40u;
constexpr u32 kVisMarginB44Ea = 0x10000B44u;

constexpr u32 kGuestClampCourseFileIndex = 0x0200595Cu;
constexpr u32 kGuestCourseDataFileFromIndex = 0x024BC2DCu;
constexpr u32 kGuestSpawnDeferredActorCoin = 0x02005F54u;
constexpr u32 kGuestSpawnFloatSliceRecord = 0x02006040u;

constexpr u8 kRecordUnusedMarker = 0xFFu;

struct UpdateTailVisibilityBox
{
    f32 min_x;
    f32 max_x;
    f32 min_y;
    f32 max_y;
};

struct UpdateTailProbeBox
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

f32 signedWordMinusB10(s32 raw)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) |
        (static_cast<u32>(raw) ^ 0x80000000u);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kSpawnRangeWordBiasEa);
    return static_cast<f32>(biased);
}

UpdateTailVisibilityBox buildPerFrameVisibilityBox(const BgScrollMgr* scroll_mgr)
{
    const u32 ctx_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(scroll_mgr));
    const f32 ctx_70 = decomp::bef32(ctx_ea + 0x70u);
    const f32 ctx_68 = decomp::bef32(ctx_ea + 0x68u);
    const f32 ctx_6c = decomp::bef32(ctx_ea + 0x6Cu);
    const f32 ctx_7c = decomp::bef32(ctx_ea + 0x7Cu);

    const f32 margin_b28 = static_cast<f32>(vm_ldf32(kVisMarginB28Ea));
    const f32 margin_b3c = static_cast<f32>(vm_ldf32(kVisMarginB3CEa));
    const f32 margin_b40 = static_cast<f32>(vm_ldf32(kVisMarginB40Ea));
    const f32 margin_b44 = static_cast<f32>(vm_ldf32(kVisMarginB44Ea));

    const f32 sum_a = ctx_70 + ctx_68;
    const f32 sum_b = ctx_70 + margin_b28;
    const f32 edge_y_base = ctx_7c - ctx_6c + margin_b3c;
    const f32 cand_max_x_a = sum_a + margin_b40;
    const f32 cand_max_y_ext = ctx_7c + margin_b44;

    UpdateTailVisibilityBox out{};
    if (sum_b < cand_max_x_a) {
        out.min_x = sum_b;
        out.max_x = cand_max_x_a;
    } else {
        out.min_x = cand_max_x_a;
        out.max_x = sum_b;
    }

    if (edge_y_base < cand_max_y_ext) {
        out.min_y = edge_y_base;
        out.max_y = cand_max_y_ext;
    } else {
        out.min_y = cand_max_y_ext;
        out.max_y = edge_y_base;
    }
    return out;
}

const ActorCreateInfo* createInfoFromProfileId(s32 profile_id)
{
    Profile* const profile_slot = Profile::get(profile_id);
    const u32 profile_slot_ea =
        static_cast<u32>(reinterpret_cast<uintptr_t>(profile_slot));
    const u32 create_info_ea = decomp::be32(profile_slot_ea + 8u);
    return reinterpret_cast<const ActorCreateInfo*>(
        static_cast<uintptr_t>(create_info_ea));
}

const u8* deferredRowPointer(const u8* defer_base, u32 defer_index)
{
    if (defer_index < kDeferSlotMax)
        return defer_base + defer_index * kDeferRecordSize;
    return defer_base;
}

u8 spawnFlagByte(const u8* spawn_flags, u32 spawn_flag_index)
{
    if (spawn_flag_index < kSpawnFlagSlotCount)
        return spawn_flags[spawn_flag_index];
    return spawn_flags[0];
}

u8* spawnFlagSlot(u8* spawn_flags, u32 spawn_flag_index)
{
    if (spawn_flag_index < kSpawnFlagSlotCount)
        return spawn_flags + spawn_flag_index;
    return spawn_flags;
}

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

UpdateTailProbeBox buildDeferredRowProbeBox(
    u16 grid_x, u16 grid_y, const ActorCreateInfo* create_info)
{
    const u32 cull_lr = static_cast<u32>(
        create_info->cull_range.left + create_info->cull_range.right);
    const u32 cull_ud = static_cast<u32>(
        create_info->cull_range.up + create_info->cull_range.down);

    const f32 ext_x = signedWordMinusB10(
        create_info->spawn_range.half_size_x + static_cast<s32>(cull_lr / 2u));
    const f32 ext_y = signedWordMinusB10(
        create_info->spawn_range.half_size_y + static_cast<s32>(cull_ud / 2u));

    const f32 entry_x = biasedHalfwordToWorldFloat(grid_x);
    const f32 entry_y = biasedHalfwordToWorldFloat(grid_y);
    const f32 off_x = signedWordMinusB10(create_info->spawn_range.offset_x);
    const f32 off_y = signedWordMinusB10(create_info->spawn_range.offset_y);

    const f32 center_x = entry_x + off_x;
    const f32 neg_center_y = -entry_y - off_y;

    UpdateTailProbeBox probe{};
    orderMinMax(center_x - ext_x, center_x + ext_x, &probe.min_x, &probe.max_x);
    orderMinMax(neg_center_y - ext_y, neg_center_y + ext_y, &probe.min_y, &probe.max_y);
    return probe;
}

UpdateTailProbeBox buildFloatSliceProbeBox(
    f32 pos_x, f32 pos_y, const ActorCreateInfo* create_info)
{
    const u32 cull_lr = static_cast<u32>(
        create_info->cull_range.left + create_info->cull_range.right);
    const u32 cull_ud = static_cast<u32>(
        create_info->cull_range.up + create_info->cull_range.down);

    const f32 ext_x = signedWordMinusB10(
        create_info->spawn_range.half_size_x + static_cast<s32>(cull_lr / 2u));
    const f32 ext_y = signedWordMinusB10(
        create_info->spawn_range.half_size_y + static_cast<s32>(cull_ud / 2u));
    const f32 off_x = signedWordMinusB10(create_info->spawn_range.offset_x);
    const f32 off_y = signedWordMinusB10(create_info->spawn_range.offset_y);

    const f32 center_x = pos_x + off_x;
    const f32 center_y = pos_y - off_y;

    UpdateTailProbeBox probe{};
    orderMinMax(center_x - ext_x, center_x + ext_x, &probe.min_x, &probe.max_x);
    orderMinMax(center_y - ext_y, center_y + ext_y, &probe.min_y, &probe.max_y);
    return probe;
}

bool probeOverlapsVisibility(
    const UpdateTailProbeBox& probe, const UpdateTailVisibilityBox& vis)
{
    if (probe.min_x > vis.max_x)
        return false;
    if (vis.min_x > probe.max_x)
        return false;
    if (probe.min_y > vis.max_y)
        return false;
    if (vis.min_y > probe.max_y)
        return false;
    return true;
}

}  // namespace

// Address: 0x02007350
void ActorCreateMgr::sub_02007350(u32 spawn_flag_index)
{
    BgScrollMgr* const scroll_mgr = BgScrollMgr::instance();
    const UpdateTailVisibilityBox visibility =
        buildPerFrameVisibilityBox(scroll_mgr);

    CourseInfo* const course_info = CourseInfo::instance();
    const u32 info_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_info));
    const u8 match_file =
        *reinterpret_cast<const u8*>(static_cast<uintptr_t>(info_ea) +
                                     kCourseInfoMatchFileOff);
    const u8 match_area =
        *reinterpret_cast<const u8*>(static_cast<uintptr_t>(info_ea) +
                                     kCourseInfoMatchAreaOff);

    const u32 file_index = decomp::call<u32>(kGuestClampCourseFileIndex, this);

    u8* const mgr_bytes = reinterpret_cast<u8*>(this);
    u8* const spawn_flags = mgr_bytes + kSpawnFlagTableOff;
    u8* const defer_base = mgr_bytes + kDeferQueueBaseOff;

    for (u32 defer_index = 0; defer_index < kDeferSlotMax; ++defer_index) {
        const u8* const row = deferredRowPointer(defer_base, defer_index);
        if (row[0] == kRecordUnusedMarker) {
            ++spawn_flag_index;
            continue;
        }

        if ((spawnFlagByte(spawn_flags, spawn_flag_index) & 1u) != 0u) {
            ++spawn_flag_index;
            continue;
        }

        if (row[0] != match_file || row[1] != match_area) {
            ++spawn_flag_index;
            continue;
        }

        const ActorCreateInfo* const create_info =
            createInfoFromProfileId(ProfileInfo::cProfileID_ActorCoin);
        const u32 row_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(row));
        const u16 grid_x = decomp::be16(row_ea + 4u);
        const u16 grid_y = decomp::be16(row_ea + 6u);
        const UpdateTailProbeBox probe =
            buildDeferredRowProbeBox(grid_x, grid_y, create_info);
        if (!probeOverlapsVisibility(probe, visibility)) {
            ++spawn_flag_index;
            continue;
        }

        u8* const spawn_flag_ptr = spawnFlagSlot(spawn_flags, spawn_flag_index);
        const f32 world_x = biasedHalfwordToWorldFloat(grid_x);
        const f32 world_y = biasedHalfwordToWorldFloat(grid_y);
        decomp::call<void>(
            kGuestSpawnDeferredActorCoin,
            this,
            spawn_flag_ptr,
            world_x,
            -world_y);

        ++spawn_flag_index;
    }

    void* const course_data = reinterpret_cast<void*>(
        static_cast<uintptr_t>(decomp::be32(kCourseDataHolderEa)));
    u8* const course_file = decomp::call<u8*>(
        kGuestCourseDataFileFromIndex, course_data, file_index);
    u8* record = course_file + kFloatSpawnSliceBeginOff;
    u8* const slice_end = course_file + kFloatSpawnSliceEndOff;

    u32 float_cursor = 0u;
    while (record < slice_end) {
        if (record[0] != kRecordUnusedMarker &&
            (spawnFlagByte(spawn_flags, spawn_flag_index) & 1u) == 0u &&
            record[0] == match_file && record[1] == match_area) {
            const ActorCreateInfo* const create_info =
                createInfoFromProfileId(ProfileInfo::cProfileID_1AA);
            const u32 record_ea =
                static_cast<u32>(reinterpret_cast<uintptr_t>(record));
            const f32 pos_x = decomp::bef32(record_ea + 4u);
            const f32 pos_y = decomp::bef32(record_ea + 8u);
            const UpdateTailProbeBox probe =
                buildFloatSliceProbeBox(pos_x, pos_y, create_info);
            if (probeOverlapsVisibility(probe, visibility)) {
                u8* const spawn_flag_ptr =
                    spawnFlagSlot(spawn_flags, spawn_flag_index);
                decomp::call<void>(
                    kGuestSpawnFloatSliceRecord,
                    this,
                    spawn_flag_ptr,
                    float_cursor,
                    pos_x,
                    pos_y);
            }
        }

        record += kFloatSpawnRecordSize;
        ++spawn_flag_index;
        ++float_cursor;
    }
}
