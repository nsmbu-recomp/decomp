#include <scene/Scene.h>

#include <game/FieldGame.h>
#include <game_info/CourseInfo.h>

// Address: 0x02994164
bool Scene::setNextScene(sead::TaskBase* p_src_task, const sead::TaskClassID& next_scene, u32 fader_info, u32 snd_param_unused)
{
    if (!decomp::call<bool>(0x0299477Cu, this, p_src_task, &next_scene, fader_info, snd_param_unused))
        return false;

    decomp::call<void>(0x02029B9Cu, &next_scene, snd_param_unused);
    return true;
}

// Address: 0x029941D0
bool Scene::setCourse_Story(sead::TaskBase* p_src_task, s32 world_no, s32 course_no)
{
    CourseInfo* course_info = CourseInfo::instance();
    course_info->setNextWorldNo(static_cast<u8>(world_no));
    course_info->setNextCourseNo(static_cast<u8>(course_no));

    sead::TaskClassID next_scene{};
    decomp::be32(&next_scene) = 2;
    decomp::be32(reinterpret_cast<u8*>(&next_scene) + 4) = 0x0202B4C8u;

    if (!setNextScene(p_src_task, next_scene, 0, 0))
        return false;

    u8* checkpoint = reinterpret_cast<u8*>(&FieldGame::instance()->getGameData());

    if (decomp::call<s32>(0x024BADCCu, checkpoint, static_cast<u8>(world_no), static_cast<u8>(course_no)) == -1)
    {
        course_info->setNextFileNo(0);
        course_info->setNextNextGotoNo(0xFF);
        course_info->setNextSceneEnterType(1);
    }
    else
    {
        course_info->setNextFileNo(checkpoint[6]);
        course_info->setNextNextGotoNo(checkpoint[7]);
        course_info->setNextSceneEnterType(2);
    }

    return true;
}