#include <map/CourseDataParseApply.h>

#include <heap/seadHeap.h>

extern "C" uint8_t vm_ld8(uint32_t ea);

namespace {

void fillAreaBox_(sead::BoundBox2f* p_box, u32 area_ea, f32 delta)
{
    const u16 offset_x = decomp::be16(area_ea + 0u);
    const u16 offset_y = decomp::be16(area_ea + 2u);
    const u16 size_x = decomp::be16(area_ea + 4u);
    const u16 size_y = decomp::be16(area_ea + 6u);
    const u32 min_y_tiles = static_cast<u32>(offset_y) + static_cast<u32>(size_y);

    const sead::Vector2f min(
        f32(offset_x) - delta,
        -f32(min_y_tiles) - delta);

    const sead::Vector2f max(
        min.x + f32(size_x) + delta + delta,
        min.y + f32(size_y) + delta + delta);

    p_box->set(min, max);
}

} // namespace

// Address: 0x02699634
void sub_02699634(CourseDataFile* file, void* entry)
{
    (void)file;

    const u32 entry_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(entry));
    const u16 type = decomp::be16(entry_ea);

    if (type == 0x1A7u)
        decomp::be16(entry_ea) = 0x29Eu;
    else if (type == 0x22Du)
        decomp::be16(entry_ea) = 0x2B1u;
}

// Address: 0x02699E80
bool sub_02699E80(
    const CourseDataFile* file, u8* out_area_id, const sead::Vector2f* point, f32 delta)
{
    const u32 frame_sp = decomp::guest_gpr(1) - 0x20u;
    sead::BoundBox2f* const area_box = reinterpret_cast<sead::BoundBox2f*>(
        static_cast<uintptr_t>(frame_sp + 8u));
    area_box->setUndef();

    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(file);
    u32 cursor_ea =
        decomp::be32(self_ea + 4u + static_cast<u32>(CourseDataFile::cBlock_AreaData) * 4u);
    const u32 point_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(point));
    const f32 point_x = decomp::bef32(point_ea + 0u);
    const f32 point_y = decomp::bef32(point_ea + 4u);

    u32 index = 0;
    u32 entry_count =
        decomp::be32(self_ea + 0x7cu + static_cast<u32>(CourseDataFile::cBlock_AreaData) * 4u);

    while (index < entry_count)
    {
        const void* const entry_ptr =
            reinterpret_cast<const void*>(static_cast<uintptr_t>(cursor_ea));
        decomp::call<void>(0x02699C54u, file, area_box, entry_ptr, delta);
        fillAreaBox_(area_box, cursor_ea, delta);

        const bool outside =
            area_box->getMin().x > point_x
            || point_x > area_box->getMax().x
            || area_box->getMin().y > point_y
            || point_y > area_box->getMax().y;
        if (!outside)
        {
            *out_area_id = vm_ld8(cursor_ea + 0xCu);
            return true;
        }

        ++index;
        entry_count =
            decomp::be32(self_ea + 0x7cu + static_cast<u32>(CourseDataFile::cBlock_AreaData) * 4u);
        cursor_ea += static_cast<u32>(sizeof(AreaData));
    }

    return false;
}

// Address: 0x0269A1B0
CourseData* CourseData::createInstance(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101DB048u;
    constexpr u32 kStaticDisposerEa = 0x101DB04Cu;
    constexpr u32 kSingletonDisposerVtbl = 0x100E6048u;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<CourseData*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0xEF0u, heap, 4u);
    const u32 allocated_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(allocated));

    if (allocated_ea != 0)
    {
        decomp::call<void>(0x02A0A2FCu, allocated);
        decomp::be32(allocated_ea + 0xCu) = kSingletonDisposerVtbl;
    }

    decomp::be32(kStaticDisposerEa) = allocated_ea;

    u32 constructed_ea = allocated_ea;
    if (allocated_ea != 0)
        constructed_ea = static_cast<u32>(
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x0269A144u, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<CourseData*>(static_cast<uintptr_t>(constructed_ea));
}
