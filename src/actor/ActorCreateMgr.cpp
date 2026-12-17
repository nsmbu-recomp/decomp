#include <actor/ActorCreateMgr.h>

#include <actor/ActorCreateMgrInit.h>
#include <actor/ActorCreateMgrPrePack.h>
#include <actor/ActorCreateMgrWalk.h>
#include <actor/ActorCreateParam.h>
#include <actor/ActorMgr.h>
#include <actor/MapActor.h>
#include <actor/Profile.h>
#include <game/CourseTask.h>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>

#include <cstring>

extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kMapActorSpawnIntToFloatBiasEa = 0x10000B10u;

constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr u32 kCourseTaskPlayerAuxByteOff = 0x284u;

constexpr u32 kMgrSpawnCounterBaseOff = 0x10u;
constexpr u32 kMgrSpawnCounterEndOff = 0x28u;
constexpr u32 kMgrSpawnFlagTableOff = 0x30u;
constexpr u32 kMgrDeferredQueueHeadOff = 0x420u;
constexpr u32 kMgrCachedSpawnIndexOff = 0x41Cu;
constexpr u32 kMgrDeferredQueueRowBaseOff = 0x422u;
constexpr u32 kMgrDeferredRowFlagBaseOff = 0xD82u;
constexpr u32 kMgrPartitionWalkCounterOff = 0x1460u;

constexpr u32 kSpawnFlagSlotCount = 1000u;
constexpr u32 kDeferredQueueSlotCount = 0x12Cu;

constexpr u32 kGuestWalkListInit = 0x29F1E88u;
constexpr u32 kWalkMapActorsInBox = 0x02004EC4u;
constexpr u32 kCourseContextSideEffect = 0x29A6650u;
constexpr u32 kBgScrollMgrInstanceEa = 0x101E7C54u;
constexpr u32 kTouchDrcMgrInstanceEa = 0x101E10C0u;
constexpr u32 kTouchDrcPostEnterNotify = 0x2896A64u;

constexpr u32 kCourseFileMapActorCursorGuestOff = 0x20u;
constexpr u32 kCourseFileSpawnIndexGuestOff = 0x98u;

constexpr u32 kAreaEnterWalkModeFirst = 3u;
constexpr u32 kAreaEnterWalkModeSecond = 2u;
constexpr u32 kAreaEnterRegionModeA = 2u;
constexpr u32 kAreaEnterCourseTaskTailModeA = 2u;

constexpr u32 kActorRttiInitGuardEa = 0x101E9CBCu;
constexpr u32 kActorFindFuncStorageEa = 0x101E9CC0u;
constexpr u32 kActorFindFuncInitEa = 0x10000A70u;

f32 mapActorGridOffsetToWorldFloat(s32 grid_units)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | (static_cast<u32>(grid_units) ^ 0x80000000u);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kMapActorSpawnIntToFloatBiasEa);
    return static_cast<f32>(biased);
}

}  // namespace

ActorCreateMgr* ActorCreateMgr::sInstance = nullptr;

// Address: 0x0200684C
void ActorCreateMgr::createForAreaEnter_()
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    u8* const spawn_flag_table = reinterpret_cast<u8*>(this) + kMgrSpawnFlagTableOff;

    for (u32 slot = 0; slot < kSpawnFlagSlotCount; ++slot)
        spawn_flag_table[slot] = 0u;
    spawn_flag_table[0] = 0u;

    decomp::be16(mgr_ea + kMgrDeferredQueueHeadOff) = 0u;

    for (u32 off = kMgrSpawnCounterBaseOff; off <= kMgrSpawnCounterEndOff; off += 4u)
        decomp::be32(mgr_ea + off) = 0u;

    resetAreaEnterPartitionTable_();

    MapActorWalkList defer_low{};
    MapActorWalkList defer_mid{};
    MapActorWalkList defer_high{};
    MapActorWalkRecord scratch{};

    decomp::call<void>(
        kGuestWalkListInit,
        reinterpret_cast<u8*>(&defer_low),
        0x50u,
        reinterpret_cast<u8*>(&defer_low) + 0xc);
    decomp::call<void>(
        kGuestWalkListInit,
        reinterpret_cast<u8*>(&defer_high),
        0x64u,
        reinterpret_cast<u8*>(&defer_high) + 0xc);

    u8* const deferred_rows = reinterpret_cast<u8*>(this) + kMgrDeferredQueueRowBaseOff;
    u8* const deferred_row_flags = reinterpret_cast<u8*>(this) + kMgrDeferredRowFlagBaseOff;
    for (u32 slot = 0; slot < kDeferredQueueSlotCount; ++slot) {
        u8* const row = deferred_rows + slot * 8u;
        row[0] = 0xFFu;
        row[1] = 0u;
        *reinterpret_cast<u16*>(row + 4u) = 0u;
        deferred_row_flags[slot] = 0u;
    }

    decomp::be32(mgr_ea + kMgrPartitionWalkCounterOff) = 0u;

    const u8 file_index = CourseInfo::instance()->getFileNo();

    CourseDataFile* const course_file =
        CourseData::instance()->getFile(static_cast<s32>(file_index));
    const u32 course_file_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_file));
    decomp::be32(mgr_ea + kMgrCachedSpawnIndexOff) =
        decomp::be32(course_file_ea + kCourseFileSpawnIndexGuestOff);

    MapActorData* const entry_cursor = reinterpret_cast<MapActorData*>(static_cast<uintptr_t>(
        decomp::be32(course_file_ea + kCourseFileMapActorCursorGuestOff)));
    u32 map_actor_remaining = decomp::be32(mgr_ea + kMgrCachedSpawnIndexOff);

    decomp::call<void>(
        kWalkMapActorsInBox,
        this,
        spawn_flag_table,
        entry_cursor,
        map_actor_remaining,
        kAreaEnterWalkModeFirst,
        &defer_low,
        &defer_mid,
        &defer_high,
        &scratch);

    const u32 scroll_mgr = decomp::be32(kBgScrollMgrInstanceEa);
    decomp::call<void>(kCourseContextSideEffect, scroll_mgr);

    decomp::call<void>(0x0200550Cu, this, &defer_low, kAreaEnterRegionModeA);
    decomp::call<void>(0x02005734u, this, &defer_high, kAreaEnterRegionModeA);

    CourseDataFile* const course_file_after_regions =
        CourseData::instance()->getFile(static_cast<s32>(file_index));
    const u32 course_file_after_regions_ea =
        static_cast<u32>(reinterpret_cast<uintptr_t>(course_file_after_regions));
    MapActorData* const entry_cursor_second = reinterpret_cast<MapActorData*>(static_cast<uintptr_t>(
        decomp::be32(course_file_after_regions_ea + kCourseFileMapActorCursorGuestOff)));
    map_actor_remaining = decomp::be32(mgr_ea + kMgrCachedSpawnIndexOff);

    decomp::call<void>(
        kWalkMapActorsInBox,
        this,
        spawn_flag_table,
        entry_cursor_second,
        map_actor_remaining,
        kAreaEnterWalkModeSecond,
        &defer_low,
        &defer_mid,
        &defer_high,
        &scratch);

    CourseTask* const course_task = CourseTask::instance();
    const u32 course_task_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_task));
    const u32 player_mode = decomp::be32(course_task_ea + kCourseTaskPlayerModeOff);
    if (player_mode == 3u)
        decomp::call<void>(0x02005978u, this, kAreaEnterCourseTaskTailModeA);
    if (player_mode == 2u) {
        const u8 aux =
            *reinterpret_cast<const u8*>(static_cast<uintptr_t>(course_task_ea) +
                                         kCourseTaskPlayerAuxByteOff);
        if (aux != 0u) {
            decomp::call<void>(0x02005B7Cu, this);
            const u32 spawn_index = decomp::be32(mgr_ea + kMgrCachedSpawnIndexOff);
            decomp::call<void>(0x0200613Cu, this, spawn_index);
        }
    }

    const u32 touch_mgr = decomp::be32(kTouchDrcMgrInstanceEa);
    decomp::call<void>(kTouchDrcPostEnterNotify, touch_mgr, 1u);
}

#if 0 // not a decomp slot until verified (gen.py skips #if 0)
// Address: 0x02007A5C
void ActorCreateMgr::update_()
{
    /* Sketch:
     * if (ActorStatus::instance() == nullptr || ActorStatus byte at guest +0x14 != 0)
     *   return;
     *
     * Build a screen/world visibility axis-aligned box from the live course context pointer at 0x101E7C54
     * (camera / scroll floats at +0x10, +0x14, +0x68, +0x6c, +0x70, +0x7c on that object, plus rodata margin constants).
     * Compare opposing edges and stash min/max floats on the stack for later overlap tests.
     *
     * When the course-context min/max ordering test fails (inactive viewport band), set file_index/area_id
     * from CourseInfo::sInstance (+0x12 file index, +0x14 area id) without the early-exit branch.
     * When the ordering test passes, call guest helpers 0x02007204(this) and 0x0200724C(this);
     * if either returns non-zero, return immediately (spawn pass suppressed for this frame).
     *
     * course = CourseData::instance();
     * file = course->getFile(file_index);   // 0x0269A2DC
     *
     * remaining = file->_1b8[area_id] (per-area MapActor count); clamp area index when area >= 0x40.
     * actor_cursor = file->_b8[area_id] (start of that area's MapActorData array).
     * if (remaining == 0 || actor_cursor == nullptr)
     *   return;
     *
     * spawn_flag_ptr = (u8*)this + 0x30;
     * if (area < 0x40)
     *   spawn_flag_ptr += file->_2b8[area];   // cumulative spawn-state index from CourseDataFile::parse
     * if (remaining == 1)
     *   remaining = 1;   // retail keeps single-actor slot distinct before loop
     *
     * profile_table = MapActor::cProfileID;   // 0x101ECD8C, 724 entries (reject type index >= 0x2D4)
     *
     * while (remaining != 0) {
     *   entry = actor_cursor;                 // advances by sizeof(MapActorData) each trip (0x18)
     *   type_index = entry->type;
     *   if (type_index >= 0x2D4)
     *     goto next_entry;
     *
     *   profile_slot = Profile::get(type_index);   // 0x02019774 — Profile* at MapActor::cProfileID[type_index]
     *   profile = profile_slot->mProfileObject;     // word at Profile wrapper +0x8 in guest layout
     *   if (profile == nullptr)
     *     goto next_entry;
     *
     *   if (*spawn_flag_ptr & 1)                  // already spawned for this slot
     *     goto next_entry;
     *   if (profile->field_at_0x20 & 0x0C12)        // profile filter mask; skip spawn
     *     goto next_entry;
     *
     *   Decode world position from MapActorData offset halfwords (+0x02, +0x04) plus profile bbox halfwords
     *   (+0x08, +0x0C, +0x10, +0x14, +0x18, +0x1A, +0x1C, +0x1E on profile) using the retail fixed-point /
     *   double-bias path; form a spawn AABB and test overlap against the stacked visibility box
     *   (+0x34..+0x40 stack temps). Optionally tighten against the same 0x101E7C54 context floats (+0x68/+0x6c).
     *
     *   in_view = overlap succeeds;
     *
     *   course_task = CourseTask::sInstance;
     *   player_mode = course_task->guest +0x280;
     *   if (player_mode == 3) {
     *     if ((profile->field_at_0x20 & (1 << 5)) == 0)   // bit 0x20 branch in retail
     *       goto next_entry;
     *   } else if (player_mode == 2) {
     *     if (course_task->guest +0x284 != 0 && (profile->field_at_0x20 & (1 << 9)) != 0)
     *       goto next_entry;
     *   }
     *   if (!in_view)
     *     goto next_entry;
     *
     *   if (*spawn_flag_ptr & 2) {
     *     // Spawn-state bit 1: screen-space cull path instead of stacked world overlap.
     *     Build float pairs on stack from profile halfwords (+0x18..+0x1E) and rodata bias 0x100B0B48;
     *     if (!ActorCullUtil::screenCullCheck(world_box, profile_cull_range))   // 0x02008838
     *       goto next_entry;
     *     *spawn_flag_ptr &= ~2;                  // clear bit 1 after successful screen cull
     *   }
     *
     *   if ((profile->field_at_0x20 & (1 << 5)) == 0)
     *     guest 0x02007294(this, entry);           // prefetch / side table hook before spawn
     *
     *   spawnFromMapActorData_(spawn_flag_ptr, entry, &profile->create_info, &zero_parent_word, position_z);
     *
     * next_entry:
     *   remaining--;
     *   spawn_flag_ptr++;
     *   actor_cursor += sizeof(MapActorData);
     * }
     *
     * if (CourseTask::sInstance->guest +0x280 == 2 && CourseTask::sInstance->guest +0x284 != 0)
     *   guest 0x02007350(this, *(u32*)((u8*)this + 0x41C));
     */
}
#endif

// Address: 0x02004C84
ActorBase* ActorCreateMgr::spawnFromMapActorData_(
    u8* spawn_flag_ptr,
    const MapActorData* entry,
    const ActorCreateInfo* create_info,
    const u32* parent_id_word)
{
    const bool is_map_obj =
        (static_cast<u16>(create_info->flag) & static_cast<u16>(ActorCreateInfo::cFlag_MapObj)) != 0u;

    f32 position_z = 0.0f;
    if (is_map_obj) {
        position_z =
            (entry->layer != 0u)
                ? ActorCreateMgrPrePack::prePackZBiasMapObjWithLayer_(this)
                : ActorCreateMgrPrePack::prePackZBiasMapObjNoLayer_(this);
    } else {
        position_z =
            (entry->layer != 0u)
                ? ActorCreateMgrPrePack::prePackZBiasActorWithLayer_(this)
                : ActorCreateMgrPrePack::prePackZBiasActorNoLayer_(this);
    }

    const s32 world_x_grid =
        static_cast<s32>(entry->offset.x) + create_info->offset_x;
    const s32 world_y_grid_negated =
        -(static_cast<s32>(entry->offset.y) - create_info->offset_y);

    ActorCreateParam param;
    param.param_0 = entry->param_0;
    param.param_1 = entry->param_1;
    param.parent_id = ActorUniqueID(*parent_id_word);
    param.profile = Profile::get(MapActor::cProfileID[entry->type]);
    param.position.x = mapActorGridOffsetToWorldFloat(world_x_grid);
    param.position.y = mapActorGridOffsetToWorldFloat(world_y_grid_negated);
    param.position.z = position_z;
    param.param_ex_0.course.layer = entry->layer;
    param.param_ex_0.course.switch_flag_0 = static_cast<u8>(entry->switch_flags & 0xFFu);
    param.param_ex_0.course.switch_flag_1 = static_cast<u8>(entry->switch_flags >> 8);
    param.param_ex_1.course.movement_id = entry->movement_id;
    param.param_ex_1.course.link_id = entry->link_id;
    param.param_ex_1.course.init_state_flag = entry->init_state;

    ActorBase* actor =
        ActorMgr::instance()->createImmediately(param, ActorMgr::cCreateOption_ActiveLater);

    *spawn_flag_ptr |= 3u;

    if (actor != nullptr) {
        CourseTask* const course_task = CourseTask::instance();
        if (course_task != nullptr) {
            const u32 course_task_ea = decomp::arg_u32(course_task);
            if (decomp::be32(course_task_ea + kCourseTaskPlayerModeOff) == 3u) {
                const u32 actor_ea = decomp::arg_u32(actor);
                if (*reinterpret_cast<const u8*>(static_cast<uintptr_t>(actor_ea) + 0x0Fu) == 0u) {
                    u32& rtti_init_guard =
                        *reinterpret_cast<u32*>(static_cast<uintptr_t>(kActorRttiInitGuardEa));
                    if (rtti_init_guard == 0u) {
                        rtti_init_guard = 1u;
                        *reinterpret_cast<u32*>(static_cast<uintptr_t>(kActorFindFuncStorageEa)) =
                            kActorFindFuncInitEa;
                    }

                    const u32 secondary_vtable_ea = decomp::be32(actor_ea + 0x4Cu);
                    const u32 spawn_hook_ea = decomp::be32(secondary_vtable_ea + 0xCu);
                    if (decomp::call<s32>(spawn_hook_ea, actor) != 0) {
                        *reinterpret_cast<u8*>(static_cast<uintptr_t>(actor_ea) + 0x20Eu) = 0u;
                    }
                }
            }
        }
    }

    return actor;
}