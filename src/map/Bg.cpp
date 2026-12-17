#include <map/Bg.h>
#include <map/BgUnitTableMgr.h>

#include <cstring>

extern "C" uint8_t vm_ld8(uint32_t ea);
extern "C" uint16_t vm_ld16(uint32_t ea);
extern "C" uint32_t vm_ld32(uint32_t ea);
extern "C" void vm_st8(uint32_t ea, uint8_t v);
extern "C" void vm_st16(uint32_t ea, uint16_t v);
extern "C" void vm_st32(uint32_t ea, uint32_t v);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

// Guest pointer loaded at Bg::getUnit (lis 0x101e; lwz -0x5040).
constexpr u32 kBgUnitTableMgrEa = 0x101DAFC0u;
// CourseInfo::sInstance (lis 0x101d; lwz 0x18ec).
constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
// AreaTask::sInstance (lis 0x101d; lwz 0x1598).
constexpr u32 kAreaTaskInstanceEa = 0x101D1598u;
// GHS int-to-double bias subtracted before AreaTask::getLoopPosX (lfd 0x48c0 @ 0x100e).
constexpr u32 kTileGridXFloatBiasEa = 0x100E48C0u;
constexpr u32 kBgGridArchiveLookupCtxEa = 0x00022720u;
constexpr u32 kBgGridArchiveLookupFn = 0x02A0C1FCu;
constexpr u32 kBgGridArchiveFormatEa = 0x100E53CCu;
constexpr u32 kBgGridMetaFormatterObjEa = 0x100E52C4u;
constexpr u32 kBgUnitGridCreateFn = 0x02695844u;
constexpr u32 kResMgrInstanceEa = 0x101E7D94u;
constexpr u32 kBindUnitEmptySafeStringEa = 0x100E530Cu;
constexpr u32 kBindUnitFormatPathPrimary = 0x100E5354u;
constexpr u32 kBindUnitFormatPathSecondary = 0x100E5370u;
constexpr u32 kBindUnitFormatPathTertiary = 0x100E538Cu;
constexpr u32 kBindUnitFormatLayerArchive = 0x100E53B8u;
constexpr u32 kBindUnitFormatLayerMember = 0x100E53A8u;
constexpr u32 kFixedSafeStringFormat = 0x02A0F1E4u;
constexpr u32 kGetFileFromCourseArchiveRes = 0x029D33ECu;
constexpr u32 kGetFileFromArchiveRes = 0x029D3CF4u;
constexpr u32 kMetaEntryForFileLayer = 0x0268E3A0u;
// Terminated u16 remap lookup walked by remapUnitProbe_ (lis 0x100e; addi 0x5478).
constexpr u32 kRemapUnitProbeTableEa = 0x100E5478u;
// Per-unit encoded cell halfwords for Bg::setUnit (lis 0x100e; addi 0x5c10; lhzx unit*2).
constexpr u32 kSetUnitEncodeTableEa = 0x100E5C10u;
// Tile-x low-nibble halfwords for refresh scratch (lis 0x100e; addi 0x5d08; lhzx key*2).
constexpr u32 kRefreshUnitNibbleTableEa = 0x100E5D08u;

u32 ppc_mask(unsigned mb, unsigned me)
{
    const u32 mb32 = 0xFFFFFFFFu >> (mb & 31u);
    const u32 me32 = 0xFFFFFFFFu << (31u - (me & 31u));
    return mb32 & me32;
}

u32 ppc_rlwinm(u32 value, unsigned shift, unsigned mb, unsigned me)
{
    shift &= 31u;
    const u32 rotated = (value << shift) | (value >> (32u - shift));
    return rotated & ppc_mask(mb, me);
}

u16 unitTableHalfwordIndex_(u16 tile_x, u16 tile_y)
{
    const u32 x = static_cast<u32>(tile_x);
    const u32 y = static_cast<u32>(tile_y);
    u32 part_x = ppc_rlwinm(x, 24u, 26u, 31u);
    part_x <<= 4u;
    const u32 y_hi = ppc_rlwinm(y, 24u, 28u, 31u);
    u32 index = ppc_rlwinm(y_hi, 10u, 16u, 21u);
    index += part_x;
    index += ppc_rlwinm(y, 28u, 28u, 31u);
    return static_cast<u16>(index);
}

void initBindUnitArchiveString_(u32 frame_sp)
{
    const u32 str_obj = frame_sp + 8u;
    const u32 str_buf = frame_sp + 0x14u;

    decomp::be32(str_obj + 0u) = str_buf;
    decomp::be32(str_obj + 4u) = kBindUnitEmptySafeStringEa;
    decomp::be32(str_obj + 8u) = 0x40u;
    vm_st8(str_buf, 0u);
    vm_st8(frame_sp + 0x53u, 0u);
}

u32 bind_unit_dual_slot_ea(u32 table_base_ea, u32 file_index, u32 file_region_stride, u32 layer_index, u32 layer_byte_offset)
{
    u32 ea = table_base_ea;
    if (file_index < 4u)
        ea += file_region_stride;
    if (layer_index < 4u)
        ea += layer_byte_offset;
    return ea;
}

u32 query_course_archive_file(void* res_mgr, u32 frame_sp)
{
    void* const str_obj = reinterpret_cast<void*>(static_cast<uintptr_t>(frame_sp + 8u));
    void* const image =
        decomp::call<void*>(kGetFileFromCourseArchiveRes, res_mgr, str_obj, 0u);
    return static_cast<u32>(reinterpret_cast<uintptr_t>(image));
}

void format_bind_path_(u32 frame_sp, u32 format_ea, u32 file_index)
{
    void* const str_obj = reinterpret_cast<void*>(static_cast<uintptr_t>(frame_sp + 8u));
    decomp::call<void>(
        kFixedSafeStringFormat,
        str_obj,
        reinterpret_cast<const void*>(static_cast<uintptr_t>(format_ea)),
        file_index + 1u);
}

void format_bind_path_with_name_(u32 frame_sp, u32 format_ea, u32 name_arg)
{
    void* const str_obj = reinterpret_cast<void*>(static_cast<uintptr_t>(frame_sp + 8u));
    decomp::call<void>(
        kFixedSafeStringFormat,
        str_obj,
        reinterpret_cast<const void*>(static_cast<uintptr_t>(format_ea)),
        name_arg);
}

f32 tile_grid_x_to_loop_input(s16 tile_x)
{
    u64 bits = (static_cast<u64>(0x43300000u) << 32) | (static_cast<u32>(tile_x) ^ 0x80000000u);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kTileGridXFloatBiasEa);
    return static_cast<f32>(biased);
}

u16 loop_pos_to_tile_x(f32 loop_x)
{
    const s32 truncated = static_cast<s32>(loop_x);
    return static_cast<u16>(truncated);
}

u32 bg_check_data_table_offset(u16 key)
{
    const u32 rs = static_cast<u32>(key);
    return (rs << 3u | rs >> 29u) & 0x1FF8u;
}

} // namespace

// Address: 0x0268E16C
void BgUnitTableMgr::clearTables_(u32 param)
{
    const u32 table_base_ea =
        static_cast<u32>(reinterpret_cast<uintptr_t>(this)) + 0x3B0u;

    for (u32 layer = 0; layer < 3u; ++layer)
    {
        u32 file = 0;
        for (u32 remaining = 4; remaining != 0u; --remaining)
        {
            u32 alloc_ptr = decomp::call<u32>(0x29F18DCu, 0x10000u, param, 4u);

            u32 zero_ea = alloc_ptr;
            for (u32 ctr = 0; ctr < 0x8000u; ++ctr)
            {
                vm_st16(zero_ea, 0);
                zero_ea += 2u;
            }

            u32 slot_ea = table_base_ea;
            if (file < 4u)
                slot_ea += file * 12u;
            if (layer < 3u)
                slot_ea += layer * 4u;

            vm_st32(slot_ea, alloc_ptr);

            ++file;
        }
    }
}

// Address: 0x0268E3C8
void BgUnitTableMgr::bindUnitArchives_()
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 frame_sp = decomp::guest_gpr(1) - 0x98u;
    initBindUnitArchiveString_(frame_sp);

    void* const res_mgr =
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kResMgrInstanceEa)));
    void* const str_obj = reinterpret_cast<void*>(static_cast<uintptr_t>(frame_sp + 8u));

    const u32 resident_base_ea = mgr_ea + 0x10u;
    const u32 layer_resident_base_ea = mgr_ea + 0x70u;
    const u32 member_resident_base_ea = mgr_ea + 0xb0u;

    u32 file_stride = 0u;
    u32 file_region_stride = 0u;

    for (u32 file_index = 0; file_index < 4u; ++file_index)
    {
        format_bind_path_(frame_sp, kBindUnitFormatPathPrimary, file_index);

        u32 resident_slot_ea = resident_base_ea;
        if (file_index < 4u)
            resident_slot_ea += file_stride;

        vm_st32(resident_slot_ea + 8u, query_course_archive_file(res_mgr, frame_sp));

        format_bind_path_(frame_sp, kBindUnitFormatPathSecondary, file_index);
        vm_st32(resident_slot_ea, query_course_archive_file(res_mgr, frame_sp));

        format_bind_path_(frame_sp, kBindUnitFormatPathTertiary, file_index);
        vm_st32(resident_slot_ea + 4u, query_course_archive_file(res_mgr, frame_sp));

        u32 layer_byte_offset = 0u;
        for (u32 layer_index = 0; layer_index < 4u; ++layer_index)
        {
            void* const meta_obj = decomp::call<void*>(
                kMetaEntryForFileLayer, this, file_index, layer_index);
            const u32 meta_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(meta_obj));
            const u32 name_ptr = decomp::be32(meta_ea);
            const u8 name_first = vm_ld8(name_ptr);

            if (name_first == 0u)
            {
                const u32 layer_slot_ea = bind_unit_dual_slot_ea(
                    layer_resident_base_ea, file_index, file_region_stride, layer_index, layer_byte_offset);
                const u32 member_slot_ea = bind_unit_dual_slot_ea(
                    member_resident_base_ea, file_index, file_region_stride, layer_index, layer_byte_offset);
                vm_st32(layer_slot_ea, 0u);
                vm_st32(member_slot_ea, 0u);
            }
            else
            {
                decomp::set_guest_gpr(4, static_cast<u32>(name_first));

                const u32 meta_vt = decomp::be32(meta_ea + 4u);
                const u32 prepare_fn = decomp::be32(meta_vt + 0x14u);
                decomp::call<void>(prepare_fn, meta_obj);

                format_bind_path_with_name_(frame_sp, kBindUnitFormatLayerArchive, decomp::be32(meta_ea));

                void* const meta_for_layer = decomp::call<void*>(
                    kMetaEntryForFileLayer, this, file_index, layer_index);

                u32 layer_slot_ea = bind_unit_dual_slot_ea(
                    layer_resident_base_ea, file_index, file_region_stride, layer_index, layer_byte_offset);
                void* const layer_file = decomp::call<void*>(
                    kGetFileFromArchiveRes, res_mgr, meta_for_layer, str_obj, 0u);
                vm_st32(layer_slot_ea, static_cast<u32>(reinterpret_cast<uintptr_t>(layer_file)));

                void* const meta_for_member_prep = decomp::call<void*>(
                    kMetaEntryForFileLayer, this, file_index, layer_index);
                const u32 meta_member_prep_ea =
                    static_cast<u32>(reinterpret_cast<uintptr_t>(meta_for_member_prep));
                decomp::set_guest_gpr(4, file_index);

                const u32 member_vt = decomp::be32(meta_member_prep_ea + 4u);
                const u32 member_prepare_fn = decomp::be32(member_vt + 0x14u);
                decomp::call<void>(member_prepare_fn, meta_for_member_prep);

                format_bind_path_with_name_(
                    frame_sp, kBindUnitFormatLayerMember, decomp::be32(meta_member_prep_ea));

                void* const meta_for_member = decomp::call<void*>(
                    kMetaEntryForFileLayer, this, file_index, layer_index);

                u32 member_slot_ea = bind_unit_dual_slot_ea(
                    member_resident_base_ea, file_index, file_region_stride, layer_index, layer_byte_offset);
                void* const member_file = decomp::call<void*>(
                    kGetFileFromArchiveRes, res_mgr, meta_for_member, str_obj, 0u);
                vm_st32(member_slot_ea, static_cast<u32>(reinterpret_cast<uintptr_t>(member_file)));
            }

            layer_byte_offset += 4u;
        }

        file_stride += 0xcu;
        file_region_stride += 0x10u;
    }
}

// Address: 0x0268E734
void BgUnitTableMgr::buildLayerGrids_(u32 param)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 sp = decomp::guest_gpr(1) - 0x48u;

    u32 file_stride = 0u;
    for (u32 file = 0; file < 4u; ++file)
    {
        u32 layer_byte_offset = 0u;

        for (u32 layer = 0; layer < 3u; ++layer)
        {
            u32 src_slot_ea = mgr_ea + 0x10u;
            u32 grid_slot_ea = mgr_ea + 0x40u;
            if (file < 4u)
            {
                src_slot_ea += file_stride;
                grid_slot_ea += file_stride;
            }
            if (layer < 3u)
            {
                src_slot_ea += layer_byte_offset;
                grid_slot_ea += layer_byte_offset;
            }

            const u32 src_resident = vm_ld32(src_slot_ea);
            if (src_resident == 0u)
            {
                vm_st32(grid_slot_ea, 0u);
            }
            else
            {
                decomp::be32(sp + 8u) = kBgGridArchiveFormatEa;
                decomp::be32(sp + 0xc) = kBgGridMetaFormatterObjEa;

                void* const scratch = reinterpret_cast<void*>(static_cast<uintptr_t>(sp + 8u));
                void* const lookup_ctx =
                    reinterpret_cast<void*>(static_cast<uintptr_t>(kBgGridArchiveLookupCtxEa));

                void* const archive_image = decomp::call<void*>(
                    kBgGridArchiveLookupFn, lookup_ctx, scratch, param, 1u, 0u);

                const u32 grid_ptr = decomp::call<u32>(kBgUnitGridCreateFn, archive_image, file, layer);
                vm_st32(grid_slot_ea, grid_ptr);
            }

            layer_byte_offset += 4u;
        }

        file_stride += 0xcu;
    }
}

// Address: 0x0268E888
s32 BgUnitTableMgr::initialize(u32 param)
{
    decomp::call<void>(0x0268E16Cu, this, param);
    decomp::call<void>(0x0268E224u, this);
    decomp::call<void>(0x0268E3C8u, this);
    decomp::call<void>(0x0268E734u, this, param);
    return 1;
}

// Address: 0x0268E970
void* BgUnitTableMgr::getGrid(u32 file, u8 layer) const
{
    u32 offset = 0x40u;
    if (file < 4u)
        offset += file * 12u;
    if (layer < 3u)
        offset += static_cast<u32>(layer) * 4u;

    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    return reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(mgr_ea + offset)));
}

// Address: 0x0268E9D0
void BgUnitTableMgr::storeFlatUnit_(u32 file, u32 index, u8 layer, u16 value)
{
    u32 slot_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this)) + 0x3B0u;
    if (file < 4u)
        slot_ea += file * 12u;
    if (layer < 3u)
        slot_ea += static_cast<u32>(layer) * 4u;

    const u32 mirror_ea = decomp::be32(slot_ea);
    vm_st16(mirror_ea + index * 2u, value);
}

// Address: 0x02684F74
u16* Bg::getUnit(u16 x, u16 y, u32 file, u8 layer, s32* block_idx)
{
    void* const mgr =
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kBgUnitTableMgrEa)));
    void* const grid = decomp::call<void*>(0x0268E970u, mgr, file, layer);
    if (grid == nullptr)
        return nullptr;
    return decomp::call<u16*>(0x02695900u, grid, x, y, block_idx);
}

// Address: 0x02685000
u16* Bg::getUnitCurrentCdFile(u16 x, u16 y, u8 layer, s32* block_idx)
{
    const u32 course_info_ea = static_cast<u32>(decomp::be32(kCourseInfoInstanceEa));
    const u32 file = static_cast<u32>(vm_ld8(course_info_ea + 0x12u));
    return decomp::call<u16*>(0x02684F74u, x, y, file, layer, block_idx);
}

// Address: 0x026850F0
u64 Bg::getBgCheckData(u16 x, u16 y, u8 layer, bool with_p_sw)
{
    (void)layer;
    (void)with_p_sw;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 table_base = vm_ld32(self_ea + 0x10u);
    const u32 offset = bg_check_data_table_offset(x);
    const u32 entry_ea = table_base + offset;
    u32 word0 = vm_ld32(entry_ea);
    u32 word1 = vm_ld32(entry_ea + 4u);

    if (y != 0u)
    {
        constexpr u32 kStackFrame = 0x10u;
        const u32 scratch_ea = decomp::guest_gpr(1) - kStackFrame + 8u;
        vm_st32(scratch_ea, word0);
        vm_st32(scratch_ea + 4u, word1);
        decomp::call<void>(0x0268EDB8u, scratch_ea);
        word0 = decomp::guest_gpr(3);
        word1 = decomp::guest_gpr(4);
    }

    return (static_cast<u64>(word0) << 32) | static_cast<u64>(word1);
}

// Address: 0x0268ED74
u32 Bg::remapUnitProbe_(u32 cell_value, u32 out_index_ea)
{
    u16 index = 0;
    for (;;)
    {
        index = static_cast<u16>(index + 1u);
        decomp::be16(out_index_ea) = index;

        const u32 table_entry = static_cast<u32>(decomp::be16(
            kRemapUnitProbeTableEa + static_cast<u32>(index) * 2u));
        if (table_entry == cell_value)
            return 1u;
        if (table_entry == 0xFFFFu)
            return 0u;
    }
}

// Address: 0x026953B0
u16 Bg::encodeUnitCode_(u32 unit_index)
{
    return decomp::be16(kSetUnitEncodeTableEa + unit_index * 2u);
}

// Address: 0x02695984
u16 Bg::lookupRefreshUnitNibbleHalfword_(u32 x_nibble_key)
{
    return vm_ld16(kRefreshUnitNibbleTableEa + x_nibble_key * 2u);
}

// Address: 0x02685288
void Bg::fillRefreshUnitCellScratch_(
    u16 x, u16 y, u8 layer, void* out_first, void* out_second, void* out_index)
{
    (void)this;

    const u16 table_index = unitTableHalfwordIndex_(x, y);
    void* const mgr =
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kBgUnitTableMgrEa)));
    const u32 course_info_ea = static_cast<u32>(decomp::be32(kCourseInfoInstanceEa));
    const u32 file = static_cast<u32>(vm_ld8(course_info_ea + 0x12u));

    const u16 grid_halfword = reinterpret_cast<BgUnitTableMgr*>(mgr)->loadFlatUnit_(
        file, static_cast<u32>(table_index), layer);
    vm_st16(static_cast<u32>(reinterpret_cast<uintptr_t>(out_first)), grid_halfword);

    const u32 nibble_key = ppc_rlwinm(static_cast<u32>(x), 28u, 28u, 31u);
    const u16 nibble_halfword = lookupRefreshUnitNibbleHalfword_(nibble_key);
    vm_st16(static_cast<u32>(reinterpret_cast<uintptr_t>(out_second)), nibble_halfword);

    vm_st16(static_cast<u32>(reinterpret_cast<uintptr_t>(out_index)), table_index);
}

// Address: 0x02685310
void Bg::refreshUnitCell_(u16 x, u16 y, u8 layer)
{
    constexpr u32 kFrame = 0x18u;
    const u32 scratch_sp = decomp::guest_gpr(1) - kFrame;
    const u32 out_first_ea = scratch_sp + 8u;
    const u32 out_index_ea = scratch_sp + 0xAu;
    const u32 out_second_ea = scratch_sp + 0xCu;

    decomp::call<void>(
        0x02685288u,
        this,
        x,
        y,
        static_cast<u32>(layer),
        reinterpret_cast<void*>(static_cast<uintptr_t>(out_first_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(out_second_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(out_index_ea)));
    fillRefreshUnitCellScratch_(
        x,
        y,
        layer,
        reinterpret_cast<void*>(static_cast<uintptr_t>(out_first_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(out_second_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(out_index_ea)));

    const u16 combined =
        static_cast<u16>(vm_ld16(out_first_ea) | vm_ld16(out_second_ea));
    vm_st16(out_first_ea, combined);

    auto* const mgr = reinterpret_cast<BgUnitTableMgr*>(
        static_cast<uintptr_t>(decomp::be32(kBgUnitTableMgrEa)));
    const u32 course_info_ea = static_cast<u32>(decomp::be32(kCourseInfoInstanceEa));
    const u32 file = static_cast<u32>(vm_ld8(course_info_ea + 0x12u));
    const u32 table_index = static_cast<u32>(vm_ld16(out_index_ea));

    decomp::call<void>(
        0x0268E9D0u,
        mgr,
        file,
        table_index,
        static_cast<u32>(layer),
        static_cast<u32>(combined));
    mgr->storeFlatUnit_(file, table_index, layer, combined);
}

// Address: 0x02685378
void Bg::setUnit(u16 x, u16 y, u32 file, u8 layer, u16 unit)
{
    const s16 tile_x = static_cast<s16>(x);
    const f32 loop_input = tile_grid_x_to_loop_input(tile_x);

    void* const area_task =
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kAreaTaskInstanceEa)));
    const f32 loop_x = decomp::call<f32>(0x024B8034u, area_task, loop_input);
    const u16 x_loop = loop_pos_to_tile_x(loop_x);

    s32 block_idx = 0;
    u16* cell = decomp::call<u16*>(0x02684F74u, x_loop, y, file, layer, &block_idx);
    if (cell == nullptr)
        return;

    const u32 cell_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(cell));
    constexpr u32 kSetUnitStackFrame = 0x30u;
    const u32 remap_scratch_ea = decomp::guest_gpr(1) - kSetUnitStackFrame + 8u;
    decomp::be16(remap_scratch_ea) = 0;

    const u32 had_remap = decomp::call<u32>(
        0x0268ED74u, static_cast<u32>(decomp::be16(cell_ea)), remap_scratch_ea);
    if (had_remap != 0u)
        decomp::call<void>(0x02685310u, this, x_loop, y, static_cast<u32>(layer));

    const u16 encoded = decomp::call<u16>(0x026953B0u, static_cast<u32>(unit));
    if (encoded != 0xFFFFu)
    {
        decomp::be16(cell_ea) = encoded;
        return;
    }

    if (unit == 0x53u)
    {
        decomp::be16(cell_ea) = 0;
        return;
    }

    if (unit == 0x54u)
        decomp::be16(cell_ea) = static_cast<u16>(decomp::be16(cell_ea) | 0x0400u);
}

// Address: 0x026854A8
void Bg::setUnitCurrentCdFile(u16 x, u16 y, u8 layer, u16 unit)
{
    const u32 course_info_ea = static_cast<u32>(decomp::be32(kCourseInfoInstanceEa));
    const u32 file = static_cast<u32>(vm_ld8(course_info_ea + 0x12u));
    decomp::call<void>(0x02685378u, this, x, y, file, layer, unit);
}