#include <game/AreaTask.h>

namespace {

constexpr u32 kMainGameInstanceEa = 0x101E7D7Cu;
constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseTaskInstanceEa = 0x101D15F0u;
constexpr u32 kSwitchFlagMgrInstanceEa = 0x101DB06Cu;
constexpr u32 kActorCoinMgrInstanceEa = 0x101DB43Cu;
constexpr u32 kBalloonMgrInstanceEa = 0x101D159Cu;
constexpr u32 kGuestMgrCd548Ea = 0x101CD548u;
constexpr u32 kPlayerMgrInstanceEa = 0x101E6994u;
constexpr u32 kBgScrollMgrInstanceEa = 0x101E7C54u;
constexpr u32 kBgInstanceEa = 0x101DAB94u;
constexpr u32 kGuestMgrDb064Ea = 0x101DB064u;
constexpr u32 kGuestMgrDf8b4Ea = 0x101DF8B4u;
constexpr u32 kGuestMgrDafacEa = 0x101DAFACu;
constexpr u32 kGuestMgrDc398Ea = 0x101DC398u;
constexpr u32 kBgTexMgrInstanceEa = 0x101DB014u;
constexpr u32 kFragmentMgrInstanceEa = 0x101D155Cu;
constexpr u32 kTottenMgrInstanceEa = 0x101D0264u;
constexpr u32 kTouchDrcMgrInstanceEa = 0x101E10C0u;
constexpr u32 kFukidashiMgrInstanceEa = 0x101D157Cu;
constexpr u32 kGuestMgrE077cEa = 0x101E077Cu;
constexpr u32 kActorStatusInstanceEa = 0x101C30D0u;
constexpr u32 kActorCreateMgrInstanceEa = 0x101C30C0u;
constexpr u32 kDistantViewMgrInstanceEa = 0x101CD394u;
constexpr u32 kGuestMgrD4ea4Ea = 0x101D4EA4u;
constexpr u32 kArchiveHeapEa = 0x101E8040u;

constexpr u32 kSafeStringVtableEa = 0x100B6750u;
constexpr u32 kNameBgTexMgrEa = 0x100B68ACu;
constexpr u32 kNameFragmentMgrEa = 0x100B68A0u;
constexpr u32 kNameDistantViewMgrEa = 0x100B68B8u;
constexpr u32 kNameDialogHeapEa = 0x100B68C8u;

constexpr u32 kApplyNextFileGoto = 0x024D29B8u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kCourseFileGetAreaData = 0x02699D00u;
constexpr u32 kSetLoopType = 0x024B5B20u;
constexpr u32 kSub_024B5A88 = 0x024B5A88u;
constexpr u32 kSub_024B4984 = 0x024B4984u;
constexpr u32 kSub_024B4CCC = 0x024B4CCCu;
constexpr u32 kSwitchFlagMgrInit = 0x0269BF18u;
constexpr u32 kActorCoinMgrResetA = 0x026CA4F8u;
constexpr u32 kActorCoinMgrResetB = 0x026CA2C0u;
constexpr u32 kSub_0202B098 = 0x0202B098u;
constexpr u32 kPlayerMgrInit = 0x02917C94u;
constexpr u32 kBgTexMgrCreate = 0x0269383Cu;
constexpr u32 kBgCreate = 0x02684EF0u;
constexpr u32 kBgScrollMgrCreate = 0x029A60E4u;
constexpr u32 kBgScrollMgrInit = 0x029A641Cu;
constexpr u32 kItemMgrCreate = 0x0251DE24u;
constexpr u32 kFragmentMgrCreate = 0x024B0FBCu;
constexpr u32 kQuakeCreate = 0x024C47B4u;
constexpr u32 kAttentionMgrCreate = 0x0200CC0Cu;
constexpr u32 kBgInitArea = 0x02685D44u;
constexpr u32 kSub_0269B16C = 0x0269B16Cu;
constexpr u32 kSub_02816D14 = 0x02816D14u;
constexpr u32 kSub_0268CEE8 = 0x0268CEE8u;
constexpr u32 kSub_027435B4 = 0x027435B4u;
constexpr u32 kSub_024B5CB8 = 0x024B5CB8u;
constexpr u32 kBalloonMgrReset = 0x024B8EE4u;
constexpr u32 kSub_022C9218 = 0x022C9218u;
constexpr u32 kSub_025C09E0 = 0x025C09E0u;
constexpr u32 kSub_02582D64 = 0x02582D64u;
constexpr u32 kSub_0264EE90 = 0x0264EE90u;
constexpr u32 kSub_0257FFC0 = 0x0257FFC0u;
constexpr u32 kOpenNamedArchive = 0x02A0A7ACu;
constexpr u32 kTrackArchive = 0x02A0D584u;
constexpr u32 kBgTexMgrInit = 0x02693A24u;
constexpr u32 kFragmentMgrInit = 0x024B1050u;
constexpr u32 kTottenMgrInit = 0x02423454u;
constexpr u32 kTouchDrcMgrInit = 0x02893EE4u;
constexpr u32 kFukidashiSlotReset = 0x025C8628u;
constexpr u32 kSub_0284FC4C = 0x0284FC4Cu;
constexpr u32 kSub_0284FCD0 = 0x0284FCD0u;
constexpr u32 kActorStatusInit = 0x0200BC34u;
constexpr u32 kCreateForAreaEnterA = 0x0200684Cu;
constexpr u32 kCreateForAreaEnterB = 0x02006F18u;
constexpr u32 kTouchDrcMgrPostEnter = 0x02893E64u;
constexpr u32 kBgPostEnter = 0x0268B674u;
constexpr u32 kTottenMgrPostEnter = 0x024238C8u;
constexpr u32 kDistantViewMgrCreate = 0x022A76E0u;
constexpr u32 kDistantViewMgrInit = 0x022A7C00u;
constexpr u32 kLoadSizedArchive = 0x02A0C1FCu;
constexpr u32 kSub_029FF9DC = 0x029FF9DCu;

constexpr u32 kCourseExitInsideCourse = 5u;
constexpr u32 kSceneEnterTypeAreaReload = 3u;
constexpr u32 kCourseTaskPlayerModeSpecial = 3u;
constexpr u32 kFukidashiSlotCount = 6u;
constexpr u32 kFukidashiSlotStride = 0x17A4u;
constexpr u32 kDialogHeapSize = 0x4000u;

struct GuestName {
    u32 text_ea;
    u32 vtable_ea;
};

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

inline void* guest_object(u32 instance_ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(guest_word(instance_ea)));
}

inline u32 self_ea(const AreaTask* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void* open_named_archive(u32 name_ea, GuestName* name)
{
    name->text_ea = name_ea;
    name->vtable_ea = kSafeStringVtableEa;
    return decomp::call<void*>(kOpenNamedArchive, 0u, name, 0u, 1u, 0u);
}

u32 track_archive(void* archive)
{
    if (archive == nullptr)
        return 1u;
    return decomp::call<u32>(kTrackArchive, guest_object(kArchiveHeapEa), archive);
}

void invoke_archive(void* archive)
{
    const u32 archive_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(archive));
    const u32 inner_ea = guest_word(archive_ea + 0xCu);
    const u32 function_ea = guest_word(inner_ea + 0x2Cu);
    decomp::call<void>(function_ea, archive);
}

void untrack_archive(u32 track_id)
{
    if (track_id != 1u)
        decomp::call<u32>(kTrackArchive, guest_object(kArchiveHeapEa), track_id);
}

void create_area_singletons()
{
    decomp::call<void>(kBgTexMgrCreate, 0u);
    decomp::call<void>(kBgCreate, 0u);
    decomp::call<void>(kBgScrollMgrCreate, 0u);
}

void init_area_managers(u32 info_ea, u32 enter_fresh)
{
    const u8 file_no = guest_byte(info_ea + 0x12u);
    const u8 next_goto = guest_byte(info_ea + 0x13u);
    const u8 area_id = guest_byte(info_ea + 0x14u);

    decomp::call<void>(kPlayerMgrInit, guest_object(kPlayerMgrInstanceEa), file_no, next_goto);
    create_area_singletons();
    decomp::call<void>(
        kBgScrollMgrInit, guest_object(kBgScrollMgrInstanceEa), file_no, next_goto, area_id);
    decomp::call<void>(kItemMgrCreate, 0u);
    decomp::call<void>(kFragmentMgrCreate, 0u);
    decomp::call<void>(kQuakeCreate, 0u);
    decomp::call<void>(kAttentionMgrCreate, 0u);
    decomp::call<void>(kBgInitArea, guest_object(kBgInstanceEa));
    decomp::call<void>(kSub_0269B16C, guest_object(kGuestMgrDb064Ea));
    decomp::call<void>(kSub_02816D14, guest_object(kGuestMgrDf8b4Ea));
    decomp::call<void>(kSub_0268CEE8, guest_object(kGuestMgrDafacEa));
    decomp::call<void>(
        kSub_027435B4, guest_object(kGuestMgrDc398Ea), file_no, next_goto, enter_fresh);
}

void setup_area_hooks(AreaTask* self)
{
    decomp::call<void>(kSub_024B5CB8, self);

    const u32 task_ea = self_ea(self);
    void* const hook_bd8 = reinterpret_cast<void*>(static_cast<uintptr_t>(guest_word(task_ea + 0xBD8u)));
    if (hook_bd8 != nullptr)
        decomp::call<void>(kSub_025C09E0, hook_bd8);

    void* const hook_bdc = reinterpret_cast<void*>(static_cast<uintptr_t>(guest_word(task_ea + 0xBDCu)));
    if (hook_bdc != nullptr)
        decomp::call<void>(kSub_02582D64, hook_bdc);

    void* const hook_be0 = reinterpret_cast<void*>(static_cast<uintptr_t>(guest_word(task_ea + 0xBE0u)));
    if (hook_be0 != nullptr)
        decomp::call<void>(kSub_0264EE90, hook_be0);

    void* const hook_d4ea4 = guest_object(kGuestMgrD4ea4Ea);
    if (hook_d4ea4 != nullptr)
        decomp::call<void>(kSub_0257FFC0, hook_d4ea4);
}

void reset_fukidashi_slots()
{
    const u32 mgr_ea = guest_word(kFukidashiMgrInstanceEa);
    const u32 slot_base = mgr_ea + 0x10u;
    for (u32 index = 0; index < kFukidashiSlotCount; ++index)
    {
        decomp::call<void>(
            kFukidashiSlotReset,
            reinterpret_cast<void*>(static_cast<uintptr_t>(slot_base + index * kFukidashiSlotStride)));
    }
}

}  // namespace

// Address: 0x024B5D30
void AreaTask::prepare()
{
    guest_word(static_cast<u32>(reinterpret_cast<uintptr_t>(guest_object(kMainGameInstanceEa))) + 0x20u,
               kCourseExitInsideCourse);

    const u32 info_ea = guest_word(kCourseInfoInstanceEa);
    decomp::call<void>(kApplyNextFileGoto, reinterpret_cast<void*>(static_cast<uintptr_t>(info_ea)));

    const u32 enter_fresh =
        guest_word(info_ea + 0x18u) == kSceneEnterTypeAreaReload ? 0u : 1u;

    const u8 file_no = guest_byte(info_ea + 0x12u);
    void* const course_file = decomp::call<void*>(
        kCourseDataGetFile, guest_object(kCourseDataInstanceEa), static_cast<u32>(file_no));
    decomp::call<void>(
        kCourseFileGetAreaData,
        course_file,
        static_cast<u32>(guest_byte(info_ea + 0x14u)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(self_ea(this) + 0x71Cu)));

    decomp::call<void>(kSetLoopType, this);

    const u32 course_task_ea = guest_word(kCourseTaskInstanceEa);
    if (guest_word(course_task_ea + 0x280u) == kCourseTaskPlayerModeSpecial)
    {
        const u32 packed = decomp::call<u32>(kSub_024B5A88, this);
        guest_word(self_ea(this) + 0x750u, packed >> 1);
    }

    decomp::call<void>(kSub_024B4984, 0u);
    decomp::call<void>(kSub_024B4CCC, 0u);

    if (enter_fresh != 0u)
    {
        decomp::call<void>(
            kSwitchFlagMgrInit, guest_object(kSwitchFlagMgrInstanceEa), 1u, file_no);
        decomp::call<void>(kActorCoinMgrResetA, guest_object(kActorCoinMgrInstanceEa));
        decomp::call<void>(kSub_0202B098);
        init_area_managers(info_ea, enter_fresh);
        setup_area_hooks(this);
    }
    else
    {
        decomp::call<void>(
            kSwitchFlagMgrInit, guest_object(kSwitchFlagMgrInstanceEa), 0u, file_no);
        decomp::call<void>(kActorCoinMgrResetB, guest_object(kActorCoinMgrInstanceEa));
        decomp::call<void>(kBalloonMgrReset, guest_object(kBalloonMgrInstanceEa));
        decomp::call<void>(kSub_022C9218, guest_object(kGuestMgrCd548Ea));
        decomp::call<void>(kActorCoinMgrResetA, guest_object(kActorCoinMgrInstanceEa));
        decomp::call<void>(kSub_0202B098);
        init_area_managers(info_ea, enter_fresh);
        setup_area_hooks(this);
    }

    GuestName bg_tex_name;
    void* const bg_tex_archive = open_named_archive(kNameBgTexMgrEa, &bg_tex_name);
    const u32 bg_tex_track = track_archive(bg_tex_archive);
    decomp::call<void>(kBgTexMgrInit, guest_object(kBgTexMgrInstanceEa), file_no, 0u);
    invoke_archive(bg_tex_archive);
    untrack_archive(bg_tex_track);

    GuestName fragment_name;
    void* const fragment_archive = open_named_archive(kNameFragmentMgrEa, &fragment_name);
    const u32 fragment_track = track_archive(fragment_archive);
    decomp::call<void>(kFragmentMgrInit, guest_object(kFragmentMgrInstanceEa), 0u);
    invoke_archive(fragment_archive);
    untrack_archive(fragment_track);

    decomp::call<void>(kTottenMgrInit, guest_object(kTottenMgrInstanceEa));
    decomp::call<void>(kTouchDrcMgrInit, guest_object(kTouchDrcMgrInstanceEa));
    reset_fukidashi_slots();

    decomp::call<void>(kSub_0284FC4C, 0u);
    decomp::call<void>(kSub_0284FCD0, guest_object(kGuestMgrE077cEa));
    decomp::call<void>(kActorStatusInit, guest_object(kActorStatusInstanceEa));

    if (enter_fresh != 0u)
    {
        decomp::call<void>(kCreateForAreaEnterA, guest_object(kActorCreateMgrInstanceEa));
        decomp::call<void>(kTouchDrcMgrPostEnter, guest_object(kTouchDrcMgrInstanceEa));
        decomp::call<void>(kBgPostEnter, guest_object(kBgInstanceEa));
        decomp::call<void>(kTottenMgrPostEnter, guest_object(kTottenMgrInstanceEa));
    }
    else
    {
        decomp::call<void>(kCreateForAreaEnterB, guest_object(kActorCreateMgrInstanceEa));
        decomp::call<void>(kBgPostEnter, guest_object(kBgInstanceEa));
        decomp::call<void>(kTottenMgrPostEnter, guest_object(kTottenMgrInstanceEa));
    }

    GuestName distant_view_name;
    void* const distant_view_archive = open_named_archive(kNameDistantViewMgrEa, &distant_view_name);
    const u32 distant_view_track = track_archive(distant_view_archive);
    decomp::call<void>(kDistantViewMgrCreate, 0u);
    decomp::call<void>(
        kDistantViewMgrInit,
        guest_object(kDistantViewMgrInstanceEa),
        file_no,
        static_cast<u32>(guest_byte(info_ea + 0x14u)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(self_ea(this) + 0x71Cu)));
    invoke_archive(distant_view_archive);
    untrack_archive(distant_view_track);

    GuestName dialog_heap_name;
    dialog_heap_name.text_ea = kNameDialogHeapEa;
    dialog_heap_name.vtable_ea = kSafeStringVtableEa;
    void* const dialog_heap = decomp::call<void*>(
        kLoadSizedArchive, kDialogHeapSize, &dialog_heap_name, 0u, 1u, 0u);
    guest_word(self_ea(this) + 0x738u, static_cast<u32>(reinterpret_cast<uintptr_t>(dialog_heap)));

    decomp::call<void>(kSub_029FF9DC, this);
    guest_byte(self_ea(this) + 0xCAu, 1u);
}
