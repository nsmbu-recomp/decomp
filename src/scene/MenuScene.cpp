#include <scene/MenuScene.h>

#include <game/SubjectMgr.h>
#include <game_info/CourseInfo.h>
#include <scene/Scene.h>
#include <state/StateMethod.h>

namespace {

// Native callers build sead::TaskClassID with word 2 and the factory address on the stack.
void request_scene(sead::TaskBase* src_task, u32 factory)
{
    sead::TaskClassID next_scene{};
    decomp::be32(&next_scene) = 2;
    decomp::be32(reinterpret_cast<u8*>(&next_scene) + 4) = factory;
    Scene::instance()->setNextScene(src_task, next_scene, 0, 0);
}

} // namespace

// Address: 0x0297EC3C
void MenuScene::confirmFile()
{
    u8* self = reinterpret_cast<u8*>(this);

    if (self[0xDB1] == 0)
        return;

    SubjectMgr* subject_mgr = SubjectMgr::instance();

    if (self[0xDB2] != 0)
    {
        const u8 file_no = reinterpret_cast<u8*>(subject_mgr)[0x1E7E];
        decomp::call<s32>(0x024CE594u, subject_mgr, file_no);
        decomp::call<void>(0x0297EAACu);
        CourseInfo::instance()->setNextSceneEnterType(1);
        request_scene(this, 0x0202B4C8u);
    }
    else
    {
        decomp::call<void>(0x024CD904u, subject_mgr);
        CourseInfo::instance()->setNextSceneEnterType(1);
        request_scene(this, 0x024C11F4u);
    }

    self[0x1CAD] = 1;
    reinterpret_cast<StateMethod*>(self + 0x1DC)
        ->changeStateMethod(*reinterpret_cast<const StateID*>(0x1022C1D0u));
}