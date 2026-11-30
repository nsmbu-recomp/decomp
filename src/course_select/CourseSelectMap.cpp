#include <course_select/CourseSelectMap.h>

#include <course_select/CourseSelectMgr.h>
#include <system/MainGame.h>

#include <decomp_guest.h>

namespace {

struct MainGamePathSel
{
    s32 world;
    s32 section;
    s32 node;
};

u32 word(const void* self, u32 offset)
{
    return static_cast<u32>(decomp::be32(reinterpret_cast<const u8*>(self) + offset));
}

s32 sword(const void* self, u32 offset)
{
    return static_cast<s32>(word(self, offset));
}

void store_word(void* self, u32 offset, u32 value)
{
    decomp::be32(reinterpret_cast<u8*>(self) + offset) = value;
}

bool try_spawn_camera_at_point(CourseSelectMap* self, void* path, s32 path_index, s32 point_index,
                               const MainGamePathSel& sel)
{
    void* entry = decomp::call<void*>(0x021D244Cu, path, path_index, point_index);

    const s32 check_a = decomp::call<s32>(0x021DEC40u, self, &sel, entry);
    const s32 check_b = decomp::call<s32>(0x021DEE28u, self, &sel, entry);
    if ((check_a | check_b) == 0)
        return false;

    alignas(4) u8 name_buf[0x10] = {};
    name_buf[0] = 0;
    name_buf[4] = 0;

    decomp::call<void>(0x021EF320u, entry, name_buf, 0);

    using FormatVfn = void (*)(void*);
    const auto format_vfn =
        reinterpret_cast<FormatVfn>(decomp::fn_addr(0x10044F38u + 0x14u));
    format_vfn(name_buf);

    u32 spawn_stack[4];
    spawn_stack[0] = static_cast<u32>(decomp::be32(name_buf));
    spawn_stack[1] = 0x10044E28u;
    spawn_stack[2] = 0;
    spawn_stack[3] = 0;

    void* actor = decomp::call<void*>(0x02242DB4u, sel.world, sel.section, spawn_stack);
    if (actor == nullptr)
        return false;

    const s32 flag =
        decomp::call<s32>(0x021D2B54u, path, word(actor, 0x5Cu), 1u);
    reinterpret_cast<u8*>(self)[0x15Du] = static_cast<u8>(flag == 0 ? 1 : 0);
    return true;
}

void finish(CourseSelectMap* self, void* param)
{
    if (decomp::call<s32>(0x022446B8u, self) != 0)
        return;

    if (param != nullptr)
        decomp::call<void>(0x021DFB20u, self);
}

}  // namespace

// Address: 0x021E0288
void CourseSelectMap::sub_021E0288(void* param, s32 path_index)
{
    u8* self = reinterpret_cast<u8*>(this);

    const u8* main_game = reinterpret_cast<const u8*>(MainGame::instance());
    MainGamePathSel sel;
    sel.world = sword(main_game, 0x1ACu);
    sel.section = sword(main_game, 0x1B0u);
    sel.node = sword(main_game, 0x1B4u);

    void* path =
        decomp::call<void*>(0x021F9FC8u, CourseSelectMgr::instance(), sel.world, sel.section);

    if (sword(self, 0x14Cu) == 0)
    {
        const s32 count = decomp::call<s32>(0x021D24E0u, path, path_index);
        if (count != 0 && sword(self, 0x148u) < count)
        {
            void* descriptor =
                decomp::call<void*>(0x021D24A4u, path, path_index, sword(self, 0x148u));
            if (decomp::call<s32>(0x021DED34u, this, &sel, descriptor) != 0)
            {
                if (sword(self, 0x14Cu) == 0)
                {
                    finish(this, param);
                    return;
                }
            }
        }

        store_word(self, 0x14Cu, 1u);
    }

    const s32 total = decomp::call<s32>(0x021D2488u, path, path_index);

    while (sword(self, 0x144u) < total)
    {
        if (sword(self, 0x14Cu) != 1)
        {
            store_word(self, 0x144u, static_cast<u32>(sword(self, 0x144u) + 1));
            continue;
        }

        const s32 point_index = sword(self, 0x144u);
        if (!try_spawn_camera_at_point(this, path, path_index, point_index, sel))
        {
            store_word(self, 0x144u, static_cast<u32>(point_index + 1));
            continue;
        }

        if (decomp::call<s32>(0x022446B8u, this) != 0)
            return;

        finish(this, param);
        return;
    }

    finish(this, param);
}