#include <game/AreaTask.h>
#include <game/MapActorAreaHookLayout.h>

#include <cstring>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>

extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kCourseFileGetAreaEntry = 0x02699D00u;
constexpr u32 kCourseFileGetMapActor = 0x02699C08u;
constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kOuterVtableEa = 0x100D138Cu;
constexpr u32 kMulti2DVtableEa = 0x100D1360u;
constexpr u32 kAnimLayoutBaseCtor = 0x02672F04u;
constexpr u32 kAnimBufferCtorBatch = 0x02AFA350u;
constexpr u32 kAnimationCtor = 0x025C0B10u;
constexpr u32 kBoundMinEa = 0x100B6868u;
constexpr u32 kBoundMaxEa = 0x100B686Cu;
constexpr u32 kMapActorCoordBiasEa = 0x100B6898u;
constexpr u16 kMapActorTypeAreaHook = 0x1E6u;

inline void g_st32(u32 ea, u32 value) { decomp::be32(ea) = value; }

inline void g_st8(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

f32 map_actor_offset_to_f32(u16 raw)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | static_cast<u32>(raw);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kMapActorCoordBiasEa);
    return static_cast<f32>(biased);
}

}  // namespace

// Address: 0x025C0930
MapActorAreaHookLayout* createMapActorAreaHookLayout(MapActorAreaHookLayout* placement)
{
    MapActorAreaHookLayout* self = placement;
    if (self == nullptr)
        self = reinterpret_cast<MapActorAreaHookLayout*>(decomp::call<void*>(kOperatorNew, 0xEA8u));
    if (self == nullptr)
        return nullptr;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    g_st32(self_ea + 0xEA4u, kOuterVtableEa);

    void* layout_block = self;
    if (layout_block == nullptr)
    {
        layout_block = decomp::call<void*>(kOperatorNew, 0xEA0u);
        if (layout_block == nullptr)
            goto clear_flags;
    }

    {
        const u32 layout_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(layout_block));
        void* const anim_buf = reinterpret_cast<void*>(static_cast<uintptr_t>(layout_ea + 0xE8Cu));
        decomp::call<void>(kAnimLayoutBaseCtor, layout_block, anim_buf, 1);
        g_st32(layout_ea + 0xCu, kMulti2DVtableEa);
        decomp::call<void>(kAnimBufferCtorBatch, anim_buf, 1u, 0x14u,
                            reinterpret_cast<void*>(static_cast<uintptr_t>(kAnimationCtor)));
    }

clear_flags:
    g_st8(self_ea + 0xEA1u, 0u);
    g_st8(self_ea + 0xEA0u, 0u);
    return self;
}

// Address: 0x024B6320
const MapActorData* findMapActorAreaHook_1E6ForCurrentArea()
{
    const uintptr_t info_ea =
        static_cast<uintptr_t>(decomp::be32(kCourseInfoInstanceEa));
    const s32 file_index =
        static_cast<s32>(*reinterpret_cast<const u8*>(info_ea + 0x12u));
    const u8 area_id = *reinterpret_cast<const u8*>(info_ea + 0x14u);

    CourseData* const course_data = reinterpret_cast<CourseData*>(
        static_cast<uintptr_t>(decomp::be32(kCourseDataInstanceEa)));
    CourseDataFile* const file =
        decomp::call<CourseDataFile*>(kCourseDataGetFile, course_data, file_index);
    if (file == nullptr)
        return nullptr;

    const MapActorData* cursor = nullptr;
    for (;;)
    {
        cursor = decomp::call<const MapActorData*>(
            kCourseFileGetMapActor, file, kMapActorTypeAreaHook, cursor);
        if (cursor == nullptr)
            return nullptr;

        const u32 actor_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(cursor));
        const u32 param0 = decomp::be32(actor_ea + 8u);
        if (((param0 >> 28) & 0xFu) == static_cast<u32>(area_id))
            return cursor;
    }
}

// Address: 0x024B5B84
void AreaTask::setupMapActorAreaHook_1E6()
{
    const uintptr_t self = reinterpret_cast<uintptr_t>(this);

    const uintptr_t info_ea =
        static_cast<uintptr_t>(decomp::be32(kCourseInfoInstanceEa));
    const s32 file_index =
        static_cast<s32>(*reinterpret_cast<const u8*>(info_ea + 0x12u));
    const u8 area_id = *reinterpret_cast<const u8*>(info_ea + 0x14u);

    CourseData* const course_data = reinterpret_cast<CourseData*>(
        static_cast<uintptr_t>(decomp::be32(kCourseDataInstanceEa)));
    CourseDataFile* const file =
        decomp::call<CourseDataFile*>(kCourseDataGetFile, course_data, file_index);
    if (file == nullptr)
        return;

    const u32 stack_base = decomp::guest_gpr(1);
    const u32 box_base = stack_base + 0x10u;

    decomp::bef32(box_base + 0xCu) = decomp::bef32(kBoundMaxEa);
    decomp::bef32(box_base + 0x8u) = decomp::bef32(kBoundMaxEa);
    decomp::bef32(box_base) = decomp::bef32(kBoundMinEa);
    decomp::bef32(box_base + 4u) = decomp::bef32(kBoundMinEa);

    decomp::call<const void*>(kCourseFileGetAreaEntry, file, area_id, box_base);

    const MapActorData* cursor = nullptr;
    for (;;)
    {
        cursor = decomp::call<const MapActorData*>(
            kCourseFileGetMapActor, file, kMapActorTypeAreaHook, cursor);
        if (cursor == nullptr)
            break;

        const u32 actor_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(cursor));
        const f32 actor_x = map_actor_offset_to_f32(decomp::be16(actor_ea + 2u));
        f32 actor_y = map_actor_offset_to_f32(decomp::be16(actor_ea + 4u));
        actor_y = -actor_y;

        const f32 min_x = decomp::bef32(box_base);
        const f32 max_x = decomp::bef32(box_base + 0x8u);
        const f32 min_y = decomp::bef32(box_base + 4u);
        const f32 max_y = decomp::bef32(box_base + 0xCu);

        if (min_x > actor_x)
            continue;
        if (actor_x > max_x)
            continue;
        if (min_y > actor_y)
            continue;
        if (actor_y > max_y)
            continue;

        const u32 packed_flags = decomp::be32(actor_ea + 8u);
        if ((packed_flags & 0xFu) != 1u)
            break;

        MapActorAreaHookLayout* const handler = createMapActorAreaHookLayout(nullptr);
        g_st32(static_cast<u32>(self + 0xBD8u),
               static_cast<u32>(reinterpret_cast<uintptr_t>(handler)));
        break;
    }
}