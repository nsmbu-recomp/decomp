#include <scene/Scene.h>

#include <game_info/CourseInfo.h>

namespace {

constexpr uintptr_t kCourseInfoInstanceEa = 0x101D18ECu;
constexpr uintptr_t kFieldGameInstanceEa = 0x101D1604u;
constexpr uintptr_t kCourseTaskClassId = 0x0202B4C8u;

inline CourseInfo* course_info_instance()
{
    return reinterpret_cast<CourseInfo*>(
        static_cast<uintptr_t>(static_cast<u32>(decomp::be32(kCourseInfoInstanceEa))));
}

inline u8 guest_ld8(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

}  // namespace

// Address: 0x02994164
bool Scene::setNextScene(sead::TaskBase* p_src_task, const sead::TaskClassID* next_scene, u32 fader_info,
                         u32 snd_param_unused)
{
    const u32 self = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    if (!decomp::call<bool>(0x0299477Cu, this, p_src_task, next_scene, fader_info))
    {
        decomp::arg_u32(0, self);
        return false;
    }
    decomp::call<void>(0x02029B9Cu, next_scene, snd_param_unused);
    decomp::arg_u32(0, self);
    return true;
}

// Address: 0x029941D0
bool Scene::setCourse_Story(sead::TaskBase* p_src_task, s32 world_no, s32 course_no)
{
    CourseInfo* const course_info = course_info_instance();
    course_info->setNextWorldNo(static_cast<u8>(world_no));
    course_info->setNextCourseNo(static_cast<u8>(course_no));

    const u32 sp = decomp::guest_gpr(1);
    decomp::be32(static_cast<uintptr_t>(sp + 8u)) = 2u;
    decomp::be32(static_cast<uintptr_t>(sp + 12u)) = static_cast<u32>(kCourseTaskClassId);

    if (!setNextScene(p_src_task, reinterpret_cast<const sead::TaskClassID*>(static_cast<uintptr_t>(sp + 8u)), 0u,
                      0u))
        return false;

    const u32 field_game_ea = static_cast<u32>(decomp::be32(kFieldGameInstanceEa));
    const u32 game_data_ea = field_game_ea + 0x10u;
    const s32 checkpoint_index = decomp::call<s32>(0x024BADCCu, reinterpret_cast<void*>(static_cast<uintptr_t>(game_data_ea)),
                                                   world_no, course_no);

    if (checkpoint_index != -1)
    {
        course_info->setNextFileNo(guest_ld8(game_data_ea + 6u));
        decomp::call<void>(0x024D2984u, course_info, guest_ld8(game_data_ea + 7u));
        decomp::call<void>(0x024D299Cu, course_info, 2u);
    }
    else
    {
        course_info->setNextFileNo(0u);
        decomp::call<void>(0x024D2984u, course_info, static_cast<u8>(0xFFu));
        decomp::call<void>(0x024D299Cu, course_info, 1u);
    }

    return true;
}

// Stubs so tools/verify can link Scene.cpp alone. Drop these when Scene.cpp leaves drop.txt.
// Address: 0x024D293C
void CourseInfo::setNextWorldNo(u8 worldNo)
{
    decomp::call<void>(0x024D293Cu, this, worldNo);
}

// Address: 0x024D2954
void CourseInfo::setNextCourseNo(u8 courseNo)
{
    decomp::call<void>(0x024D2954u, this, courseNo);
}

// Address: 0x024D296C
void CourseInfo::setNextFileNo(u8 fileNo)
{
    decomp::call<void>(0x024D296Cu, this, fileNo);
}