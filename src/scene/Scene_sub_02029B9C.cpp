#include <scene/Scene.h>

#include <cstdint>

namespace {

constexpr uintptr_t kGameAudioInstanceEa = 0x101C63E0u;
constexpr uintptr_t kCourseInfoInstanceEa = 0x101D18ECu;
constexpr uintptr_t kCourseInfoSubObjectEa = 0x101D18B8u;
constexpr uintptr_t kMainGameInstanceEa = 0x101E7D7Cu;
constexpr uintptr_t kTaskClassStringOpsEa = 0x10004EE4u;
constexpr uintptr_t kPlayerCountBgmTableEa = 0x10004FE4u;
constexpr uintptr_t kGuestScratchSpOffset = 0x170u;

constexpr u32 kSeadTaskIdInit = 0x0202B314u;
constexpr u32 kChangeSceneBgm = 0x02028898u;
constexpr u32 kStrTailCompareMax = 5u;

constexpr u32 kFactoryCourseTask = 0x0202B4C8u;
constexpr u32 kFactoryMap = 0x020292B8u;
constexpr u32 kFactoryBoot = 0x0202930Cu;
constexpr u32 kFactoryTitle = 0x0202B51Cu;
constexpr u32 kFactoryMenuWrapper = 0x0202B570u;
constexpr u32 kFactory0x0202B5C8 = 0x0202B5C8u;
constexpr u32 kFactoryMenu = 0x0202B61Cu;
constexpr u32 kFactory0x0202B670 = 0x0202B670u;
constexpr u32 kFactoryPostTitle = 0x0202B6C4u;
constexpr u32 kFactory0x0202B71C = 0x0202B71Cu;
constexpr u32 kFactory0x0202B770 = 0x0202B770u;
constexpr u32 kFactory0x0202B7C4 = 0x0202B7C4u;
constexpr u32 kFactory0x0202B818 = 0x0202B818u;
constexpr u32 kFactoryCourseSelect = 0x0202B86Cu;

inline u8 guest_u8(uintptr_t ea)
{
    return *reinterpret_cast<const u8*>(ea);
}

inline u16 guest_u16(uintptr_t ea)
{
    const u8 hi = guest_u8(ea);
    const u8 lo = guest_u8(ea + 1u);
    return static_cast<u16>((static_cast<u16>(hi) << 8) | lo);
}

inline u32 guest_sp_scratch()
{
    return decomp::guest_gpr(1) - kGuestScratchSpOffset;
}

inline u32 task_type(const sead::TaskClassID* id)
{
    return static_cast<u32>(decomp::be32(reinterpret_cast<uintptr_t>(id)));
}

inline u32 task_payload(const sead::TaskClassID* id)
{
    return static_cast<u32>(decomp::be32(reinterpret_cast<uintptr_t>(id) + 4u));
}

inline void* game_audio_ptr()
{
    const u32 ea = static_cast<u32>(decomp::be32(kGameAudioInstanceEa));
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

inline void change_scene_bgm(void* audio, const sead::TaskClassID* next_scene, u32 param)
{
    decomp::call<void>(kChangeSceneBgm, audio, next_scene, param);
}

inline void call_task_class_ops_14(u32 ops_ea, u32 arg_buf_ea)
{
    const u32 vtable = static_cast<u32>(decomp::be32(static_cast<uintptr_t>(ops_ea)));
    const u32 entry = static_cast<u32>(decomp::be32(static_cast<uintptr_t>(vtable) + 0x14u));
    decomp::call<void>(entry, reinterpret_cast<void*>(static_cast<uintptr_t>(arg_buf_ea)));
}

inline bool compare_cstring_task_words(u32 left_word, u32 right_word)
{
    if (left_word == right_word)
        return true;

    u32 left_ptr = left_word;
    u32 right_tail = right_word;
    right_tail -= 1u;

    u32 remaining = kStrTailCompareMax;
    while (remaining-- != 0u)
    {
        const u8 left_ch = guest_u8(static_cast<uintptr_t>(left_ptr));
        const u8 right_ch = guest_u8(static_cast<uintptr_t>(right_tail + 1u));
        right_tail += 1u;
        if (left_ch != right_ch)
            return false;
        if (left_ch == 0u)
            return true;
        left_ptr += 1u;
    }
    return false;
}

enum class CFactoryCheck
{
    Matched,
    Mismatch,
    Forward,
};

CFactoryCheck check_cfactory_id(const sead::TaskClassID* next, u32 expected_factory, u32 stage_index)
{
    const u32 type = task_type(next);
    if (type != static_cast<u32>(sead::TaskClassID::cFactory))
        return CFactoryCheck::Forward;

    if (type < static_cast<u32>(sead::TaskClassID::cString))
        return task_payload(next) == expected_factory ? CFactoryCheck::Matched : CFactoryCheck::Mismatch;

    if (type == static_cast<u32>(sead::TaskClassID::cString))
    {
        const u32 sp = guest_sp_scratch();
        const u32 id_buf = sp + 8u + stage_index * 8u;
        const u32 cmp_buf = sp + 0x78u + stage_index * 8u;

        decomp::be32(static_cast<uintptr_t>(id_buf)) = task_payload(next);
        decomp::be32(static_cast<uintptr_t>(id_buf + 4u)) = static_cast<u32>(kTaskClassStringOpsEa);
        decomp::be32(static_cast<uintptr_t>(cmp_buf)) = expected_factory;

        decomp::call<void>(kSeadTaskIdInit, reinterpret_cast<void*>(static_cast<uintptr_t>(id_buf)));
        const u32 ops = static_cast<u32>(kTaskClassStringOpsEa);
        call_task_class_ops_14(ops, id_buf);
        call_task_class_ops_14(ops, cmp_buf);

        const u32 left = static_cast<u32>(decomp::be32(static_cast<uintptr_t>(id_buf)));
        const u32 right = static_cast<u32>(decomp::be32(static_cast<uintptr_t>(cmp_buf)));
        return compare_cstring_task_words(left, right) ? CFactoryCheck::Matched : CFactoryCheck::Mismatch;
    }

    return CFactoryCheck::Forward;
}

void fail_course_map_special(void* audio, const sead::TaskClassID* next_scene)
{
    const u32 course_info =
        static_cast<u32>(decomp::be32(kCourseInfoInstanceEa));
    const u8 course_no = guest_u8(static_cast<uintptr_t>(course_info) + 0x1du);

    if (decomp::call<bool>(0x024D3918u, static_cast<u32>(course_no)))
    {
        change_scene_bgm(audio, next_scene, 0x18u);
        return;
    }

    if (!decomp::call<bool>(0x024D3930u, static_cast<u32>(course_no)))
    {
        change_scene_bgm(audio, next_scene, 0x03u);
        return;
    }

    const u32 sub = static_cast<u32>(decomp::be32(kCourseInfoSubObjectEa));
    if (!decomp::call<bool>(0x024D0FF4u, reinterpret_cast<void*>(static_cast<uintptr_t>(sub))))
    {
        change_scene_bgm(audio, next_scene, 0x03u);
        return;
    }

    change_scene_bgm(audio, next_scene, 0x11u);
}

void fail_menu_wrapper_maingame(void* audio, const sead::TaskClassID* next_scene)
{
    const u32 main_game = static_cast<u32>(decomp::be32(kMainGameInstanceEa));
    const u32 block = main_game + 0x20000u;
    const u16 value = guest_u16(static_cast<uintptr_t>(block) + 0x1e0au);

    if (value == 0xAu || value == 0x8Au || value == 0x808Au)
        change_scene_bgm(audio, next_scene, 0x16u);
    else
        change_scene_bgm(audio, next_scene, 0x15u);
}

void fail_course_select_player_slots(void* audio, const sead::TaskClassID* next_scene)
{
    const u32 main_game = static_cast<u32>(decomp::be32(kMainGameInstanceEa));
    u8 slot = guest_u8(static_cast<uintptr_t>(main_game) + 0x19fu);
    if (slot > 8u)
        slot = 8u;

    const u32 table_ptr = static_cast<u32>(kPlayerCountBgmTableEa + (static_cast<u32>(slot) << 2u));
    const u32 param = static_cast<u32>(decomp::be32(static_cast<uintptr_t>(table_ptr)));
    change_scene_bgm(audio, next_scene, param);
}

bool run_cfactory_stage(const sead::TaskClassID* next_scene, void* audio, u32 expected, u32 stage_index,
                        u32 mismatch_param)
{
    const CFactoryCheck result = check_cfactory_id(next_scene, expected, stage_index);
    if (result == CFactoryCheck::Mismatch)
    {
        change_scene_bgm(audio, next_scene, mismatch_param);
        return false;
    }
    return true;
}

} // namespace

// Address: 0x02029B9C
void sub_02029B9C(const sead::TaskClassID* next_scene, u32 snd_param_unused)
{
    (void)snd_param_unused;

    if (task_type(next_scene) == static_cast<u32>(sead::TaskClassID::cInvalid))
        return;

    void* const audio = game_audio_ptr();
    if (audio == nullptr)
        return;

    const u32 type = task_type(next_scene);

    // Stage: CourseTask (0x0202B4C8)
    if (type == static_cast<u32>(sead::TaskClassID::cFactory))
    {
        const CFactoryCheck course = check_cfactory_id(next_scene, kFactoryCourseTask, 0u);
        if (course == CFactoryCheck::Mismatch)
        {
            fail_course_map_special(audio, next_scene);
            return;
        }
    }

    // Stage: map creator (0x020292B8)
    if (type == static_cast<u32>(sead::TaskClassID::cFactory))
    {
        const CFactoryCheck map_stage = check_cfactory_id(next_scene, kFactoryMap, 1u);
        if (map_stage == CFactoryCheck::Mismatch)
        {
            fail_course_map_special(audio, next_scene);
            return;
        }
    }

    // Stage: BootScene factory (0x0202930C)
    if (type == static_cast<u32>(sead::TaskClassID::cFactory))
    {
        const CFactoryCheck boot = check_cfactory_id(next_scene, kFactoryBoot, 2u);
        if (boot == CFactoryCheck::Mismatch)
        {
            change_scene_bgm(audio, next_scene, 0x00u);
            return;
        }
    }

    // Stage: TitleScene (0x0202B51C)
    if (type == static_cast<u32>(sead::TaskClassID::cFactory))
    {
        const CFactoryCheck title = check_cfactory_id(next_scene, kFactoryTitle, 3u);
        if (title == CFactoryCheck::Mismatch)
        {
            change_scene_bgm(audio, next_scene, 0x03u);
            return;
        }
    }

    // Stage: empty-file Menu wrapper (0x0202B570)
    if (type == static_cast<u32>(sead::TaskClassID::cFactory))
    {
        const CFactoryCheck menu_wrap = check_cfactory_id(next_scene, kFactoryMenuWrapper, 4u);
        if (menu_wrap == CFactoryCheck::Mismatch)
        {
            fail_menu_wrapper_maingame(audio, next_scene);
            return;
        }
    }

    if (!run_cfactory_stage(next_scene, audio, kFactory0x0202B5C8, 5u, 0x19u))
        return;

    if (!run_cfactory_stage(next_scene, audio, kFactoryMenu, 6u, 0x1Au))
        return;

    if (!run_cfactory_stage(next_scene, audio, kFactory0x0202B670, 7u, 0x12u))
        return;

    if (!run_cfactory_stage(next_scene, audio, kFactoryPostTitle, 8u, 0x05u))
        return;

    if (!run_cfactory_stage(next_scene, audio, kFactory0x0202B71C, 9u, 0x06u))
        return;

    if (!run_cfactory_stage(next_scene, audio, kFactory0x0202B770, 10u, 0x13u))
        return;

    if (!run_cfactory_stage(next_scene, audio, kFactory0x0202B7C4, 11u, 0x0Fu))
        return;

    if (!run_cfactory_stage(next_scene, audio, kFactory0x0202B818, 12u, 0x1Cu))
        return;

    // Stage: CourseSelectTask (0x0202B86C)
    if (type == static_cast<u32>(sead::TaskClassID::cFactory))
    {
        const CFactoryCheck course_select = check_cfactory_id(next_scene, kFactoryCourseSelect, 13u);
        if (course_select == CFactoryCheck::Mismatch)
        {
            fail_course_select_player_slots(audio, next_scene);
            return;
        }
    }

    change_scene_bgm(audio, next_scene, 0x04u);
}