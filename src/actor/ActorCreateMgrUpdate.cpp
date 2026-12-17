#include <actor/ActorCreateMgrUpdate.h>

#include <actor/ActorCreateMgr.h>
#include <actor/ActorCullUtil.h>
#include <actor/MapActor.h>
#include <actor/Profile.h>
#include <game/CourseTask.h>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>
#include <scroll/BgScrollMgr.h>

#include <cstring>
#include <math/seadBoundBox.h>

extern "C" double vm_ldf32(uint32_t ea);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kActorStatusInstanceEa = 0x101C30D0u;
constexpr u32 kActorStatusEnterGateByteOff = 0x14u;

constexpr u32 kMgrSpawnFlagTableOff = 0x30u;
constexpr u32 kMgrCachedSpawnIndexOff = 0x41Cu;

constexpr u32 kMapActorTypeLimit = 0x2D4u;
constexpr u32 kMaxAreaIndex = 0x40u;
constexpr u32 kSpawnStateIndexCap = 0x3E8u;

constexpr u32 kCourseOwnerHeadEa = 0x101E0000u;

constexpr u32 kHalfwordWorldBiasEa = 0x10000AF0u;
constexpr u32 kSpawnRangeWordBiasEa = 0x10000B10u;

constexpr u32 kVisMarginB28Ea = 0x10000B28u;
constexpr u32 kVisMarginB3CEa = 0x10000B3Cu;
constexpr u32 kVisMarginB40Ea = 0x10000B40u;
constexpr u32 kVisMarginB44Ea = 0x10000B44u;
constexpr u32 kScreenCullMarginB48Ea = 0x10000B48u;

constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr u32 kCourseTaskMode2AuxOff = 0x284u;

constexpr u32 kGuestFrameSuppressProbeA = 0x02007204u;
constexpr u32 kGuestFrameSuppressProbeB = 0x0200724Cu;
constexpr u32 kGuestPrefetchMapObjSpawnHook = 0x02007294u;
constexpr u32 kGuestPlayerMode2UpdateTail = 0x02007350u;

constexpr u16 kSpawnFlagAlreadyCreated = 0x0001u;
constexpr u16 kSpawnFlagScreenCullPending = 0x0002u;
constexpr u16 kActorCreateInfoSpawnFilterMask = 0x0C12u;

struct UpdateVisibilityBox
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

UpdateVisibilityBox buildPerFrameVisibilityBox(const BgScrollMgr* scroll_mgr, f32* saved_ctx_70)
{
    const u32 ctx_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(scroll_mgr));
    const f32 ctx_70 = decomp::bef32(ctx_ea + 0x70u);
    const f32 ctx_68 = decomp::bef32(ctx_ea + 0x68u);
    const f32 ctx_6c = decomp::bef32(ctx_ea + 0x6Cu);
    const f32 ctx_7c = decomp::bef32(ctx_ea + 0x7Cu);

    *saved_ctx_70 = ctx_70;

    const f32 margin_b28 = static_cast<f32>(vm_ldf32(kVisMarginB28Ea));
    const f32 margin_b3c = static_cast<f32>(vm_ldf32(kVisMarginB3CEa));
    const f32 margin_b40 = static_cast<f32>(vm_ldf32(kVisMarginB40Ea));
    const f32 margin_b44 = static_cast<f32>(vm_ldf32(kVisMarginB44Ea));

    const f32 sum_a = ctx_70 + ctx_68;
    const f32 sum_b = ctx_70 + margin_b28;
    const f32 edge_y_base = ctx_7c - ctx_6c + margin_b3c;
    const f32 cand_max_x_a = sum_a + margin_b40;
    const f32 cand_max_y_ext = ctx_7c + margin_b44;

    UpdateVisibilityBox out{};

    if (sum_b < cand_max_x_a) {
        out.min_x = sum_b;
        out.max_x = cand_max_x_a;
        if (edge_y_base < cand_max_y_ext) {
            out.min_y = edge_y_base;
            out.max_y = cand_max_y_ext;
        } else {
            out.min_y = cand_max_y_ext;
            out.max_y = edge_y_base;
        }
    } else {
        out.min_x = cand_max_x_a;
        out.max_x = sum_b;
        if (edge_y_base < cand_max_y_ext) {
            out.min_y = edge_y_base;
            out.max_y = cand_max_y_ext;
        } else {
            out.min_y = cand_max_y_ext;
            out.max_y = edge_y_base;
        }
    }

    return out;
}

bool mapActorWorldSpawnBoxOverlapsVisibility(
    const MapActorData* entry,
    const ActorCreateInfo* create_info,
    const UpdateVisibilityBox& vis,
    f32 saved_ctx_70,
    f32 ctx_7c)
{
    const f32 bias_b10 = static_cast<f32>(vm_ldf64(kSpawnRangeWordBiasEa));

    const s32 range_x = create_info->spawn_range.offset_x;
    const s32 range_y = create_info->spawn_range.offset_y;
    const s32 half_x = create_info->spawn_range.half_size_x;
    const s32 half_y = create_info->spawn_range.half_size_y;

    const u16 cull_left = create_info->cull_range.left;
    const u16 cull_right = create_info->cull_range.right;
    const u16 cull_up = create_info->cull_range.up;
    const u16 cull_down = create_info->cull_range.down;

    const f32 entry_x =
        biasedHalfwordToWorldFloat(entry->offset.x) +
        spawnRangeWordToWorldFloat(static_cast<u32>(half_x >> 1));
    const f32 entry_y = biasedHalfwordToWorldFloat(entry->offset.y);
    const f32 entry_w = biasedHalfwordToWorldFloat(entry->offset.y);

    const f32 ext_x =
        spawnRangeWordToWorldFloat(static_cast<u32>(range_x + ((cull_left + cull_right) >> 1)));
    const f32 ext_y =
        spawnRangeWordToWorldFloat(static_cast<u32>(range_y + ((cull_up + cull_down) >> 1)));

    const f32 spawn_off_x = static_cast<f32>(create_info->spawn_range.offset_x) - bias_b10;
    const f32 spawn_off_y = static_cast<f32>(create_info->spawn_range.offset_y) - bias_b10;
    const f32 spawn_half_x = spawnRangeWordToWorldFloat(static_cast<u32>(half_x));
    const f32 spawn_half_y = spawnRangeWordToWorldFloat(static_cast<u32>(half_y));

    const f32 corner_a_x = entry_x + spawn_off_x + spawn_half_y;
    const f32 corner_b_x = entry_x + ext_x;
    const f32 corner_a_y = -entry_y + spawn_off_y + spawn_half_x;
    const f32 corner_b_y = -entry_w + ext_y;

    f32 box_min_x;
    f32 box_max_x;
    if (corner_b_x >= corner_a_x) {
        box_min_x = corner_a_x;
        box_max_x = corner_b_x;
    } else {
        box_min_x = corner_b_x;
        box_max_x = corner_a_x;
    }

    const f32 neg_corner_a_y = -corner_a_y;
    f32 box_min_y;
    f32 box_max_y;
    if (corner_b_y >= neg_corner_a_y) {
        box_min_y = neg_corner_a_y;
        box_max_y = corner_b_y;
    } else {
        box_min_y = corner_b_y;
        box_max_y = neg_corner_a_y;
    }

    const f32 spawn_span_x = box_max_x - box_min_x;
    const f32 spawn_span_y = box_max_y - box_min_y;
    const f32 neg_span_y = -spawn_span_y;

    f32 axis_min_x;
    f32 axis_max_x;
    const f32 spawn_mid_x = box_min_x + spawn_span_x;
    if (spawn_span_x >= spawn_mid_x) {
        axis_min_x = spawn_span_x;
        axis_max_x = spawn_mid_x;
    } else {
        axis_min_x = spawn_mid_x;
        axis_max_x = spawn_span_x;
    }

    const f32 axis_test_y = neg_span_y - spawn_half_x;
    f32 axis_min_y;
    f32 axis_max_y;
    if (axis_test_y >= neg_span_y) {
        axis_min_y = neg_span_y;
        axis_max_y = axis_test_y;
    } else {
        axis_min_y = axis_test_y;
        axis_max_y = neg_span_y;
    }

    if (axis_max_x > vis.max_x)
        return false;
    if (axis_min_y > vis.min_y)
        return false;
    if (vis.min_x > box_max_x)
        return false;
    if (vis.max_y > axis_max_y)
        return false;

    const u32 owner_ea = decomp::be32(kCourseOwnerHeadEa);
    const f32 owner_scroll_x = decomp::bef32(owner_ea + 0x68u);
    if (saved_ctx_70 >= owner_scroll_x)
        return true;

    const f32 tighten_f3 = corner_a_x - neg_corner_a_y;
    const f32 tighten_probe = saved_ctx_70 + owner_scroll_x;
    if (tighten_probe <= tighten_f3)
        return true;

    const f32 tighten_f4 = -corner_a_y - spawn_half_y;
    if (ctx_7c >= tighten_f4)
        return true;

    const f32 tighten_f5 = -corner_a_y + spawn_half_y;
    const f32 owner_scroll_y = decomp::bef32(owner_ea + 0x6Cu);
    if ((ctx_7c - owner_scroll_y) > tighten_f5)
        return false;

    return true;
}

f32 packedHalfwordMinusAf0(u16 raw)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | static_cast<u32>(raw);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    return static_cast<f32>(biased - vm_ldf64(kHalfwordWorldBiasEa));
}

bool runScreenCullClearFlag(
    u8* spawn_flag_ptr,
    const ActorCreateInfo* create_info)
{
    const f32 margin_b48 = static_cast<f32>(vm_ldf32(kScreenCullMarginB48Ea));
    const f32 bias_af0 = static_cast<f32>(vm_ldf64(kHalfwordWorldBiasEa));

    const f32 cull_left =
        packedHalfwordMinusAf0(create_info->cull_range.left) + margin_b48;
    const f32 cull_down =
        packedHalfwordMinusAf0(create_info->cull_range.down) + margin_b48;
    const f32 cull_right =
        packedHalfwordMinusAf0(create_info->cull_range.right) + margin_b48;
    const f32 cull_up =
        packedHalfwordMinusAf0(create_info->cull_range.up) + margin_b48;

    const f32 spawn_half_x =
        packedHalfwordMinusAf0(static_cast<u16>(create_info->spawn_range.half_size_x & 0xFFFFu));
    const f32 spawn_half_y =
        packedHalfwordMinusAf0(static_cast<u16>(create_info->spawn_range.half_size_y & 0xFFFFu));

    sead::BoundBox2f world_box;
    world_box.min.x = spawn_half_x;
    world_box.min.y = spawn_half_y;
    world_box.max.x = packedHalfwordMinusAf0(
        static_cast<u16>(create_info->spawn_range.half_size_x & 0xFFFFu));
    world_box.max.y = packedHalfwordMinusAf0(
        static_cast<u16>(create_info->spawn_range.half_size_y & 0xFFFFu));
    world_box.min.x += margin_b48;
    world_box.min.y += margin_b48;
    world_box.max.x += margin_b48;
    world_box.max.y += margin_b48;

    ActorCullRange cull_range{};
    cull_range.left = cull_left;
    cull_range.down = cull_down;
    cull_range.right = cull_right;
    cull_range.up = cull_up;
    (void)bias_af0;

    if (!ActorCullUtil::screenCullCheck(world_box, cull_range))
        return false;

    *spawn_flag_ptr =
        static_cast<u8>(*spawn_flag_ptr & static_cast<u8>(~kSpawnFlagScreenCullPending));
    return true;
}

}  // namespace

// Address: 0x02007A5C
void ActorCreateMgr::update_()
{
    const u32 actor_status_ptr = decomp::be32(kActorStatusInstanceEa);
    if (actor_status_ptr != 0u) {
        const u8 enter_gate =
            *reinterpret_cast<const u8*>(static_cast<uintptr_t>(actor_status_ptr) +
                                         kActorStatusEnterGateByteOff);
        if (enter_gate != 0u)
            return;
    }

    BgScrollMgr* const scroll_mgr = BgScrollMgr::instance();
    f32 saved_ctx_70 = 0.0f;
    const UpdateVisibilityBox visibility =
        buildPerFrameVisibilityBox(scroll_mgr, &saved_ctx_70);

    const u32 ctx_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(scroll_mgr));
    const f32 ctx_band_min = decomp::bef32(ctx_ea + 0x10u);
    const f32 ctx_band_max = decomp::bef32(ctx_ea + 0x14u);

    const u8 file_index = CourseInfo::instance()->getFileNo();
    const u8 area_id = static_cast<u8>(CourseInfo::instance()->getAreaNo());

    if (ctx_band_min == ctx_band_max) {
        const u32 suppress_a = decomp::call<u32>(kGuestFrameSuppressProbeA, this);
        const u32 suppress_b = decomp::call<u32>(kGuestFrameSuppressProbeB, this);
        if (suppress_a == 0u && suppress_b == 0u)
            return;
    }

    CourseData* const course_data = CourseData::instance();
    CourseDataFile* course_file =
        course_data->getFile(static_cast<s32>(file_index));

    u32 map_actor_remaining =
        (area_id < kMaxAreaIndex) ? course_file->_1b8[area_id] : course_file->_1b8[0];
    if (map_actor_remaining == 0u)
        return;

    course_file = course_data->getFile(static_cast<s32>(file_index));
    MapActorData* map_actor_cursor =
        (area_id < kMaxAreaIndex) ? course_file->_b8[area_id] : course_file->_b8[0];
    if (map_actor_cursor == nullptr)
        return;

    course_file = course_data->getFile(static_cast<s32>(file_index));
    u32 spawn_state_offset = 0u;
    if (area_id < kMaxAreaIndex)
        spawn_state_offset = course_file->_2b8[area_id];

    u8* spawn_flag_ptr = reinterpret_cast<u8*>(this) + kMgrSpawnFlagTableOff;
    if (spawn_state_offset < kSpawnStateIndexCap)
        spawn_flag_ptr += spawn_state_offset;

    if (map_actor_remaining == 1u)
        map_actor_remaining = 1u;

    const f32 ctx_7c = decomp::bef32(ctx_ea + 0x7Cu);

    while (map_actor_remaining != 0u) {
        const u16 type_index = map_actor_cursor->type;
        if (type_index >= kMapActorTypeLimit) {
            --map_actor_remaining;
            ++spawn_flag_ptr;
            map_actor_cursor = reinterpret_cast<MapActorData*>(
                reinterpret_cast<u8*>(map_actor_cursor) + sizeof(MapActorData));
            continue;
        }

        Profile* const profile_slot = Profile::get(MapActor::cProfileID[type_index]);
        const u32 profile_slot_ea =
            static_cast<u32>(reinterpret_cast<uintptr_t>(profile_slot));
        const u32 create_info_ea = decomp::be32(profile_slot_ea + 8u);
        if (create_info_ea == 0u) {
            --map_actor_remaining;
            ++spawn_flag_ptr;
            map_actor_cursor = reinterpret_cast<MapActorData*>(
                reinterpret_cast<u8*>(map_actor_cursor) + sizeof(MapActorData));
            continue;
        }
        const ActorCreateInfo* create_info = reinterpret_cast<const ActorCreateInfo*>(
            static_cast<uintptr_t>(create_info_ea));

        if ((*spawn_flag_ptr & kSpawnFlagAlreadyCreated) != 0u) {
            --map_actor_remaining;
            ++spawn_flag_ptr;
            map_actor_cursor = reinterpret_cast<MapActorData*>(
                reinterpret_cast<u8*>(map_actor_cursor) + sizeof(MapActorData));
            continue;
        }

        const u16 create_flags = static_cast<u16>(create_info->flag);
        if ((create_flags & kActorCreateInfoSpawnFilterMask) != 0u) {
            --map_actor_remaining;
            ++spawn_flag_ptr;
            map_actor_cursor = reinterpret_cast<MapActorData*>(
                reinterpret_cast<u8*>(map_actor_cursor) + sizeof(MapActorData));
            continue;
        }

        if ((*spawn_flag_ptr & kSpawnFlagScreenCullPending) != 0u) {
            (void)runScreenCullClearFlag(spawn_flag_ptr, create_info);
            --map_actor_remaining;
            ++spawn_flag_ptr;
            map_actor_cursor = reinterpret_cast<MapActorData*>(
                reinterpret_cast<u8*>(map_actor_cursor) + sizeof(MapActorData));
            continue;
        }

        bool spawn_candidate = mapActorWorldSpawnBoxOverlapsVisibility(
            map_actor_cursor, create_info, visibility, saved_ctx_70, ctx_7c);

        CourseTask* const course_task = CourseTask::instance();
        if (course_task != nullptr) {
            const u32 course_task_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_task));
            const u32 player_mode = decomp::be32(course_task_ea + kCourseTaskPlayerModeOff);
            if (player_mode == 3u) {
                if ((create_flags & static_cast<u16>(ActorCreateInfo::cFlag_NoCoinEdit)) == 0u)
                    spawn_candidate = false;
            } else if (player_mode == 2u) {
                const u8 mode2_aux =
                    *reinterpret_cast<const u8*>(static_cast<uintptr_t>(course_task_ea) +
                                                 kCourseTaskMode2AuxOff);
                if (mode2_aux != 0u &&
                    (create_flags & static_cast<u16>(ActorCreateInfo::cFlag_PakkunBlack)) != 0u)
                    spawn_candidate = false;
            }
        }

        if (spawn_candidate) {
            if ((create_flags & static_cast<u16>(ActorCreateInfo::cFlag_MapObj)) != 0u)
                decomp::call<void>(kGuestPrefetchMapObjSpawnHook, this, map_actor_cursor);

            const u32 zero_parent = 0u;
            spawnFromMapActorData_(spawn_flag_ptr, map_actor_cursor, create_info, &zero_parent);
        }

        --map_actor_remaining;
        ++spawn_flag_ptr;
        map_actor_cursor = reinterpret_cast<MapActorData*>(
            reinterpret_cast<u8*>(map_actor_cursor) + sizeof(MapActorData));
    }

    CourseTask* const course_task = CourseTask::instance();
    if (course_task != nullptr) {
        const u32 course_task_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_task));
        if (decomp::be32(course_task_ea + kCourseTaskPlayerModeOff) == 2u) {
            const u8 mode2_aux =
                *reinterpret_cast<const u8*>(static_cast<uintptr_t>(course_task_ea) +
                                             kCourseTaskMode2AuxOff);
            if (mode2_aux != 0u) {
                const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
                const u32 cached_index = decomp::be32(mgr_ea + kMgrCachedSpawnIndexOff);
                decomp::call<void>(kGuestPlayerMode2UpdateTail, this, cached_index);
            }
        }
    }
}