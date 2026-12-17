#include <map/CourseData.h>

extern "C" uint8_t vm_ld8(uint32_t ea);
extern "C" void vm_st8(uint32_t ea, uint8_t v);

namespace {

constexpr uintptr_t kSaveApplyFlagPtr = 0x101E7D9Cu;

inline u32 guest_u32(uintptr_t ea)
{
    return decomp::be32(ea);
}

constexpr uintptr_t kBlockEntrySizeTable = 0x100E5FD0u;
constexpr u32 kResMgrInstanceEa = 0x101E7D94u;
constexpr u32 kFormatCourseBinPath = 0x100E600Cu;
constexpr u32 kEmptySafeStringEa = 0x100E5FB8u;
constexpr u32 kFixedSafeStringFormat = 0x02A0F1E4u;
constexpr u32 kGetFileFromCourseArchiveRes = 0x029D33ECu;

inline u32 blockEntrySize_(u32 index)
{
    return guest_u32(kBlockEntrySizeTable + index * 4);
}

void writeBlockSlot_(uintptr_t self_ea, u32 index, const void* ptr, u32 size, u32 entry_num)
{
    decomp::be32(self_ea + 4 + index * 4) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
    decomp::be32(self_ea + 0x40 + index * 4) = size;
    decomp::be32(self_ea + 0x7c + index * 4) = entry_num;
}

void stwuZeroWalk_(uintptr_t base_ea, u32 steps)
{
    u32 ea = static_cast<u32>(base_ea);
    for (u32 i = 0; i < steps; i++)
    {
        ea += 4;
        decomp::be32(ea) = 0;
    }
}

void clearMapActorTables_(uintptr_t self_ea)
{
    stwuZeroWalk_(self_ea + 0xb4, 64);
    stwuZeroWalk_(self_ea + 0x1b4, 64);
    stwuZeroWalk_(self_ea + 0x2b4, 64);
}

void initGuestCoursePathString_(u32 frame_sp)
{
    const u32 str_obj = frame_sp + 8u;
    const u32 str_buf = frame_sp + 0x14u;

    decomp::be32(str_obj + 0u) = str_buf;
    decomp::be32(str_obj + 4u) = kEmptySafeStringEa;
    decomp::be32(str_obj + 8u) = 0x28u;
    vm_st8(str_buf, 0u);
    vm_st8(frame_sp + 0x3bu, 0u);
}

} // namespace

// Address: 0x02699AD4
void CourseDataFile::loadCourseBin(s32 index)
{
    const u32 entry_sp = decomp::guest_gpr(1);
    const u32 frame_sp = entry_sp - 0x48u;
    initGuestCoursePathString_(frame_sp);

    const void* const str_obj = reinterpret_cast<const void*>(
        static_cast<uintptr_t>(frame_sp + 8u));
    decomp::call<void>(
        kFixedSafeStringFormat,
        const_cast<void*>(str_obj),
        reinterpret_cast<const void*>(static_cast<uintptr_t>(kFormatCourseBinPath)),
        index + 1);

    void* const res_mgr = reinterpret_cast<void*>(
        static_cast<uintptr_t>(decomp::be32(kResMgrInstanceEa)));
    void* image = decomp::call<void*>(
        kGetFileFromCourseArchiveRes,
        res_mgr,
        const_cast<void*>(str_obj),
        static_cast<u32*>(nullptr));

    if (image != nullptr)
    {
        decomp::be32(reinterpret_cast<uintptr_t>(this)) = static_cast<u32>(index);
        decomp::call<void>(0x0269972Cu, this, image);
    }
}

// Address: 0x0269A244
void CourseData::loadRecordCourseFiles()
{
    const u32 file_base =
        static_cast<u32>(reinterpret_cast<uintptr_t>(this)) + 0x10u;

    for (s32 index = 0; index < 4; index++)
    {
        void* const file =
            reinterpret_cast<void*>(
                static_cast<uintptr_t>(file_base + static_cast<u32>(index) * 0x3B8u));
        decomp::call<void>(0x02699AD4u, file, index);
    }
}

#if 0 // not a decomp slot until verified
// Address: 0x0269A2B4
void formatCoursePackName(u32 world, u32 course, GuestCoursePathQuery* query)
{
    /* Sketch:
     * if (world >= 50)
     *     return;
     * // query is FixedSafeString-like, already set up by the caller:
     * //   +0 buffer_ea (8-byte scratch for "WW-CC"), +4 format object EA
     * //   (prepare uses 0x100B7104), +8 capacity (prepare uses 8).
     * // Tail-call FixedSafeString format helper 0x02A0F1E4:
     * //   this = query, fmt = 0x100E6040 ("%d-%d"), a = world+1, b = course+1.
     * // Buffer then holds the pack name (e.g. "1-1").
     * // Caller builds Cafe SafeString { cstr = buffer_ea, vtable = 0x100B703C }
     * // and guest_calls ResMgr::loadCourseResPack(res_mgr, &name, heap).
     * // Cafe SafeString is not Itanium: cstr at +0, vtable at +4
     * // (vtable +0x14 = assureTermination nop 0x024C1018).
     */
}
#endif

// Address: 0x0269972C
void CourseDataFile::parse(const void* image)
{
    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const u32 image_ea =
        image != nullptr
            ? static_cast<u32>(reinterpret_cast<uintptr_t>(image))
            : 0u;

    if (image == nullptr)
    {
        for (u32 i = 0; i < cBlock_Num; i++)
            writeBlockSlot_(self_ea, i, nullptr, 0, 0);
    }
    else
    {
        u32 pair_offset = 0;

        for (u32 i = 0; i < cBlock_Num; i++)
        {
            const uintptr_t pair_ea = image_ea + pair_offset;
            const u32 content_size_raw = guest_u32(pair_ea + 4);
            u32 content_size_adj = content_size_raw;
            const u32 entry_size = blockEntrySize_(i);

            if (i == cBlock_MapActor && content_size_adj > 4)
                content_size_adj -= 4;

            const bool divisible =
                entry_size != 0
                && content_size_adj >= entry_size
                && (content_size_adj % entry_size) == 0
                && (content_size_adj / entry_size) != 0;

            if (!divisible)
            {
                writeBlockSlot_(
                    self_ea,
                    i,
                    reinterpret_cast<const void*>(static_cast<uintptr_t>(pair_offset)),
                    pair_offset,
                    pair_offset);
            }
            else
            {
                const u32 content_offset = guest_u32(pair_ea);
                writeBlockSlot_(
                    self_ea,
                    i,
                    reinterpret_cast<const void*>(image_ea + content_offset),
                    content_size_raw,
                    content_size_raw / entry_size);
            }

            pair_offset += 8;
        }
    }

    clearMapActorTables_(self_ea);

    const u32 map_actor_entry_num =
        guest_u32(self_ea + 0x7c + cBlock_MapActor * 4);
    if (map_actor_entry_num != 0)
    {
        const u32 actor_base =
            guest_u32(self_ea + 4 + cBlock_MapActor * 4);

        for (u32 i = 0; i < map_actor_entry_num; i++)
        {
            const u8 area = vm_ld8(actor_base + i * sizeof(MapActorData) + 0x10);
            const u32 count_ea =
                self_ea + 0x1b8 + (area < 0x40 ? area : 0) * 4;
            decomp::be32(count_ea) = guest_u32(count_ea) + 1;
        }

        u32 cursor_ea = actor_base;
        u32 cumulative = 0;

        for (s32 slot = 0; slot < 64; slot++)
        {
            decomp::be32(self_ea + 0xb8 + static_cast<u32>(slot) * 4) = cursor_ea;
            const u32 count =
                guest_u32(self_ea + 0x1b8 + static_cast<u32>(slot) * 4);
            cursor_ea += count * static_cast<u32>(sizeof(MapActorData));
            decomp::be32(self_ea + 0x2b8 + static_cast<u32>(slot) * 4) =
                cumulative;
            cumulative += count;
        }
    }

    const u32 r4_for_calls = static_cast<u32>(self_ea + 0x2b4);

    const u32 apply_obj_ea =
        static_cast<u32>(guest_u32(kSaveApplyFlagPtr));
    if (vm_ld8(apply_obj_ea + 0x11) != 0)
    {
        decomp::set_guest_gpr(
            3, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(this)));
        decomp::set_guest_gpr(4, r4_for_calls);
        decomp::call<void>(0x02699660u);
        decomp::call<void>(0x026996DCu);
    }
}

// Address: 0x02699BD8
const NextGoto* CourseDataFile::getNextGoto(u8 id) const
{
    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const u32 count =
        guest_u32(self_ea + 0x7cu + static_cast<u32>(cBlock_NextGoto) * 4u);
    u32 cursor_ea =
        guest_u32(self_ea + 4u + static_cast<u32>(cBlock_NextGoto) * 4u);
    const u32 sought = static_cast<u32>(id);

    if (static_cast<s32>(count) <= 0)
        return nullptr;

    for (u32 remaining = count; remaining != 0; --remaining)
    {
        if (static_cast<u32>(vm_ld8(cursor_ea + 8u)) == sought)
            return reinterpret_cast<const NextGoto*>(static_cast<uintptr_t>(cursor_ea));
        cursor_ea += static_cast<u32>(sizeof(NextGoto));
    }

    return nullptr;
}

// Address: 0x02699C08
const MapActorData* CourseDataFile::getMapActor(u16 type, const MapActorData* start) const
{
    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const u32 count =
        guest_u32(self_ea + 0x7cu + static_cast<u32>(cBlock_MapActor) * 4u);
    if (count == 0)
        return nullptr;

    const u32 base_ea =
        guest_u32(self_ea + 4u + static_cast<u32>(cBlock_MapActor) * 4u);
    const u32 end_ea =
        base_ea + count * static_cast<u32>(sizeof(MapActorData));

    u32 cursor_ea = (start != nullptr)
        ? static_cast<u32>(reinterpret_cast<uintptr_t>(start) + sizeof(MapActorData))
        : base_ea;

    while (cursor_ea < end_ea)
    {
        if (decomp::be16(cursor_ea) == type)
            return reinterpret_cast<const MapActorData*>(static_cast<uintptr_t>(cursor_ea));
        cursor_ea += static_cast<u32>(sizeof(MapActorData));
    }

    return nullptr;
}

// Address: 0x0269A020
const Location* CourseDataFile::getLocation(sead::BoundBox2f* box, u8 id) const
{
    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const u32 count =
        guest_u32(self_ea + 0x7cu + static_cast<u32>(cBlock_Location) * 4u);
    u32 cursor_ea =
        guest_u32(self_ea + 4u + static_cast<u32>(cBlock_Location) * 4u);
    const u32 sought = static_cast<u32>(id);

    for (u32 index = 0; index < count; ++index)
    {
        if (static_cast<u32>(vm_ld8(cursor_ea + 8u)) == sought)
        {
            if (box != nullptr)
            {
                const f32 delta = decomp::bef32(0x100E6030u);
                decomp::call<void>(
                    0x02699F70u, this, box,
                    reinterpret_cast<const void*>(static_cast<uintptr_t>(cursor_ea)),
                    delta);
            }
            return reinterpret_cast<const Location*>(static_cast<uintptr_t>(cursor_ea));
        }
        cursor_ea += static_cast<u32>(sizeof(Location));
    }

    return nullptr;
}

// Address: 0x0269A0A8
const RailInfo* CourseDataFile::getRailInfo(u8 id) const
{
    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const u32 block_ea =
        guest_u32(self_ea + 4u + static_cast<u32>(cBlock_RailInfo) * 4u);
    if (block_ea == 0)
        return nullptr;

    const u32 count =
        guest_u32(self_ea + 0x7cu + static_cast<u32>(cBlock_RailInfo) * 4u);
    u32 cursor_ea = block_ea;
    const u32 sought = static_cast<u32>(id);

    for (u32 index = 0; index < count; ++index)
    {
        if (static_cast<u32>(vm_ld8(cursor_ea)) == sought)
            return reinterpret_cast<const RailInfo*>(static_cast<uintptr_t>(cursor_ea));
        cursor_ea += static_cast<u32>(sizeof(RailInfo));
    }

    return nullptr;
}

// Address: 0x0269A0F4
const RailPoint* CourseDataFile::getRailPoint(u8 rail_id) const
{
    const RailInfo* rail_info = getRailInfo(rail_id);
    if (rail_info == nullptr)
        return nullptr;

    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const u32 start_index = static_cast<u32>(
        decomp::be16(reinterpret_cast<uintptr_t>(rail_info) + 2u));
    const u32 block_ea =
        guest_u32(self_ea + 4u + static_cast<u32>(cBlock_RailPoint) * 4u);
    const u32 point_ea =
        block_ea + start_index * static_cast<u32>(sizeof(RailPoint));
    return reinterpret_cast<const RailPoint*>(static_cast<uintptr_t>(point_ea));
}

const DistantViewData* CourseDataFile::getBg2Data(u16 id) const
{
    const DistantViewData* dv_data = static_cast<const DistantViewData*>(mBlock[cBlock_DistantViewData]);
    s32 dv_data_num = mBlockEntryNum[cBlock_DistantViewData];

    for (s32 i = 0; i < dv_data_num; i++)
        if (dv_data[i].id == id)
            return &(dv_data[i]);

    return nullptr;
}

// Address: 0x02699D00
const AreaData* CourseDataFile::getAreaData(u8 id, sead::BoundBox2f* box) const
{
    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const u32 count =
        guest_u32(self_ea + 0x7cu + static_cast<u32>(cBlock_AreaData) * 4u);
    u32 cursor_ea =
        guest_u32(self_ea + 4u + static_cast<u32>(cBlock_AreaData) * 4u);
    const u32 sought = static_cast<u32>(id);
    const f32 delta = decomp::bef32(0x100E6030u);

    for (u32 index = 0; index < count; ++index)
    {
        if (static_cast<u32>(vm_ld8(cursor_ea + 0xCu)) == sought)
        {
            if (box != nullptr)
            {
                decomp::call<void>(
                    0x02699C54u, this, box,
                    reinterpret_cast<const void*>(static_cast<uintptr_t>(cursor_ea)),
                    delta);
            }
            return reinterpret_cast<const AreaData*>(static_cast<uintptr_t>(cursor_ea));
        }
        cursor_ea += static_cast<u32>(sizeof(AreaData));
    }

    return nullptr;
}

// Address: 0x02699C54
void CourseDataFile::getAreaBox_(sead::BoundBox2f* p_box, const AreaData& area_data, f32 delta) const
{
    const u32 area_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&area_data));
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

// Address: 0x02699D88
bool CourseDataFile::findAreaIdForOverlappingBox_(
    u8* out_area_id, const sead::BoundBox2f* probe, f32 delta) const
{
    const u32 frame_sp = decomp::guest_gpr(1) - 0x20u;
    sead::BoundBox2f* const area_box = reinterpret_cast<sead::BoundBox2f*>(
        static_cast<uintptr_t>(frame_sp + 8u));

    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const u32 entry_count =
        guest_u32(self_ea + 0x7cu + static_cast<u32>(cBlock_AreaData) * 4u);
    u32 cursor_ea =
        guest_u32(self_ea + 4u + static_cast<u32>(cBlock_AreaData) * 4u);

    for (u32 index = 0; index < entry_count; ++index)
    {
        const void* const entry_ptr =
            reinterpret_cast<const void*>(static_cast<uintptr_t>(cursor_ea));
        decomp::call<void>(
            0x02699C54u,
            reinterpret_cast<const CourseDataFile*>(static_cast<uintptr_t>(decomp::guest_gpr(3))),
            area_box,
            entry_ptr,
            delta);
        getAreaBox_(
            area_box,
            *reinterpret_cast<const AreaData*>(entry_ptr),
            delta);

        const bool separated =
            area_box->getMin().x > probe->getMax().x
            || probe->getMin().x > area_box->getMax().x
            || area_box->getMin().y > probe->getMax().y
            || probe->getMin().y > area_box->getMax().y;
        if (!separated)
        {
            *out_area_id = static_cast<u8>(vm_ld8(cursor_ea + 0xCu));
            return true;
        }

        cursor_ea += static_cast<u32>(sizeof(AreaData));
    }

    return false;
}

CourseData* CourseData::sInstance = nullptr;

/* NSMBU glue (tools/verify/autoglue.py)
# Opt-in so nested bl targets record as decomp::call in the harness log.
*/

CourseDataFile* CourseData::getFile(s32 index)
{
    CourseDataFile* p_cd_file = &(mFile[index]);
    if (!p_cd_file->getBlock(CourseDataFile::cBlock_AreaData))
        return nullptr;

    return p_cd_file;
}
