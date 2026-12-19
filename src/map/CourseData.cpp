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
constexpr u32 kFormatCoursePackName = 0x100E6040u;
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

// Default-constructs one CourseDataFile slot.
// A null this allocates the 0x3B8 object; a failed allocation returns without constructing.
// Address: 0x026994FC
CourseDataFile::CourseDataFile()
{
    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x3B8u));
        if (obj == 0)
            return;
    }

    decomp::be32(obj) = 0;

    if (static_cast<u32>(obj + 4u) == 0u)
        decomp::call<void*>(0x029F1594u, 0x3Cu);
    if (static_cast<u32>(obj + 0x40u) == 0u)
        decomp::call<void*>(0x029F1594u, 0x3Cu);
    if (static_cast<u32>(obj + 0x7Cu) == 0u)
        decomp::call<void*>(0x029F1594u, 0x3Cu);
    if (static_cast<u32>(obj + 0xB8u) == 0u)
        decomp::call<void*>(0x029F1594u, 0x100u);
    if (static_cast<u32>(obj + 0x1B8u) == 0u)
        decomp::call<void*>(0x029F1594u, 0x100u);
    if (static_cast<u32>(obj + 0x2B8u) == 0u)
        decomp::call<void*>(0x029F1594u, 0x100u);

    stwuZeroWalk_(obj, 15);
    stwuZeroWalk_(obj + 0x3Cu, 15);
    stwuZeroWalk_(obj + 0x78u, 15);
    clearMapActorTables_(obj);
}

// Constructs the CourseData object and default-constructs its four CourseDataFile slots.
// A null this allocates the 0xEF0 object first; a failed allocation returns without constructing.
// Address: 0x0269A144
CourseData::CourseData()
{
    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0xEF0u));
        if (obj == 0)
            return;
    }

    uintptr_t files = obj + 0x10u;
    if (static_cast<u32>(files) == 0u)
    {
        files = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0xEE0u));
        if (files == 0)
            return;
    }

    decomp::call<void>(
        0x02AFA350u,
        reinterpret_cast<void*>(files),
        4u,
        0x3B8u,
        reinterpret_cast<void*>(static_cast<uintptr_t>(0x026994FCu)));
}

// Deleting destructor thunk. A null this returns immediately.
// Frees the object when destroy-flag bit 0 is set. The complete
// destructor is empty because the four CourseDataFile slots have no
// destructors. Nested operator delete stays as decomp::call.
// Address: 0x0269A230
CourseData::~CourseData()
{
    const uintptr_t self = static_cast<uintptr_t>(decomp::guest_gpr(3));
    const u32 destroy_flag = decomp::guest_gpr(4);

    if (self == 0u)
        return;

    if ((destroy_flag & 1u) != 0u)
        decomp::call<void>(0x029F1748u, reinterpret_cast<void*>(self));
}

// Restores the CourseData singleton-disposer vtable. When this is the live
// static disposer, clears that slot, destroys sInstance with flag 2, and
// clears sInstance. Then destroys the IDisposer base and frees the object
// when destroy-flag bit 0 is set. A null this returns immediately.
// Address: 0x0269A304
CourseData::SingletonDisposer_::~SingletonDisposer_()
{
    const uintptr_t self = static_cast<uintptr_t>(decomp::guest_gpr(3));
    const u32 destroy_flag = decomp::guest_gpr(4);

    if (self == 0u)
        return;

    decomp::be32(self + 0xCu) = 0x100E6048u;

    if (self == static_cast<uintptr_t>(decomp::be32(0x101DB04Cu)))
    {
        void* const instance = reinterpret_cast<void*>(
            static_cast<uintptr_t>(decomp::be32(0x101DB048u)));
        decomp::be32(0x101DB04Cu) = 0u;
        decomp::call<void>(0x0269A230u, instance, 2);
        decomp::be32(0x101DB048u) = 0u;
    }

    decomp::call<void>(
        0x02A0A384u,
        reinterpret_cast<void*>(self),
        0);

    if ((destroy_flag & 1u) != 0u)
        decomp::call<void>(0x029F1748u, reinterpret_cast<void*>(self));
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

// Formats world-course into query as "%d-%d" with 1-based indices.
// Returns without formatting when the signed world index is 50 or greater.
// Address: 0x0269A2B4
void formatCoursePackName(u32 world, u32 course, GuestCoursePathQuery* query)
{
    if (static_cast<s32>(world) >= 50)
        return;

    decomp::call<void>(
        kFixedSafeStringFormat,
        query,
        reinterpret_cast<const void*>(static_cast<uintptr_t>(kFormatCoursePackName)),
        world + 1u,
        course + 1u);
}

// Walks MapActorLoadRes entries and calls sub_02699634 on each one.
// Address: 0x02699660
void CourseDataFile::sub_02699660()
{
    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const u32 block_ea = guest_u32(self_ea + 0x24u);
    const s32 entry_num = static_cast<s32>(guest_u32(self_ea + 0x9cu));

    if (block_ea == 0 || entry_num <= 0)
        return;

    u32 cursor_ea = block_ea;
    for (s32 remaining = entry_num; remaining != 0; --remaining)
    {
        decomp::call<void>(
            0x02699634u,
            this,
            reinterpret_cast<void*>(static_cast<uintptr_t>(cursor_ea)));
        cursor_ea += 4u;
    }
}

// Remaps MapActor type 0x1A7 to 0x29E and type 0x22D to 0x2B1 on one entry.
// Address: 0x026996B0
void CourseDataFile::sub_026996B0(MapActorData* actor)
{
    const u32 actor_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(actor));
    const u16 type = decomp::be16(actor_ea);

    if (type == 0x1A7u)
        decomp::be16(actor_ea) = 0x29Eu;
    else if (type == 0x22Du)
        decomp::be16(actor_ea) = 0x2B1u;
}

// Walks MapActor entries and calls sub_026996B0 on each one.
// Returns when the MapActor block is missing or the entry count is not positive.
// Address: 0x026996DC
void CourseDataFile::sub_026996DC()
{
    const uintptr_t self_ea = reinterpret_cast<uintptr_t>(this);
    const s32 entry_num = static_cast<s32>(guest_u32(self_ea + 0x98u));
    const u32 block_ea = guest_u32(self_ea + 0x20u);

    if (entry_num <= 0 || block_ea == 0)
        return;

    u32 cursor_ea = block_ea;
    for (s32 remaining = entry_num; remaining != 0; --remaining)
    {
        decomp::call<void>(
            0x026996B0u,
            this,
            reinterpret_cast<void*>(static_cast<uintptr_t>(cursor_ea)));
        cursor_ea += 0x18u;
    }
}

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

// Address: 0x02699F70
void CourseDataFile::getLocationBox_(
    sead::BoundBox2f* p_box, const Location& location, f32 delta_x, f32 delta_y) const
{
    const u32 location_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&location));
    const u16 offset_x = decomp::be16(location_ea + 0u);
    const u16 offset_y = decomp::be16(location_ea + 2u);
    const u16 size_x = decomp::be16(location_ea + 4u);
    const u16 size_y = decomp::be16(location_ea + 6u);
    const u32 min_y_tiles = static_cast<u32>(offset_y) + static_cast<u32>(size_y);

    const sead::Vector2f min(
        f32(offset_x) - delta_x,
        -f32(min_y_tiles) - delta_y);

    const sead::Vector2f max(
        min.x + f32(size_x) + delta_x + delta_x,
        min.y + f32(size_y) + delta_y + delta_y);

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

// Address: 0x0269A2DC
CourseDataFile* CourseData::getFile(s32 index)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    u32 file_ea = self_ea + 0x10u;
    if (static_cast<u32>(index) < 4u)
        file_ea += static_cast<u32>(index) * 0x3B8u;

    if (guest_u32(file_ea + 0x28u) == 0)
        return nullptr;

    return reinterpret_cast<CourseDataFile*>(static_cast<uintptr_t>(file_ea));
}
