#include <actor/ActorCreateMgrEnterB.h>
#include <game/CourseTask.h>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>

extern "C" uint8_t vm_ld8(uint32_t ea);
extern "C" void vm_st8(uint32_t ea, uint8_t v);
extern "C" void vm_st32(uint32_t ea, uint32_t v);

namespace {

constexpr u32 kActorStatusInstanceEa = 0x101C30D0u;
constexpr u32 kActorStatusEnterGateByteOff = 0x14u;

constexpr u32 kMgrSpawnCounterBaseOff = 0x10u;
constexpr u32 kMgrSpawnCounterEndOff = 0x28u;
constexpr u32 kMgrSpawnFlagTableOff = 0x30u;
constexpr u32 kMgrCachedSpawnIndexOff = 0x41Cu;
constexpr u32 kMgrPartitionWalkCounterOff = 0x1460u;

constexpr u32 kSpawnFlagSlotCount = 1000u;
constexpr u32 kSpawnFlagLowTwoClearMask = 0xFCu;
constexpr u32 kMaxAreaIndex = 0x40u;

constexpr u32 kGuestBlockSet = 0x29F1E88u;
constexpr u32 kGuestResetAreaEnterPartitionTable = 0x02004880u;
constexpr u32 kGuestCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kWalkMapActorsInBox = 0x02004EC4u;
constexpr u32 kCourseContextSideEffect = 0x29A6650u;
constexpr u32 kBgScrollMgrInstanceEa = 0x101E7C54u;
constexpr u32 kTouchDrcMgrInstanceEa = 0x101E10C0u;
constexpr u32 kTouchDrcPostEnterNotify = 0x2896A64u;

constexpr u32 kCourseFileSpawnIndexGuestOff = 0x98u;
constexpr u32 kCourseFileMapActorCursorTableOff = 0xB8u;
constexpr u32 kCourseFileMapActorRemainingTableOff = 0x1B8u;
constexpr u32 kCourseFileSpawnStateOffsetTableOff = 0x2B8u;

constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr u32 kCourseTaskPlayerAuxByteOff = 0x284u;

constexpr u32 kAreaEnterWalkModeFirst = 5u;
constexpr u32 kAreaEnterWalkModeSecond = 4u;
constexpr u32 kAreaEnterRegionModeB = 4u;
constexpr u32 kAreaEnterCourseTaskTailModeB = 4u;
constexpr u32 kSpawnAreaEnterCourseTaskTail = 0x02005978u;
constexpr u32 kSpawnAreaEnterCourseTaskTailB = 0x02006B28u;
constexpr u32 kSpawnAreaEnterDeferredQueuedRows = 0x0200613Cu;
constexpr u32 kSpawnDeferredWalkListMid = 0x0200550Cu;
constexpr u32 kSpawnDeferredWalkListHigh = 0x02005734u;

constexpr u32 kEnterStackFrameSize = 0xB88u;

u8* enter_stack_slot(u32 slot_off) {
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(
        decomp::guest_gpr(1) - (kEnterStackFrameSize - slot_off)));
}

}  // namespace

// Address: 0x02006F18
void ActorCreateMgr::createForAreaEnterB_()
{
    const u32 actor_status_ea = decomp::be32(kActorStatusInstanceEa);
    const u8 enter_gate =
        *reinterpret_cast<const u8*>(static_cast<uintptr_t>(actor_status_ea) +
                                     kActorStatusEnterGateByteOff);
    if (enter_gate != 0u)
        return;

    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 spawn_flag_ea = mgr_ea + kMgrSpawnFlagTableOff;
    for (u32 off = kMgrSpawnCounterBaseOff; off <= kMgrSpawnCounterEndOff; off += 4u)
        vm_st32(mgr_ea + off, 0u);

    decomp::call<void>(kGuestResetAreaEnterPartitionTable, this);

    u8* const defer_low_buf = enter_stack_slot(0x0Cu);
    u8* const defer_mid_buf = enter_stack_slot(0x2F4u);
    u8* const defer_high_buf = enter_stack_slot(0x158u);
    u8* const walk_scratch_buf = enter_stack_slot(0x6B4u);

    decomp::call<void>(kGuestBlockSet, defer_low_buf, 0x50u, defer_low_buf + 0xc);
    decomp::call<void>(kGuestBlockSet, defer_high_buf, 0x64u, defer_high_buf + 0xc);

    vm_st32(mgr_ea + kMgrPartitionWalkCounterOff, 0u);

    for (u32 slot = 0; slot < kSpawnFlagSlotCount; ++slot)
        vm_st8(spawn_flag_ea + slot,
                static_cast<u8>(vm_ld8(spawn_flag_ea + slot) & kSpawnFlagLowTwoClearMask));
    vm_st8(spawn_flag_ea,
            static_cast<u8>(vm_ld8(spawn_flag_ea) & kSpawnFlagLowTwoClearMask));

    const u8 file_index = CourseInfo::instance()->getFileNo();
    const u8 area_id = static_cast<u8>(CourseInfo::instance()->getAreaNo());
    CourseData* const course_data = CourseData::instance();
    CourseDataFile* const course_file = decomp::call<CourseDataFile*>(
        kGuestCourseDataGetFile, course_data, static_cast<u32>(file_index));
    (void)decomp::call<CourseDataFile*>(kGuestCourseDataGetFile, course_data,
                                        static_cast<u32>(file_index));
    (void)decomp::call<CourseDataFile*>(kGuestCourseDataGetFile, course_data,
                                        static_cast<u32>(file_index));
    (void)decomp::call<CourseDataFile*>(kGuestCourseDataGetFile, course_data,
                                        static_cast<u32>(file_index));

    const u32 course_file_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_file));
    vm_st32(mgr_ea + kMgrCachedSpawnIndexOff,
            decomp::be32(course_file_ea + kCourseFileSpawnIndexGuestOff));

    const u32 area_table_index = (area_id < kMaxAreaIndex) ? static_cast<u32>(area_id) : 0u;
    const u32 spawn_state_offset =
        decomp::be32(course_file_ea + kCourseFileSpawnStateOffsetTableOff + area_table_index * 4u);

    u8* spawn_flag_ptr = reinterpret_cast<u8*>(static_cast<uintptr_t>(spawn_flag_ea));
    if (spawn_state_offset < kSpawnFlagSlotCount)
        spawn_flag_ptr =
            reinterpret_cast<u8*>(static_cast<uintptr_t>(spawn_flag_ea + spawn_state_offset));

    MapActorData* map_actor_cursor = reinterpret_cast<MapActorData*>(static_cast<uintptr_t>(
        decomp::be32(course_file_ea + kCourseFileMapActorCursorTableOff + area_table_index * 4u)));
    u32 map_actor_remaining = decomp::be32(
        course_file_ea + kCourseFileMapActorRemainingTableOff + area_table_index * 4u);

    decomp::call<void>(
        kWalkMapActorsInBox,
        this,
        spawn_flag_ptr,
        map_actor_cursor,
        map_actor_remaining,
        kAreaEnterWalkModeFirst,
        defer_low_buf,
        defer_mid_buf,
        defer_high_buf,
        walk_scratch_buf);

    const u32 scroll_mgr = decomp::be32(kBgScrollMgrInstanceEa);
    decomp::call<void>(kCourseContextSideEffect, scroll_mgr, defer_low_buf);

    decomp::call<void>(kSpawnDeferredWalkListMid, this, defer_low_buf, kAreaEnterRegionModeB);
    decomp::call<void>(kSpawnDeferredWalkListHigh, this, defer_high_buf, kAreaEnterRegionModeB);

    (void)decomp::call<CourseDataFile*>(kGuestCourseDataGetFile, course_data,
                                        static_cast<u32>(file_index));
    (void)decomp::call<CourseDataFile*>(kGuestCourseDataGetFile, course_data,
                                        static_cast<u32>(file_index));

    spawn_flag_ptr = reinterpret_cast<u8*>(static_cast<uintptr_t>(spawn_flag_ea));
    if (spawn_state_offset < kSpawnFlagSlotCount)
        spawn_flag_ptr =
            reinterpret_cast<u8*>(static_cast<uintptr_t>(spawn_flag_ea + spawn_state_offset));

    map_actor_cursor = reinterpret_cast<MapActorData*>(static_cast<uintptr_t>(
        decomp::be32(course_file_ea + kCourseFileMapActorCursorTableOff + area_table_index * 4u)));
    map_actor_remaining = decomp::be32(
        course_file_ea + kCourseFileMapActorRemainingTableOff + area_table_index * 4u);

    decomp::call<void>(
        kWalkMapActorsInBox,
        this,
        spawn_flag_ptr,
        map_actor_cursor,
        map_actor_remaining,
        kAreaEnterWalkModeSecond,
        defer_low_buf,
        defer_mid_buf,
        defer_high_buf,
        walk_scratch_buf);

    CourseTask* course_task = CourseTask::instance();
    u32 course_task_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_task));
    u32 player_mode = decomp::be32(course_task_ea + kCourseTaskPlayerModeOff);
    if (player_mode == 3u) {
        decomp::call<void>(kSpawnAreaEnterCourseTaskTail, this, kAreaEnterCourseTaskTailModeB);
        course_task = CourseTask::instance();
        course_task_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_task));
        player_mode = decomp::be32(course_task_ea + kCourseTaskPlayerModeOff);
    }
    if (player_mode == 2u) {
        const u8 aux =
            *reinterpret_cast<const u8*>(static_cast<uintptr_t>(course_task_ea) +
                                         kCourseTaskPlayerAuxByteOff);
        if (aux != 0u) {
            decomp::call<void>(kSpawnAreaEnterCourseTaskTailB, this);
            const u32 spawn_index = decomp::be32(mgr_ea + kMgrCachedSpawnIndexOff);
            decomp::call<void>(kSpawnAreaEnterDeferredQueuedRows, this, spawn_index);
        }
    }

    const u32 touch_mgr = decomp::be32(kTouchDrcMgrInstanceEa);
    decomp::call<void>(kTouchDrcPostEnterNotify, touch_mgr, 1u);
}