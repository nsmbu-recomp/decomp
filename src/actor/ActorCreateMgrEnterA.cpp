#include <actor/ActorCreateMgrEnterA.h>

#include <actor/MapActor.h>
#include <game/CourseTask.h>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>

extern "C" void vm_st8(uint32_t ea, uint8_t v);
extern "C" void vm_st16(uint32_t ea, uint16_t v);
extern "C" void vm_st32(uint32_t ea, uint32_t v);

namespace {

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
constexpr u32 kGuestResetAreaEnterPartitionTable = 0x02004880u;
constexpr u32 kGuestCourseDataGetFile = 0x0269A2DCu;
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

constexpr u32 kEnterStackFrameSize = 0xB78u;

u8* enter_stack_slot(u32 slot_off) {
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(
        decomp::guest_gpr(1) - (kEnterStackFrameSize - slot_off)));
}

}  // namespace

// Address: 0x0200684C
void ActorCreateMgr::createForAreaEnter_()
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 spawn_flag_ea = mgr_ea + kMgrSpawnFlagTableOff;

    for (u32 slot = 0; slot < kSpawnFlagSlotCount; ++slot)
        vm_st8(spawn_flag_ea + slot, 0u);

    for (u32 off = kMgrSpawnCounterBaseOff; off <= kMgrSpawnCounterEndOff; off += 4u)
        vm_st32(mgr_ea + off, 0u);

    decomp::call<void>(kGuestResetAreaEnterPartitionTable, this);

    u8* const defer_low_buf = enter_stack_slot(0x0Cu);
    u8* const defer_mid_buf = enter_stack_slot(0x2F4u);
    u8* const defer_high_buf = enter_stack_slot(0x158u);
    u8* const walk_scratch_buf = enter_stack_slot(0x6B4u);

    decomp::call<void>(kGuestWalkListInit, defer_low_buf, 0x50u, defer_low_buf + 0xc);
    decomp::call<void>(kGuestWalkListInit, defer_high_buf, 0x64u, defer_high_buf + 0xc);

    const u8 file_index = CourseInfo::instance()->getFileNo();
    CourseData* const course_data = CourseData::instance();
    (void)decomp::call<CourseDataFile*>(
        kGuestCourseDataGetFile, course_data, static_cast<u32>(file_index));

    u8* const deferred_rows = reinterpret_cast<u8*>(this) + kMgrDeferredQueueRowBaseOff;
    u8* const deferred_row_flags = reinterpret_cast<u8*>(this) + kMgrDeferredRowFlagBaseOff;
    for (u32 slot = 0; slot < kDeferredQueueSlotCount; ++slot) {
        const u32 row_ea =
            mgr_ea + kMgrDeferredQueueRowBaseOff + slot * 8u;
        vm_st8(row_ea + 0u, 0xFFu);
        vm_st8(row_ea + 1u, 0u);
        vm_st16(row_ea + 4u, 0u);
        vm_st8(mgr_ea + kMgrDeferredRowFlagBaseOff + slot, 0u);
    }
    vm_st16(mgr_ea + kMgrDeferredQueueHeadOff, 0u);

    vm_st32(mgr_ea + kMgrPartitionWalkCounterOff, 0u);

    CourseDataFile* const course_file = decomp::call<CourseDataFile*>(
        kGuestCourseDataGetFile, course_data, static_cast<u32>(file_index));
    const u32 course_file_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_file));
    vm_st32(mgr_ea + kMgrCachedSpawnIndexOff,
            decomp::be32(course_file_ea + kCourseFileSpawnIndexGuestOff));

    MapActorData* const entry_cursor = reinterpret_cast<MapActorData*>(static_cast<uintptr_t>(
        decomp::be32(course_file_ea + kCourseFileMapActorCursorGuestOff)));
    u32 map_actor_remaining = decomp::be32(mgr_ea + kMgrCachedSpawnIndexOff);

    decomp::call<void>(
        kWalkMapActorsInBox,
        this,
        reinterpret_cast<u8*>(static_cast<uintptr_t>(spawn_flag_ea)),
        entry_cursor,
        map_actor_remaining,
        kAreaEnterWalkModeFirst,
        defer_low_buf,
        defer_mid_buf,
        defer_high_buf,
        walk_scratch_buf);

    const u32 scroll_mgr = decomp::be32(kBgScrollMgrInstanceEa);
    decomp::call<void>(kCourseContextSideEffect, scroll_mgr,
                        reinterpret_cast<u8*>(static_cast<uintptr_t>(spawn_flag_ea)));

    decomp::call<void>(0x0200550Cu, this, defer_low_buf, kAreaEnterRegionModeA);
    decomp::call<void>(0x02005734u, this, defer_high_buf, kAreaEnterRegionModeA);

    CourseDataFile* const course_file_after_regions = decomp::call<CourseDataFile*>(
        kGuestCourseDataGetFile, course_data, static_cast<u32>(file_index));
    const u32 course_file_after_regions_ea =
        static_cast<u32>(reinterpret_cast<uintptr_t>(course_file_after_regions));
    MapActorData* const entry_cursor_second = reinterpret_cast<MapActorData*>(static_cast<uintptr_t>(
        decomp::be32(course_file_after_regions_ea + kCourseFileMapActorCursorGuestOff)));
    map_actor_remaining =
        decomp::be32(course_file_after_regions_ea + kCourseFileSpawnIndexGuestOff);
    vm_st32(mgr_ea + kMgrCachedSpawnIndexOff, map_actor_remaining);

    decomp::call<void>(
        kWalkMapActorsInBox,
        this,
        reinterpret_cast<u8*>(static_cast<uintptr_t>(spawn_flag_ea)),
        entry_cursor_second,
        map_actor_remaining,
        kAreaEnterWalkModeSecond,
        defer_low_buf,
        defer_mid_buf,
        defer_high_buf,
        walk_scratch_buf);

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