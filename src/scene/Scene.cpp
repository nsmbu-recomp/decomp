#include <scene/Scene.h>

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