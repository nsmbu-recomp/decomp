#include <game/AreaTask.h>

#include <input/PadCommon.h>

namespace {

constexpr u32 kCourseTaskInstanceEa = 0x101D15F0u;
constexpr u32 kInputMgrInstanceEa = 0x101D2DF8u;
constexpr u32 kActorStatusInstanceEa = 0x101C30D0u;
constexpr u32 kEventMgrInstanceEa = 0x101D136Cu;
constexpr u32 kCourseInfoSubEa = 0x101D18B8u;
constexpr u32 kGuestMgrD4ea4Ea = 0x101D4EA4u;
constexpr u32 kPlayerMgrInstanceEa = 0x101E6994u;
constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kMainGameInstanceEa = 0x101E7D7Cu;
constexpr u32 kPauseMgrInstanceEa = 0x101D830Cu;
constexpr u32 kApplyFlagObjectEa = 0x101E7D9Cu;
constexpr u32 kActorMgrInstanceEa = 0x101C30C8u;
constexpr u32 kProfileMiniGameMgrEa = 0x10003DB4u;
constexpr u32 kProfileMiniGameMgrRDashEa = 0x10003DB8u;
constexpr u32 kMiniGameTypeInfoEa = 0x101EAD78u;
constexpr u32 kMiniGameTypeGuardEa = 0x101EAD7Cu;
constexpr u32 kMiniGameTypeNameEa = 0x100B6838u;
constexpr u32 kBalloonMgrInstanceEa = 0x101D159Cu;
constexpr u32 kBgInstanceEa = 0x101DAB94u;
constexpr u32 kGuestMgrD2b3cEa = 0x101D2B3Cu;
constexpr u32 kActorCollisionCheckMgrEa = 0x101C95D8u;
constexpr u32 kActorBgCollisionMgrEa = 0x101C9360u;
constexpr u32 kBgScrollMgrInstanceEa = 0x101E7C54u;
constexpr u32 kCourseTimerInstanceEa = 0x101D15F4u;
constexpr u32 kCoinOriginInstanceEa = 0x101DB040u;
constexpr u32 kBgTexMgrInstanceEa = 0x101DB014u;
constexpr u32 kGuestMgrE077cEa = 0x101E077Cu;
constexpr u32 kTouchDrcMgrInstanceEa = 0x101E10C0u;
constexpr u32 kSwitchFlagMgrInstanceEa = 0x101DB06Cu;
constexpr u32 kFragmentMgrInstanceEa = 0x101D155Cu;
constexpr u32 kQuakeInstanceEa = 0x101D1660u;
constexpr u32 kDistantViewMgrInstanceEa = 0x101CD394u;
constexpr u32 kGuestMgrDafacEa = 0x101DAFACu;
constexpr u32 kGuestMgrDf8b4Ea = 0x101DF8B4u;
constexpr u32 kActorCreateMgrInstanceEa = 0x101C30C0u;
constexpr u32 kBlockMgrInstanceEa = 0x101DB964u;
constexpr u32 kActorCoinMgrInstanceEa = 0x101DB43Cu;
constexpr u32 kGuestMgrDc398Ea = 0x101DC398u;
constexpr u32 kGuestMgrDb064Ea = 0x101DB064u;
constexpr u32 kGuestMgrD5224Ea = 0x101D5224u;
constexpr u32 kPtclMgrInstanceEa = 0x101CD3A8u;

constexpr u32 kFloat640Ea = 0x100B6870u;
constexpr u32 kFloat360Ea = 0x100B6874u;
constexpr u32 kFloatZeroEa = 0x100B694Cu;
constexpr u32 kFloatOneEa = 0x100B6958u;

constexpr u32 kSub_0202B008 = 0x0202B008u;
constexpr u32 kSub_024B6AEC = 0x024B6AECu;
constexpr u32 kSub_024B6C7C = 0x024B6C7Cu;
constexpr u32 kCourseInfoSub_024D3888 = 0x024D3888u;
constexpr u32 kCourseInfoIsStaffCredit = 0x024D3928u;
constexpr u32 kSub_028EE8F8 = 0x028EE8F8u;
constexpr u32 kActorMgrFind = 0x02009B6Cu;
constexpr u32 kSub_0250E7D8 = 0x0250E7D8u;
constexpr u32 kSub_0250E588 = 0x0250E588u;
constexpr u32 kSub_024B93D4 = 0x024B93D4u;
constexpr u32 kSub_02685F5C = 0x02685F5Cu;
constexpr u32 kEventMgrExecute = 0x024A5F24u;
constexpr u32 kSub_024D97DC = 0x024D97DCu;
constexpr u32 kSub_0219E1E0 = 0x0219E1E0u;
constexpr u32 kSub_02192DD0 = 0x02192DD0u;
constexpr u32 kSub_029A6880 = 0x029A6880u;
constexpr u32 kSub_023675FC = 0x023675FCu;
constexpr u32 kSub_024C1438 = 0x024C1438u;
constexpr u32 kCoinOriginUpdate = 0x02698DB0u;
constexpr u32 kSub_0200B9A0 = 0x0200B9A0u;
constexpr u32 kSub_0269469C = 0x0269469Cu;
constexpr u32 kSub_0284FCE0 = 0x0284FCE0u;
constexpr u32 kActorMgrExecute = 0x02009D58u;
constexpr u32 kTouchDrcMgrUpdate = 0x02896D70u;
constexpr u32 kSub_0269CD14 = 0x0269CD14u;
constexpr u32 kSub_024B10B0 = 0x024B10B0u;
constexpr u32 kQuakeUpdate = 0x024C4870u;
constexpr u32 kDistantViewMgrUpdate = 0x022A9070u;
constexpr u32 kSub_0268D360 = 0x0268D360u;
constexpr u32 kSub_02817C0C = 0x02817C0Cu;
constexpr u32 kActorCollisionCheckMgrExecute = 0x0219E228u;
constexpr u32 kSub_02918C54 = 0x02918C54u;
constexpr u32 kActorCreateMgrUpdate = 0x02007A5Cu;
constexpr u32 kBlockMgrUpdate = 0x0270D294u;
constexpr u32 kSub_026CA6BC = 0x026CA6BCu;
constexpr u32 kSub_0200B6CC = 0x0200B6CCu;
constexpr u32 kSub_02918B84 = 0x02918B84u;
constexpr u32 kSub_02744090 = 0x02744090u;
constexpr u32 kSub_0269B3E4 = 0x0269B3E4u;
constexpr u32 kSub_0250D5C0 = 0x0250D5C0u;
constexpr u32 kSub_0268B67C = 0x0268B67Cu;
constexpr u32 kSub_025C0A78 = 0x025C0A78u;
constexpr u32 kSub_02580B04 = 0x02580B04u;
constexpr u32 kSub_02583940 = 0x02583940u;
constexpr u32 kSub_0264EFE0 = 0x0264EFE0u;
constexpr u32 kSub_0258B408 = 0x0258B408u;
constexpr u32 kPtclMgrExecute = 0x022AD4E0u;

constexpr u32 kPlayerCount = 4u;
constexpr u32 kPlayerStride = 0x48u;
constexpr u32 kControllerStride = 0x194u;
constexpr u32 kCourseTaskPlayerModeSpecial = 3u;

inline u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

inline void guest_word(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

inline u8 guest_byte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

inline void guest_byte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

inline f32 guest_float(u32 ea)
{
    return decomp::bef32(ea);
}

inline void guest_float(u32 ea, f32 value)
{
    decomp::bef32(ea) = value;
}

inline void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

inline void* guest_object(u32 instance_ea)
{
    return guest_ptr(guest_word(instance_ea));
}

inline u32 self_ea(const AreaTask* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void clear_pause_flags(u32 task_ea)
{
    for (u32 index = 0; index < kPlayerCount; ++index)
        guest_byte(task_ea + 0x749u + index, 0u);
}

void call_mgr(u32 instance_ea, u32 function_ea)
{
    decomp::call<void>(function_ea, guest_object(instance_ea));
}

void call_optional(u32 object_ea, u32 function_ea)
{
    if (object_ea != 0u)
        decomp::call<void>(function_ea, guest_ptr(object_ea));
}

bool pause_gates_block(u32 input_ea)
{
    if ((guest_byte(input_ea + 0x56Cu) & 0x80u) != 0u)
        return true;
    if (guest_byte(input_ea + 0x56Du) != 0u)
        return true;
    if (guest_byte(guest_word(kActorStatusInstanceEa) + 0x14u) != 0u)
        return true;
    if (guest_word(guest_word(kEventMgrInstanceEa) + 0x20u) != 0u)
        return true;
    if (guest_byte(guest_word(kCourseInfoSubEa) + 0x824u) != 0u)
        return true;
    return false;
}

bool mini_game_mgr_blocks_pause()
{
    const u32 apply_ea = guest_word(kApplyFlagObjectEa);
    const u32 profile_ea =
        guest_byte(apply_ea + 0x11u) != 0u ? kProfileMiniGameMgrRDashEa : kProfileMiniGameMgrEa;
    const u32 actor_mgr_ea = guest_word(kActorMgrInstanceEa);
    const u32 found_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(decomp::call<void*>(
        kActorMgrFind,
        guest_ptr(actor_mgr_ea),
        guest_word(profile_ea),
        guest_word(actor_mgr_ea + 0x6A24u))));
    if (found_ea == guest_word(actor_mgr_ea + 0x6A2Cu))
        return false;

    const u32 actor_ea = guest_word(found_ea);
    if (actor_ea == 0u)
        return false;

    if (guest_word(kMiniGameTypeGuardEa) == 0u)
    {
        guest_word(kMiniGameTypeGuardEa, 1u);
        guest_word(kMiniGameTypeInfoEa, kMiniGameTypeNameEa);
    }

    const u32 type_vt = guest_word(actor_ea + 0x4Cu);
    const u32 type_fn = guest_word(type_vt + 0xCu);
    if (decomp::call<u32>(type_fn, guest_ptr(actor_ea), guest_ptr(kMiniGameTypeInfoEa)) == 0u)
        return false;
    if (guest_word(found_ea) == 0u)
        return false;
    if (guest_byte(actor_ea + 0x6Eu) != 0u)
        return false;
    return true;
}

bool open_pause_menu(u32 task_ea, u32 player_index)
{
    if (guest_word(kPauseMgrInstanceEa) == 0u)
        return false;
    decomp::call<void>(kSub_024B6C7C, guest_ptr(task_ea), player_index);
    clear_pause_flags(task_ea);
    return true;
}

void update_camera_pair(u32 task_ea, u32 input_ea)
{
    const f32 axis_y = guest_float(input_ea + 0x554u);
    const f32 axis_x = guest_float(input_ea + 0x550u);
    const f32 zero = guest_float(kFloatZeroEa);
    const f32 one = guest_float(kFloatOneEa);
    const f32 screen_x = guest_float(kFloat640Ea);
    const f32 screen_y = guest_float(kFloat360Ea);
    const f32 clamped_y = axis_y >= 0.0f ? axis_y : zero;
    const f32 scaled_y = (clamped_y + clamped_y) - one;
    const f32 target_y = zero * scaled_y + screen_y;
    const f32 target_x = zero * axis_x + screen_x;

    const f32 cur_y = guest_float(task_ea + 0xBC4u);
    const f32 cur_x = guest_float(task_ea + 0xBC0u);
    const f32 dy = cur_y - target_y;
    const f32 dx = cur_x - target_x;
    const f32 dist2 = dx * dx + dy * dy;
    const f32 threshold = guest_float(task_ea + 0xBD4u);
    if (!(dist2 <= threshold))
    {
        const u32 target_ea = decomp::guest_gpr(1) - 0x10u;
        guest_float(target_ea, target_x);
        guest_float(target_ea + 4u, target_y);
        decomp::call<void>(
            kSub_023675FC,
            guest_ptr(task_ea + 0xBC0u),
            guest_ptr(target_ea),
            guest_float(task_ea + 0xBCCu));
    }

    f32 out_x = guest_float(task_ea + 0xBC0u);
    f32 out_y = guest_float(task_ea + 0xBC4u);
    if (!(out_x == screen_x))
        out_x = screen_x;
    if (!(out_y == screen_y))
        out_y = screen_y;
    guest_float(task_ea + 0xBC0u, out_x);
    guest_float(task_ea + 0xBC4u, out_y);
}

void run_area_updates(u32 task_ea, u32 input_ea)
{
    if (guest_byte(task_ea + 0x754u) != 0u && guest_word(input_ea + 0x514u) == 2u)
    {
        guest_byte(guest_word(kCourseTaskInstanceEa) + 0x28Du, 0u);
        decomp::call<void>(kSub_0250E7D8, guest_ptr(input_ea));
        input_ea = guest_word(kInputMgrInstanceEa);
    }

    decomp::call<void>(kSub_0250E588, guest_ptr(input_ea));
    call_mgr(kBalloonMgrInstanceEa, kSub_024B93D4);
    call_mgr(kBgInstanceEa, kSub_02685F5C);
    call_mgr(kEventMgrInstanceEa, kEventMgrExecute);
    call_mgr(kGuestMgrD2b3cEa, kSub_024D97DC);
    call_mgr(kActorCollisionCheckMgrEa, kSub_0219E1E0);
    call_mgr(kActorBgCollisionMgrEa, kSub_02192DD0);
    decomp::call<void>(kSub_029A6880, guest_object(kBgScrollMgrInstanceEa), 0u);

    update_camera_pair(task_ea, guest_word(kInputMgrInstanceEa));

    call_mgr(kCourseTimerInstanceEa, kSub_024C1438);
    call_mgr(kCoinOriginInstanceEa, kCoinOriginUpdate);
    call_mgr(kActorStatusInstanceEa, kSub_0200B9A0);
    call_mgr(kBgTexMgrInstanceEa, kSub_0269469C);
    call_mgr(kGuestMgrE077cEa, kSub_0284FCE0);
    call_mgr(kActorMgrInstanceEa, kActorMgrExecute);
    call_mgr(kTouchDrcMgrInstanceEa, kTouchDrcMgrUpdate);
    call_mgr(kSwitchFlagMgrInstanceEa, kSub_0269CD14);
    call_mgr(kFragmentMgrInstanceEa, kSub_024B10B0);
    call_mgr(kQuakeInstanceEa, kQuakeUpdate);
    call_mgr(kDistantViewMgrInstanceEa, kDistantViewMgrUpdate);
    call_mgr(kGuestMgrDafacEa, kSub_0268D360);
    call_mgr(kGuestMgrDf8b4Ea, kSub_02817C0C);
    call_mgr(kActorCollisionCheckMgrEa, kActorCollisionCheckMgrExecute);
    call_mgr(kPlayerMgrInstanceEa, kSub_02918C54);
    call_mgr(kActorCreateMgrInstanceEa, kActorCreateMgrUpdate);
    call_mgr(kBlockMgrInstanceEa, kBlockMgrUpdate);
    call_mgr(kActorCoinMgrInstanceEa, kSub_026CA6BC);
    call_mgr(kActorStatusInstanceEa, kSub_0200B6CC);
    call_mgr(kPlayerMgrInstanceEa, kSub_02918B84);
    call_mgr(kGuestMgrDc398Ea, kSub_02744090);
    call_mgr(kGuestMgrDb064Ea, kSub_0269B3E4);
    decomp::call<void>(kSub_0250D5C0, guest_object(kInputMgrInstanceEa));
    call_mgr(kBgInstanceEa, kSub_0268B67C);

    call_optional(guest_word(task_ea + 0xBD8u), kSub_025C0A78);
    call_optional(guest_word(kGuestMgrD4ea4Ea), kSub_02580B04);
    call_optional(guest_word(task_ea + 0xBDCu), kSub_02583940);
    call_optional(guest_word(task_ea + 0xBE0u), kSub_0264EFE0);
    call_optional(guest_word(kGuestMgrD5224Ea), kSub_0258B408);

    if (guest_word(guest_word(kEventMgrInstanceEa) + 0x20u) == 0u)
    {
        const u32 course_task_ea = guest_word(kCourseTaskInstanceEa);
        guest_word(course_task_ea + 0x44Cu, guest_word(course_task_ea + 0x44Cu) + 1u);
    }

    call_mgr(kPtclMgrInstanceEa, kPtclMgrExecute);
}

}  // namespace

// Address: 0x024B6E68
void AreaTask::calc()
{
    const u32 task_ea = self_ea(this);
    const u32 course_task_ea = guest_word(kCourseTaskInstanceEa);

    if (guest_byte(task_ea + 0x748u) != 0u)
    {
        guest_byte(task_ea + 0x748u, 0u);
        decomp::call<void>(kSub_0202B008);
    }

    const bool skip_pause = decomp::call<u32>(kSub_024B6AEC, this) != 0u;
    u32 input_ea = guest_word(kInputMgrInstanceEa);

    if (!skip_pause && !pause_gates_block(input_ea))
    {
        if (guest_word(course_task_ea + 0x280u) == kCourseTaskPlayerModeSpecial)
        {
            const u32 hook_ea = guest_word(kGuestMgrD4ea4Ea);
            if (hook_ea != 0u && guest_byte(hook_ea + 0x261u) != 0u)
                decomp::call<void>(kSub_024B6C7C, this, 0u);
            clear_pause_flags(task_ea);
        }
        else
        {
            const u32 players_ea = course_task_ea + 0x124u + 0x14u;
            bool pause_seen = false;
            bool opened_pause = false;

            for (u32 index = 0; index < kPlayerCount; ++index)
            {
                const u32 slot_ea = players_ea + index * kPlayerStride;
                if (guest_byte(slot_ea) == 0u)
                {
                    guest_byte(task_ea + 0x749u + index, 0u);
                    continue;
                }

                const s32 life_cnt = static_cast<s32>(guest_word(slot_ea + 4u));
                if (life_cnt <= 0)
                {
                    guest_byte(task_ea + 0x749u + index, 0u);
                    continue;
                }

                const u32 pause_disable = guest_word(guest_word(kPlayerMgrInstanceEa) + 0x90u);
                if ((pause_disable & (1u << index)) != 0u)
                {
                    guest_byte(task_ea + 0x749u + index, 0u);
                    continue;
                }

                const u32 hold =
                    guest_word(task_ea + 0xCCu + index * kControllerStride);
                const bool plus_held = (hold & cPadFlagCommon_Plus) != 0u;
                const bool flag_set = guest_byte(task_ea + 0x749u + index) != 0u;

                if (!plus_held && !flag_set)
                {
                    const u32 main_game_ea = guest_word(kMainGameInstanceEa);
                    const u32 pad0_hold = guest_word(task_ea + 0xCCu);
                    if (guest_word(main_game_ea + 0x10u) == 1u &&
                        (pad0_hold & cPadFlagCommon_Touch) != 0u)
                    {
                        pause_seen = true;
                        const u32 pause_ea = guest_word(kPauseMgrInstanceEa);
                        if (pause_ea != 0u)
                            guest_byte(pause_ea + 0x200u, 1u);
                    }
                    else if (!pause_seen)
                    {
                        continue;
                    }
                }
                else
                {
                    pause_seen = true;
                }

                bool try_pause = false;
                if (decomp::call<u32>(
                        kCourseInfoSub_024D3888, guest_object(kCourseInfoInstanceEa)) != 0u)
                {
                    try_pause = !mini_game_mgr_blocks_pause();
                }
                else if (decomp::call<u32>(
                             kCourseInfoIsStaffCredit, guest_object(kCourseInfoInstanceEa)) == 0u)
                {
                    try_pause = true;
                }
                else if (decomp::call<u32>(kSub_028EE8F8, 1u) != 0u)
                {
                    try_pause = true;
                }
                else
                {
                    clear_pause_flags(task_ea);
                    continue;
                }

                if (try_pause)
                {
                    open_pause_menu(task_ea, index);
                    opened_pause = true;
                    break;
                }

                clear_pause_flags(task_ea);
            }

            if (opened_pause)
                return;
        }
    }

    input_ea = guest_word(kInputMgrInstanceEa);
    run_area_updates(task_ea, input_ea);
}
