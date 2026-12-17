#include <map/BgUnitGrid.h>

#include <map/CourseData.h>

#include <cstring>

extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kGuestArchiveHeapAllocFn = 0x29F18DCu;
constexpr u32 kEncodeUnitCodeFn = 0x026953B0u;

constexpr u32 kFnSetupCreateBuffers = 0x026952A4u;
constexpr u32 kFnAllocBlockUnitBuffer = 0x026953C4u;
constexpr u32 kFnPrepAreaBlockBuffers = 0x02695468u;
constexpr u32 kFnInitParseArchive = 0x02695650u;
constexpr u32 kFnWalkArchiveImage = 0x02695678u;
constexpr u32 kFnParseArchive = 0x026957D0u;
constexpr u32 kFnInitApplyLayerSlots = 0x02697934u;
constexpr u32 kFnWireApplyLayerSlots = 0x02697A48u;
constexpr u32 kFnFinishApplyStreamLight = 0x02697548u;
constexpr u32 kFnFinishApplyStreamHeavy = 0x026977ACu;
constexpr u32 kFnApplyArchiveRecord = 0x02697EDCu;
constexpr u32 kFnApplyArchiveRecordStream = 0x026978ECu;
constexpr u32 kFnApplyArchiveRecordPacked = 0x02697B2Cu;
constexpr u32 kFnClearParseDwordSlots = 0x02695334u;
constexpr u32 kFnClearParseBlockTables = 0x02695374u;

constexpr u32 kBlockFloatBiasEa = 0x100E5CF8u;
constexpr u32 kBlockExtentEa = 0x100E5CF0u;
constexpr u32 kAreaBoundsFloatBiasEa = 0x100E5D00u;

constexpr u32 kBgUnitTableMgrEa = 0x101DAFC0u;

constexpr u32 kGridLayerOff = 0x241Cu;
constexpr u32 kGridSetupFileOff = 0x241Cu;
constexpr u32 kGridSetupLayerOff = 0x2418u;
constexpr u32 kGridParseDwordSlotsOff = 0x2408u;
constexpr u32 kGridParseDwordSlotCount = 4u;
constexpr u32 kGridBlockKeyOff = 0x404u;
constexpr u32 kGridBlockKeyCount = 0x800u;
constexpr u32 kGridBlockRootPtrCount = 0x101u;
constexpr u32 kGridBlockCountOff = 0x2404u;
constexpr u32 kBlockUnitBufferBytes = 0x200u;
constexpr u32 kBlockUnitCellInitCount = 0x100u;
constexpr u32 kBlockUnitDefaultId = 0xAu;

constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kGridRootBytes = 0x2420u;

inline bool addic_addr_is_zero(uintptr_t base, u32 offset)
{
    return static_cast<u32>(base + offset) == 0u;
}

constexpr u32 kWalkStackSize = 0xC30u;
constexpr u32 kWalkApplyCtxBias = 8u;

// Guest apply passes `walk_sp + 8` as the context pointer; field offsets below are from that pointer.
constexpr u32 kApplyOffUnitStream = 0xC00u;
constexpr u32 kApplyOffWalkMode = 0xC06u;
constexpr u32 kApplyOffCursorCol = 0xC0Cu;
constexpr u32 kApplyOffCursorRow = 0xC0Eu;
constexpr u32 kApplyOffBaseCol = 0xC16u;
constexpr u32 kApplyOffBaseRow = 0xC18u;
constexpr u32 kApplyOffMaxCol = 0xC1Au;
constexpr u32 kApplyOffBlockIndex = 0xC0Au;
constexpr u32 kApplyOffCellSubOffset = 0xC1Eu;
constexpr u32 kApplyOffSlotHalf = 0xC12u;
constexpr u32 kApplyOffRecordCount = 0xC1Cu;
constexpr u32 kApplyOffPendingUnit = 0xC10u;
constexpr u32 kApplyOffRemapKey = 0xC22u;

constexpr u32 kApplyStreamRemapHalfTableEa = 0x100E5D26u;

constexpr u32 kApplyStreamRowFillFwdFn = 0x02695BDCu;
constexpr u32 kApplyStreamRowFillRevFn = 0x02695E00u;

constexpr u8 kStreamEnd = 0xFFu;
constexpr u8 kStreamRepeatOpcode = 0xFEu;
constexpr u8 kStreamRowTagOpcode = 4u;

constexpr u32 kApplyLayerSlots = 3u;
constexpr u32 kApplyLayerSlotBytes = 0xCu;

constexpr u32 kGuestMemset9Fn = 0x2AFEDE0u;

constexpr u32 kWalkSpUnitStream = 0xC08u;
constexpr u32 kWalkSpInfoHalf = 0xC0Cu;
constexpr u32 kWalkSpBlockCol = 0xC0Eu;
constexpr u32 kWalkSpBlockRow = 0xC10u;
constexpr u32 kWalkSpSlotHalf = 0xC1Au;
constexpr u32 kWalkSpRecord = 0xC1Cu;
constexpr u32 kWalkSpLayer = 0xC28u;

constexpr u16 kArchiveWalkEnd = 0xFFFFu;
constexpr u16 kArchiveWalkSkip = 0x7FFFu;

u32 rotl32(u32 value, int shift)
{
    shift &= 31;
    return (value << shift) | (value >> (32 - shift));
}

void write_be16(u8* base, u32 offset, u16 value)
{
    decomp::be16(reinterpret_cast<uintptr_t>(base + offset)) = value;
}

void write_be32(u8* base, u32 offset, u32 value)
{
    decomp::be32(reinterpret_cast<uintptr_t>(base + offset)) = value;
}

f64 ghs_s32_to_f64(s32 value)
{
    u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | (static_cast<u32>(value) ^ 0x80000000u);
    f64 converted = 0.0;
    std::memcpy(&converted, &bits, sizeof(converted));
    return converted;
}

f64 tile_units_to_block_coord(s32 tile_units)
{
    return ghs_s32_to_f64(tile_units) - vm_ldf64(kBlockFloatBiasEa);
}

f64 tile_units_to_area_coord(s32 tile_units)
{
    return ghs_s32_to_f64(tile_units) - vm_ldf64(kAreaBoundsFloatBiasEa);
}

bool area_block_bounds_overlap(
    f64 block_min_x,
    f64 block_min_y,
    f64 block_max_x,
    f64 block_max_y,
    f64 area_min_x,
    f64 area_min_y,
    f64 area_max_x,
    f64 area_max_y)
{
    if (block_min_x > area_max_x)
        return false;
    if (area_min_x > block_max_x)
        return false;
    if (block_min_y > area_max_y)
        return false;
    if (area_min_y > block_max_y)
        return false;
    return true;
}

bool area_entry_overlaps_block_(u32 area_entry_ea, f64 block_min_x, f64 block_min_y, f64 block_max_x, f64 block_max_y)
{
    const u16 offset_x = decomp::be16(area_entry_ea + 0u);
    const u16 offset_y = decomp::be16(area_entry_ea + 2u);
    const u16 size_x = decomp::be16(area_entry_ea + 4u);
    const u16 size_y = decomp::be16(area_entry_ea + 6u);

    const s32 tile_min_x = static_cast<s32>(offset_x) >> 4;
    const s32 tile_min_y = static_cast<s32>(offset_y) >> 4;

    const u32 frac_w = static_cast<u32>(size_x & 0xFu);
    const u32 frac_h = static_cast<u32>(size_y & 0xFu);
    const s32 tile_span_x = static_cast<s32>(size_x >> 4) + (frac_w != 0u ? 1 : 0);
    const s32 tile_span_y = static_cast<s32>(size_y >> 4) + (frac_h != 0u ? 1 : 0);

    const f64 area_min_x = tile_units_to_area_coord(tile_min_x);
    const f64 area_min_y = tile_units_to_area_coord(tile_min_y);
    const f64 area_max_x = tile_units_to_area_coord(tile_min_x) + tile_units_to_area_coord(tile_span_x);
    const f64 area_max_y = tile_units_to_area_coord(tile_min_y) + tile_units_to_area_coord(tile_span_y);

    return area_block_bounds_overlap(
        block_min_x, block_min_y, block_max_x, block_max_y,
        area_min_x, area_min_y, area_max_x, area_max_y);
}

u32 applyCtxU32(const void* apply_ctx, u32 offset)
{
    return decomp::be32(reinterpret_cast<uintptr_t>(apply_ctx) + offset);
}

u16 applyCtxU16(const void* apply_ctx, u32 offset)
{
    return decomp::be16(reinterpret_cast<uintptr_t>(apply_ctx) + offset);
}

u8* unitStreamFromApplyCtx(const void* apply_ctx)
{
    const u32 ea = applyCtxU32(apply_ctx, kApplyOffUnitStream);
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(ea));
}

struct ApplyLayerSlot
{
    u32 head;
    u32 stride;
    u32 repeat;
};

void applyArchiveRecordPacked_(void* grid, void* apply_ctx, void* archive_image)
{
    u8 work_raw[kApplyLayerSlots * kApplyLayerSlotBytes]{};
    for (u32 i = 0; i < 9u; ++i)
        work_raw[i] = 0u;

    BgUnitGrid::initApplyLayerSlots_(work_raw, work_raw, apply_ctx);
    BgUnitGrid::wireApplyLayerSlots_(work_raw, apply_ctx);

    const ApplyLayerSlot* slot0 = reinterpret_cast<const ApplyLayerSlot*>(work_raw);
    const u8 lead_opcode = unitStreamFromApplyCtx(apply_ctx)[0];

    if (lead_opcode >= 0x90u)
    {
        if (lead_opcode < 0x91u)
        {
            const u16 count = applyCtxU16(apply_ctx, kApplyOffRecordCount);
            s32 row = static_cast<s32>(count) - 1;
            s32 col = 0;
            while (row >= 0)
            {
                u8 scratch[12]{};
                BgUnitGrid::applyPackedTileWriter90_(grid, apply_ctx, col, row, scratch, archive_image);
                row -= static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 8)));
                col += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 4)));
            }
            return;
        }
        if (lead_opcode == 0x91u)
        {
            const u16 count = applyCtxU16(apply_ctx, kApplyOffRecordCount);
            s32 row = 0;
            s32 col = 0;
            while (row < static_cast<s32>(count))
            {
                u8 scratch[12]{};
                BgUnitGrid::applyPackedTileWriter91_(grid, apply_ctx, col, row, scratch, archive_image);
                row += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 8)));
                col += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 4)));
            }
            return;
        }
        if (lead_opcode < 0x93u)
        {
            const u16 count = applyCtxU16(apply_ctx, kApplyOffRecordCount);
            s32 row = 0;
            s32 col = 0;
            while (row < static_cast<s32>(count))
            {
                u8 scratch[12]{};
                BgUnitGrid::applyPackedTileWriter92_(grid, apply_ctx, col, row, scratch, archive_image);
                row += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 8)));
                col += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 4)));
            }
            return;
        }
        if (lead_opcode == 0x93u)
        {
            const u16 count = applyCtxU16(apply_ctx, kApplyOffRecordCount);
            s32 row = static_cast<s32>(count) - 1;
            s32 col = 0;
            while (row >= 0)
            {
                u8 scratch[12]{};
                BgUnitGrid::applyPackedTileWriter93_(grid, apply_ctx, col, row, scratch, archive_image);
                row -= static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 8)));
                col += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 4)));
            }
            return;
        }
        return;
    }

    if (lead_opcode < 0x80u)
        return;

    if (lead_opcode == 0x80u)
    {
        const u16 count = applyCtxU16(apply_ctx, kApplyOffRecordCount);
        s32 row = static_cast<s32>(count) - 1;
        s32 col = 0;
        while (row >= 0)
        {
            u8 scratch[12]{};
            BgUnitGrid::applyPackedTileWriter80_(grid, apply_ctx, col, row, scratch, archive_image);
            row -= static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 8)));
            col += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 4)));
        }
        return;
    }

    if (lead_opcode < 0x82u)
    {
        const u16 count = applyCtxU16(apply_ctx, kApplyOffRecordCount);
        const u16 slot_half = applyCtxU16(apply_ctx, kApplyOffSlotHalf);
        s32 row = static_cast<s32>(count) - 1;
        s32 col = static_cast<s32>(slot_half) - static_cast<s32>(slot0->stride);
        while (row >= 0)
        {
            u8 scratch[12]{};
            BgUnitGrid::applyPackedTileWriter81_(grid, apply_ctx, col, row, scratch, archive_image);
            row -= static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 8)));
            col += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 4)));
        }
        return;
    }

    if (lead_opcode == 0x82u)
    {
        const u16 count = applyCtxU16(apply_ctx, kApplyOffRecordCount);
        s32 row = 0;
        s32 col = 0;
        while (row < static_cast<s32>(count))
        {
            u8 scratch[12]{};
            BgUnitGrid::applyPackedTileWriter82_(grid, apply_ctx, col, row, scratch, archive_image);
            row += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 8)));
            col += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 4)));
        }
        return;
    }

    if (lead_opcode == 0x83u)
    {
        const u16 count = applyCtxU16(apply_ctx, kApplyOffRecordCount);
        const u16 slot_half = applyCtxU16(apply_ctx, kApplyOffSlotHalf);
        s32 row = 0;
        s32 col = static_cast<s32>(slot_half) - static_cast<s32>(slot0->stride);
        while (row < static_cast<s32>(count))
        {
            u8 scratch[12]{};
            BgUnitGrid::applyPackedTileWriter83_(grid, apply_ctx, col, row, scratch, archive_image);
            row += static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 8)));
            col -= static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(scratch + 4)));
        }
        return;
    }
}

} // namespace

// Address: 0x02695998
void BgUnitGrid::ensureApplyBlockBuffer_(
    void* grid, void* apply_ctx, void* archive_image)
{
    const u16 col = applyCtxU16(apply_ctx, kApplyOffCursorCol);
    const u16 row = applyCtxU16(apply_ctx, kApplyOffCursorRow);

    if (col >= 0x400u || row >= 0x200u)
    {
        write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffBlockIndex, 0xFFFFu);
        return;
    }

    const u32 block_col = static_cast<u32>(col) >> 4u;
    const u32 block_row = static_cast<u32>(row) >> 4u;
    const u32 block_index = (block_row << 6u) + block_col;

    uintptr_t key_slot_ea =
        reinterpret_cast<uintptr_t>(grid) + kGridBlockKeyOff;
    if (block_index < kGridBlockKeyCount)
        key_slot_ea += static_cast<uintptr_t>(block_index) * 4u;

    if (static_cast<s32>(decomp::be32(key_slot_ea)) == -1)
        allocBlockUnitBuffer_(grid, block_index, archive_image);

    key_slot_ea = reinterpret_cast<uintptr_t>(grid) + kGridBlockKeyOff;
    if (block_index < kGridBlockKeyCount)
        key_slot_ea += static_cast<uintptr_t>(block_index) * 4u;

    const u16 alloc_index = static_cast<u16>(decomp::be32(key_slot_ea));
    const u16 sub_cell =
        static_cast<u16>((col & 0xFu) | ((row & 0xFu) << 4u));

    write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffBlockIndex, alloc_index);
    write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffCellSubOffset, sub_cell);
}

// Address: 0x02695A80
void BgUnitGrid::loadPendingUnitHalfword_(
    void* /*grid*/, void* apply_ctx, u32 stream_index)
{
    const uintptr_t apply_ea = reinterpret_cast<uintptr_t>(apply_ctx);
    const u8 remap_key =
        *reinterpret_cast<const u8*>(apply_ea + kApplyOffRemapKey);

    if (remap_key != 0u)
    {
        const uintptr_t table_ea =
            static_cast<uintptr_t>(kApplyStreamRemapHalfTableEa) +
            (static_cast<u32>(remap_key) << 1u);
        write_be16(
            reinterpret_cast<u8*>(apply_ctx),
            kApplyOffPendingUnit,
            decomp::be16(table_ea));
        return;
    }

    u8* const stream = unitStreamFromApplyCtx(apply_ctx);
    const u8 lo = stream[stream_index];
    const u8 hi = stream[stream_index + 1u];
    const u16 unit =
        static_cast<u16>(lo) | (static_cast<u16>(hi) << 8u);
    write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffPendingUnit, unit);
}

// Address: 0x02695B5C
void BgUnitGrid::stampUnitCell_(
    void* grid,
    void* apply_ctx,
    void* archive_image,
    u32 stream_index,
    u32 layered_commit)
{
    loadPendingUnitHalfword_(grid, apply_ctx, stream_index + 1u);

    ensureApplyBlockBuffer_(grid, apply_ctx, archive_image);

    if (applyCtxU16(apply_ctx, kApplyOffBlockIndex) != 0xFFFFu)
    {
        commitApplyUnitHalfword_(grid, apply_ctx, layered_commit);
    }
}

namespace {

s32 streamTripletStepsFrom_(u32 tag_index, u32 stream_end)
{
    return (static_cast<s32>(stream_end) - static_cast<s32>(tag_index)) / 3;
}

void bumpApplyCursorCol(void* apply_ctx)
{
    write_be16(
        reinterpret_cast<u8*>(apply_ctx),
        kApplyOffCursorCol,
        static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorCol) + 1u));
}

void decApplyCursorCol(void* apply_ctx)
{
    write_be16(
        reinterpret_cast<u8*>(apply_ctx),
        kApplyOffCursorCol,
        static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorCol) - 1u));
}

s32 streamTripletStepsToRowTag_(u32 stream_start, u32 tag_index)
{
    return streamTripletStepsFrom_(stream_start, tag_index) + 1;
}

} // namespace

// Address: 0x02695BDC
void BgUnitGrid::stampStreamRowForward_(
    void* grid,
    void* apply_ctx,
    s32 fill_width,
    void* archive_image,
    u32 stream_start_in,
    u32 stream_end)
{
    const u16 saved_col = applyCtxU16(apply_ctx, kApplyOffCursorCol);
    u8* const stream = unitStreamFromApplyCtx(apply_ctx);

    u32 stream_start = stream_start_in;
    u32 tag_index = stream_start_in;
    s32 stamped_count = 0;
    s32 remaining_fill = fill_width;

    if (fill_width > 0)
    {
        while (remaining_fill > 0)
        {
            if (stream[stream_start] != kStreamRowTagOpcode)
                break;

            stampUnitCell_(grid, apply_ctx, archive_image, stream_start, 0u);
            bumpApplyCursorCol(apply_ctx);
            stream_start += 3u;

            if (stream_start >= stream_end)
                goto row_finish;

            remaining_fill -= 1;
            stamped_count += 1;
        }

        if (stream[stream_start] == kStreamRowTagOpcode)
            goto found_row_tag;
    }

    if (stream_start >= stream_end)
        goto row_finish;

    tag_index = stream_start;
    if (stream[tag_index] == kStreamRowTagOpcode)
        goto found_row_tag;

    while (tag_index < stream_end)
    {
        tag_index += 3u;
        if (stream[tag_index] == kStreamRowTagOpcode)
            goto found_row_tag;
        if (tag_index >= stream_end)
            goto scan_past_end;
    }

    goto scan_past_end;

found_row_tag:
    {
        const s32 triplets_after_tag =
            streamTripletStepsFrom_(tag_index, stream_end);
        const s32 fill_budget = fill_width - triplets_after_tag;
        u32 layered_index = stream_start;
        s32 layered_remaining = fill_budget - stamped_count;

        if (stamped_count >= fill_budget)
            goto trailing_plain_stamps;

        stamped_count += layered_remaining;
        while (layered_remaining > 0)
        {
            stampUnitCell_(grid, apply_ctx, archive_image, layered_index, 1u);
            bumpApplyCursorCol(apply_ctx);
            layered_index += 3u;
            if (layered_index >= tag_index)
                layered_index = stream_start;
            layered_remaining -= 1;
        }
    }
    goto trailing_plain_stamps;

scan_past_end:
    {
        s32 layered_remaining = fill_width - stamped_count;
        tag_index = stream_start;

        if (stamped_count >= fill_width)
            goto row_epilogue;

        while (layered_remaining > 0)
        {
            stampUnitCell_(grid, apply_ctx, archive_image, tag_index, 1u);

            const u16 col = applyCtxU16(apply_ctx, kApplyOffCursorCol);
            const u16 next_col = static_cast<u16>(col + 1u);
            tag_index += 3u;
            if (tag_index >= stream_end)
                tag_index = stream_start;

            layered_remaining -= 1;
            if (layered_remaining == 0)
                goto row_epilogue;

            write_be16(
                reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, next_col);
        }
    }
    goto row_epilogue;

trailing_plain_stamps:
    if (stamped_count >= fill_width)
        goto row_epilogue;

    {
        s32 trailing = fill_width - stamped_count;
        u32 plain_index = tag_index;

        while (trailing > 0)
        {
            stampUnitCell_(grid, apply_ctx, archive_image, plain_index, 0u);

            trailing -= 1;
            const u16 next_col =
                static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorCol) + 1u);
            plain_index += 3u;

            if (trailing == 0)
                goto row_epilogue;

            if (next_col == 0u)
                goto row_epilogue;

            write_be16(
                reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, next_col);
        }
    }

row_epilogue:
    write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, saved_col);
    write_be16(
        reinterpret_cast<u8*>(apply_ctx),
        kApplyOffCursorRow,
        static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorRow) + 1u));
row_finish:
    return;
}

// Address: 0x02695E00
void BgUnitGrid::stampStreamRowReverse_(
    void* grid,
    void* apply_ctx,
    s32 fill_width,
    void* archive_image,
    u32 stream_end,
    u32 stream_start)
{
    const u16 saved_col = applyCtxU16(apply_ctx, kApplyOffCursorCol);
    u8* const stream = unitStreamFromApplyCtx(apply_ctx);

    const s32 magnitude = -fill_width;
    u32 stream_index = stream_end - 3u;
    u32 tag_index = stream_index;
    s32 stamped_count = 0;
    s32 remaining_fill = magnitude;

    write_be16(
        reinterpret_cast<u8*>(apply_ctx),
        kApplyOffCursorCol,
        static_cast<u16>(
            saved_col + static_cast<u32>(magnitude) - 1u));

    if (magnitude > 0)
    {
        while (remaining_fill > 0)
        {
            if (stream[stream_index] != kStreamRowTagOpcode)
                break;

            stampUnitCell_(grid, apply_ctx, archive_image, stream_index, 0u);
            decApplyCursorCol(apply_ctx);
            stream_index -= 3u;

            if (stream_index < stream_start)
                goto row_epilogue;

            remaining_fill -= 1;
            stamped_count += 1;
        }

        if (stream[stream_index] == kStreamRowTagOpcode)
            goto found_row_tag;
    }

    if (stream_index < stream_start)
        goto row_epilogue;

    tag_index = stream_index;
    if (stream[tag_index] == kStreamRowTagOpcode)
        goto found_row_tag;

    while (tag_index > stream_start)
    {
        tag_index -= 3u;
        if (stream[tag_index] == kStreamRowTagOpcode)
            goto found_row_tag;
    }

    if (stream[tag_index] != kStreamRowTagOpcode)
        goto scan_past_end;

found_row_tag:
    {
        const s32 triplets_to_tag =
            streamTripletStepsToRowTag_(stream_start, tag_index);
        const s32 fill_budget = magnitude - triplets_to_tag;
        u32 layered_index = stream_index;
        s32 layered_remaining = fill_budget - stamped_count;

        if (stamped_count >= fill_budget)
            goto trailing_plain_stamps;

        stamped_count += layered_remaining;
        while (layered_remaining > 0)
        {
            stampUnitCell_(grid, apply_ctx, archive_image, layered_index, 1u);
            decApplyCursorCol(apply_ctx);
            layered_index -= 3u;
            if (layered_index <= tag_index)
                layered_index = stream_index;
            layered_remaining -= 1;
        }
    }
    goto trailing_plain_stamps;

scan_past_end:
    {
        s32 layered_remaining = magnitude - stamped_count;
        const u32 rewind_index = stream_index;
        tag_index = rewind_index;

        if (stamped_count >= magnitude)
            goto row_epilogue;

        while (layered_remaining > 0)
        {
            stampUnitCell_(grid, apply_ctx, archive_image, tag_index, 1u);

            const u16 col = applyCtxU16(apply_ctx, kApplyOffCursorCol);
            const u16 next_col = static_cast<u16>(col - 1u);
            tag_index -= 3u;
            if (tag_index < stream_start)
                tag_index = rewind_index;

            layered_remaining -= 1;
            if (layered_remaining == 0)
                goto row_epilogue;

            write_be16(
                reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, next_col);
        }
    }
    goto row_epilogue;

trailing_plain_stamps:
    if (stamped_count >= magnitude)
        goto row_epilogue;

    {
        s32 trailing = magnitude - stamped_count;
        u32 plain_index = tag_index;

        while (trailing > 0)
        {
            stampUnitCell_(grid, apply_ctx, archive_image, plain_index, 0u);

            trailing -= 1;
            const u16 next_col =
                static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorCol) - 1u);
            plain_index -= 3u;

            if (trailing == 0)
                goto row_epilogue;

            if (next_col == 0xFFFFu)
                goto row_epilogue;

            write_be16(
                reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, next_col);
        }
    }

row_epilogue:
    write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, saved_col);
    write_be16(
        reinterpret_cast<u8*>(apply_ctx),
        kApplyOffCursorRow,
        static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorRow) + 1u));
}

// Address: 0x02696018
void BgUnitGrid::stampStreamSegmented_(
    void* grid,
    void* apply_ctx,
    s32 fill_width,
    void* archive_image,
    u32 triplet_bound,
    u32 tag_bound,
    u32 stream_end,
    u32 stream_start)
{
    const u16 saved_col = applyCtxU16(apply_ctx, kApplyOffCursorCol);
    const s32 abs_fill = fill_width < 0 ? -fill_width : fill_width;
    const s32 layered_budget =
        abs_fill - streamTripletStepsFrom_(tag_bound, stream_end);

    s32 remaining = abs_fill;
    s32 stamped_count = 0;
    u32 stream_index = stream_start;

    if (fill_width > 0)
    {
        while (stream_index < triplet_bound)
        {
            stampUnitCell_(grid, apply_ctx, archive_image, stream_index, 0u);
            bumpApplyCursorCol(apply_ctx);
            remaining -= 1;
            stream_index += 3u;
            stamped_count += 1;
            if (remaining == 0)
                break;
        }
    }

    stream_index = triplet_bound;
    remaining = abs_fill - stamped_count;

    if (stamped_count < abs_fill && stamped_count < layered_budget)
    {
        while (remaining > 0)
        {
            stampUnitCell_(grid, apply_ctx, archive_image, stream_index, 1u);
            bumpApplyCursorCol(apply_ctx);
            stream_index += 3u;
            if (stream_index >= tag_bound)
                stream_index = triplet_bound;
            remaining -= 1;
            stamped_count += 1;
            if (stamped_count >= layered_budget)
                break;
        }
    }

    remaining = abs_fill - stamped_count;
    if (stamped_count >= abs_fill)
        goto restore_col;

    stream_index = tag_bound;
    while (remaining > 0)
    {
        stampUnitCell_(grid, apply_ctx, archive_image, stream_index, 0u);
        remaining -= 1;
        stream_index += 3u;

        const u16 next_col =
            static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorCol) + 1u);
        if (next_col == 0u)
            goto restore_col;

        write_be16(
            reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, next_col);
    }

restore_col:
    write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, saved_col);
}

// Address: 0x0269616C
void BgUnitGrid::stampStreamCells_(
    void* grid,
    void* apply_ctx,
    u32* stream_cursor_ptr,
    s32 fill_width,
    void* archive_image)
{
    const u32 stream_start =
        decomp::be32(reinterpret_cast<uintptr_t>(stream_cursor_ptr));
    u8* const stream = unitStreamFromApplyCtx(apply_ctx);

    u32 triplet_bound = stream_start;
    while ((stream[triplet_bound] & 1u) == 0u &&
           stream[triplet_bound] != kStreamRepeatOpcode)
    {
        triplet_bound += 3u;
    }

    u32 tag_bound = triplet_bound;
    while ((stream[tag_bound] & 1u) != 0u && stream[tag_bound] != kStreamRepeatOpcode)
        tag_bound += 3u;

    u32 stream_end = tag_bound;
    if (stream[stream_end] != kStreamRepeatOpcode)
    {
        for (;;)
        {
            const u8 next = stream[stream_end + 3u];
            stream_end += 3u;
            if (next == kStreamRepeatOpcode)
                break;
        }
    }

    if (triplet_bound == stream_end)
    {
        if (fill_width >= 0)
        {
            stampStreamRowForward_(
                grid,
                apply_ctx,
                fill_width,
                archive_image,
                stream_start,
                stream_end);
        }
        else
        {
            stampStreamRowReverse_(
                grid,
                apply_ctx,
                fill_width,
                archive_image,
                stream_end,
                stream_start);
        }
    }
    else
    {
        stampStreamSegmented_(
            grid,
            apply_ctx,
            fill_width,
            archive_image,
            triplet_bound,
            tag_bound,
            stream_end,
            stream_start);
        write_be16(
            reinterpret_cast<u8*>(apply_ctx),
            kApplyOffCursorRow,
            static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorRow) + 1u));
    }

    decomp::be32(reinterpret_cast<uintptr_t>(stream_cursor_ptr)) = stream_end;
}

// Address: 0x02696268
void BgUnitGrid::stampStreamCellsMode23_(
    void* grid,
    void* apply_ctx,
    u32* stream_cursor_ptr,
    s32 fill_width,
    void* archive_image)
{
    const u32 stream_start =
        decomp::be32(reinterpret_cast<uintptr_t>(stream_cursor_ptr));
    u8* const stream = unitStreamFromApplyCtx(apply_ctx);

    u32 stream_bound = stream_start + 3u;
    while (stream[stream_bound] != kStreamRepeatOpcode)
        stream_bound += 3u;

    const u16 saved_col = applyCtxU16(apply_ctx, kApplyOffCursorCol);

    if (fill_width > 0)
    {
        s32 remaining = fill_width;
        for (;;)
        {
            stampUnitCell_(grid, apply_ctx, archive_image, stream_start, 1u);

            remaining -= 1;
            if (remaining == 0)
                break;

            write_be16(
                reinterpret_cast<u8*>(apply_ctx),
                kApplyOffCursorCol,
                static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorCol) + 1u));
        }
    }

    write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, saved_col);
    write_be16(
        reinterpret_cast<u8*>(apply_ctx),
        kApplyOffCursorRow,
        static_cast<u16>(applyCtxU16(apply_ctx, kApplyOffCursorRow) + 1u));
    decomp::be32(reinterpret_cast<uintptr_t>(stream_cursor_ptr)) = stream_bound;
}

// Address: 0x02697548
void BgUnitGrid::finishApplyStreamLight_(
    void* grid, void* apply_ctx, void* archive_image, u32 stream_pos)
{
    u8* stream = unitStreamFromApplyCtx(apply_ctx);
    u32 pos = stream_pos;

    for (;;)
    {
        u8 triplet_byte = 0u;
        do
        {
            triplet_byte = stream[pos + 3u];
            pos += 3u;
        } while (triplet_byte != kStreamRepeatOpcode);

        ++pos;
        const u8 tag = stream[pos];
        if ((tag & 0x40u) == 0u || tag == kStreamEnd)
            break;

        if (tag == kStreamRepeatOpcode)
            continue;

        for (;;)
        {
            pos += 3u;
            if (stream[pos] == kStreamRepeatOpcode)
                break;
        }
    }

    const u32 stream_end_mark = pos;
    u32 fe_repeat_count = 0u;
    for (;;)
    {
        const u8 byte = stream[pos];
        if (byte == kStreamEnd)
            break;

        if (byte == kStreamRepeatOpcode)
        {
            ++pos;
            if (stream[pos] == kStreamEnd)
                break;
            ++fe_repeat_count;
            continue;
        }

        pos += 3u;
        if (stream[pos] != kStreamEnd)
            continue;
        break;
    }

    const u16 max_row = applyCtxU16(apply_ctx, kApplyOffRecordCount);
    write_be16(
        reinterpret_cast<u8*>(apply_ctx),
        kApplyOffCursorCol,
        applyCtxU16(apply_ctx, kApplyOffBaseCol));
    write_be16(
        reinterpret_cast<u8*>(apply_ctx),
        kApplyOffCursorRow,
        applyCtxU16(apply_ctx, kApplyOffBaseRow));

    const s32 row_limit =
        static_cast<s32>(max_row) - static_cast<s32>(fe_repeat_count);
    const u16 max_col = applyCtxU16(apply_ctx, kApplyOffMaxCol);
    u32 stream_cursor = 0u;
    u16 row_idx = 0u;

    while (row_idx < max_row)
    {
        if (static_cast<s32>(stream_cursor) >= static_cast<s32>(stream_pos))
            break;

        stampStreamCells_(
            grid, apply_ctx, &stream_cursor, static_cast<s32>(max_col), archive_image);
        ++stream_cursor;
        ++row_idx;
    }

    const u16 walk_mode = applyCtxU16(apply_ctx, kApplyOffWalkMode);
    const bool use_mode23_fill = (walk_mode == 2u || walk_mode == 3u);

    if (row_idx >= max_row)
    {
        return;
    }

    if (!use_mode23_fill)
    {
        while (static_cast<s32>(row_idx) < row_limit)
        {
            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_cursor,
                static_cast<s32>(max_col),
                archive_image);
            if (stream_cursor >= pos)
                stream_cursor = stream_pos;
            ++row_idx;
        }
    }
    else
    {
        while (static_cast<s32>(row_idx) < row_limit)
        {
            stampStreamCellsMode23_(
                grid,
                apply_ctx,
                &stream_cursor,
                static_cast<s32>(max_col),
                archive_image);
            if (stream_cursor >= pos)
                stream_cursor = stream_pos;
            ++row_idx;
        }
    }

    if (row_idx >= max_row)
        return;

    stream_cursor = pos;
    while (static_cast<s32>(stream_cursor) < static_cast<s32>(stream_end_mark))
    {
        stampStreamCells_(
            grid, apply_ctx, &stream_cursor, static_cast<s32>(max_col), archive_image);
        ++row_idx;
    }
}

// Address: 0x026977AC
void BgUnitGrid::finishApplyStreamHeavy_(
    void* grid, void* apply_ctx, void* archive_image, u32 stream_pos)
{
    const u16 walk_mode = applyCtxU16(apply_ctx, kApplyOffWalkMode);
    const u16 base_col = applyCtxU16(apply_ctx, kApplyOffBaseCol);
    const u16 base_row = applyCtxU16(apply_ctx, kApplyOffBaseRow);
    const u16 max_row = applyCtxU16(apply_ctx, kApplyOffRecordCount);
    const u16 max_col = applyCtxU16(apply_ctx, kApplyOffMaxCol);

    write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorCol, base_col);
    write_be16(reinterpret_cast<u8*>(apply_ctx), kApplyOffCursorRow, base_row);

    const bool use_mode23_fill = (walk_mode == 2u || walk_mode == 3u);
    u32 stream_cursor = 0u;

    for (u16 row_idx = 0u; row_idx < max_row; ++row_idx)
    {
        if (use_mode23_fill)
        {
            stampStreamCellsMode23_(
                grid,
                apply_ctx,
                &stream_cursor,
                static_cast<s32>(max_col),
                archive_image);
        }
        else
        {
            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_cursor,
                static_cast<s32>(max_col),
                archive_image);
        }

        if (stream_cursor + 1u >= stream_pos)
            stream_cursor = 0u;
        else
            ++stream_cursor;
    }
}

namespace {

void applyArchiveRecordStream_(void* grid, void* apply_ctx, void* archive_image, u32 stream_pos)
{
    u8* stream = unitStreamFromApplyCtx(apply_ctx);

    while (true)
    {
        const u8 byte = stream[stream_pos];
        if (byte == 0xFFu)
        {
            BgUnitGrid::finishApplyStreamHeavy_(grid, apply_ctx, archive_image, stream_pos);
            return;
        }

        if ((byte & 0x40u) != 0u)
        {
            BgUnitGrid::finishApplyStreamLight_(grid, apply_ctx, archive_image, stream_pos);
            return;
        }

        if (byte == 0xFEu)
        {
            ++stream_pos;
            continue;
        }

        u8* cursor = stream + stream_pos;
        do
        {
            cursor += 3;
        } while (*cursor != 0xFEu);
        stream_pos = static_cast<u32>(cursor - stream) + 1u;
    }
}

} // namespace

// Address: 0x026978EC
void BgUnitGrid::applyArchiveRecordStreamEntry_(
    void* grid, void* apply_ctx, void* archive_image)
{
    applyArchiveRecordStream_(grid, apply_ctx, archive_image, 0u);
}

// Address: 0x02697B2C
void BgUnitGrid::applyArchiveRecordPackedEntry_(
    void* grid, void* apply_ctx, void* archive_image)
{
    applyArchiveRecordPacked_(grid, apply_ctx, archive_image);
}

// Address: 0x02697EDC
void BgUnitGrid::applyArchiveRecord_(void* grid, void* apply_ctx, void* archive_image)
{
    u8* stream = unitStreamFromApplyCtx(apply_ctx);
    const u8 lead = stream[0];
    if ((lead & 0x80u) == 0u)
        applyArchiveRecordStreamEntry_(grid, apply_ctx, archive_image);
    else
        applyArchiveRecordPackedEntry_(grid, apply_ctx, archive_image);
}

// Address: 0x02695678
void BgUnitGrid::walkArchiveImage_(void* grid, void* bound_archive, void* archive_image)
{
    void* mgr =
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kBgUnitTableMgrEa)));
    const u32 layer = decomp::be32(reinterpret_cast<uintptr_t>(grid) + kGridLayerOff);

    u8 walk_sp[kWalkStackSize]{};
    write_be16(walk_sp, kWalkSpLayer, static_cast<u16>(layer));

    const uintptr_t walk_base = reinterpret_cast<uintptr_t>(walk_sp);
    const uintptr_t apply_ctx = walk_base + kWalkApplyCtxBias;

    u8* cursor = static_cast<u8*>(bound_archive);
    while (true)
    {
        const u16 tag = decomp::be16(reinterpret_cast<uintptr_t>(cursor));
        if (tag == kArchiveWalkEnd)
            break;

        write_be16(walk_sp, kWalkSpRecord + 0u, tag);
        write_be16(walk_sp, kWalkSpRecord + 2u, decomp::be16(reinterpret_cast<uintptr_t>(cursor + 2)));
        write_be16(walk_sp, kWalkSpRecord + 4u, decomp::be16(reinterpret_cast<uintptr_t>(cursor + 4)));
        write_be16(walk_sp, kWalkSpRecord + 6u, decomp::be16(reinterpret_cast<uintptr_t>(cursor + 6)));
        write_be16(walk_sp, kWalkSpRecord + 8u, decomp::be16(reinterpret_cast<uintptr_t>(cursor + 8)));
        walk_sp[kWalkSpRecord + 10u] = cursor[10];

        if (tag != kArchiveWalkSkip)
        {
            const s32 block_group = static_cast<s16>(tag) >> 12;
            const u32 slot_triple = (static_cast<u32>(tag) & 0x0FFFu) * 3u;

            const u16 slot_a = decomp::call<u16>(
                0x0268E8E0u, mgr, layer, block_group, slot_triple);
            write_be16(walk_sp, kWalkSpSlotHalf, slot_a);

            const u16 info_half = decomp::call<u16>(
                0x0268E8E0u, mgr, layer, block_group, slot_triple + 1u);

            void* unit_stream = decomp::call<void*>(
                0x0268E914u, mgr, layer, block_group, slot_a);
            write_be32(walk_sp, kWalkSpUnitStream, static_cast<u32>(reinterpret_cast<uintptr_t>(unit_stream)));

            write_be16(walk_sp, kWalkSpInfoHalf, info_half);

            if (block_group == 0)
            {
                write_be16(walk_sp, kWalkSpBlockCol, 0);
                write_be16(walk_sp, kWalkSpBlockRow, 0);
            }
            else
            {
                const u32 slot_c = decomp::call<u32>(
                    0x0268E8E0u, mgr, layer, block_group, slot_triple + 2u);
                write_be16(walk_sp, kWalkSpBlockCol, static_cast<u16>((slot_c >> 28) & 0xFu));
                write_be16(walk_sp, kWalkSpBlockRow, static_cast<u16>(slot_c & 0x0Fu));
            }

            applyArchiveRecord_(grid, reinterpret_cast<void*>(apply_ctx), archive_image);
        }

        cursor += 0x10u;
    }
}

// Address: 0x026952A4
void* BgUnitGrid::setupCreateBuffers_(void* grid, u32 file, u32 layer)
{
    if (grid == nullptr)
    {
        grid = decomp::call<void*>(kOperatorNew, kGridRootBytes);
        if (grid == nullptr)
            return nullptr;
    }

    const uintptr_t root = reinterpret_cast<uintptr_t>(grid);

    if (root == 0u)
        (void)decomp::call<void*>(kOperatorNew, 0x404u);

    if (addic_addr_is_zero(root, 0x404u))
        (void)decomp::call<void*>(kOperatorNew, 0x404u);

    if (addic_addr_is_zero(root, 0x2408u))
        (void)decomp::call<void*>(kOperatorNew, 0x2000u);

    if (addic_addr_is_zero(root, 0x2408u))
        (void)decomp::call<void*>(kOperatorNew, 0x10u);

    write_be32(reinterpret_cast<u8*>(grid), kGridSetupFileOff, file);
    write_be32(reinterpret_cast<u8*>(grid), kGridSetupLayerOff, layer);
    return grid;
}

// Address: 0x02695334
void BgUnitGrid::clearParseDwordSlots_(void* grid)
{
    u8* base = reinterpret_cast<u8*>(grid);
    for (u32 i = 0; i < kGridParseDwordSlotCount; ++i)
        write_be32(base, kGridParseDwordSlotsOff + i * 4u, 0xFFFFFFFFu);
}

// Address: 0x02695374
void BgUnitGrid::clearParseBlockTables_(void* grid)
{
    u8* base = reinterpret_cast<u8*>(grid);
    for (u32 i = 0; i < kGridBlockKeyCount; ++i)
        write_be32(base, kGridBlockKeyOff + i * 4u, 0xFFFFFFFFu);
    for (u32 i = 0; i < kGridBlockRootPtrCount; ++i)
        write_be32(base, i * 4u, 0u);
    write_be16(base, kGridBlockCountOff, 0u);
}

// Address: 0x026953C4
void BgUnitGrid::allocBlockUnitBuffer_(void* grid, u32 block_index, void* archive_image)
{
    u32 key_slot_ea = reinterpret_cast<uintptr_t>(grid) + kGridBlockKeyOff;
    if (block_index < kGridBlockKeyCount)
        key_slot_ea += block_index * 4u;

    const u16 alloc_index = decomp::be16(reinterpret_cast<uintptr_t>(grid) + kGridBlockCountOff);
    decomp::be32(key_slot_ea) = static_cast<u32>(alloc_index);

    void* const block = decomp::call<void*>(
        kGuestArchiveHeapAllocFn, kBlockUnitBufferBytes, archive_image, 4u);

    if (alloc_index < kGridBlockRootPtrCount)
        write_be32(reinterpret_cast<u8*>(grid), static_cast<u32>(alloc_index) * 4u, static_cast<u32>(reinterpret_cast<uintptr_t>(block)));
    else
        write_be32(reinterpret_cast<u8*>(grid), 0u, static_cast<u32>(reinterpret_cast<uintptr_t>(block)));

    uintptr_t cursor = reinterpret_cast<uintptr_t>(block) - 2u;
    for (u32 i = 0; i < kBlockUnitCellInitCount; ++i)
    {
        const u16 encoded =
            decomp::call<u16>(kEncodeUnitCodeFn, kBlockUnitDefaultId);
        decomp::be16(cursor + 2u) = encoded;
        cursor += 2u;
    }

    write_be16(reinterpret_cast<u8*>(grid), kGridBlockCountOff, static_cast<u16>(alloc_index + 1u));
}

// Address: 0x02695468
void BgUnitGrid::prepAreaBlockBuffers_(void* grid, void* archive_image)
{
    CourseData* const course_data =
        reinterpret_cast<CourseData*>(
            static_cast<uintptr_t>(static_cast<u32>(decomp::be32(kCourseDataInstanceEa))));
    const s32 file_index =
        static_cast<s32>(decomp::be32(reinterpret_cast<uintptr_t>(grid) + kGridSetupFileOff));
    CourseDataFile* const course_file =
        decomp::call<CourseDataFile*>(kCourseDataGetFile, course_data, file_index);

    const u32 file_ea = reinterpret_cast<uintptr_t>(course_file);
    const u32 area_count = decomp::be32(file_ea + 0xA0u);
    u32 area_cursor_ea = decomp::be32(file_ea + 0x28u);

    const f64 block_extent = vm_ldf64(kBlockExtentEa);

    for (u32 block_index = 0; block_index < kGridBlockKeyCount; ++block_index)
    {
        const u32 block_col = block_index & 0x3Fu;
        const u32 block_row = block_index >> 6;

        const f64 block_min_x = tile_units_to_block_coord(static_cast<s32>(block_col * 0x100u));
        const f64 block_min_y = tile_units_to_block_coord(static_cast<s32>(block_row * 0x100u));
        const f64 block_max_x = block_min_x + block_extent;
        const f64 block_max_y = block_min_y + block_extent;

        u32 area_ea = area_cursor_ea;
        for (u32 area_index = 0; area_index < area_count; ++area_index)
        {
            if (area_entry_overlaps_block_(
                    area_ea, block_min_x, block_min_y, block_max_x, block_max_y))
            {
                allocBlockUnitBuffer_(grid, block_index, archive_image);
                break;
            }
            area_ea += static_cast<u32>(sizeof(AreaData));
        }
    }
}

// Address: 0x02695650
void BgUnitGrid::initParseArchive_(void* grid, void* archive_image)
{
    clearParseDwordSlots_(grid);
    clearParseBlockTables_(grid);
    prepAreaBlockBuffers_(grid, archive_image);
}

// Address: 0x026957D0
void BgUnitGrid::parseArchive_(void* grid, void* archive_image, u32 file, u32 layer)
{
    initParseArchive_(grid, archive_image);

    void* mgr =
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kBgUnitTableMgrEa)));
    void* bound_archive =
        decomp::call<void*>(0x0268E944u, mgr, file, layer);
    walkArchiveImage_(grid, bound_archive, archive_image);
}

// Address: 0x02695844
void* BgUnitGrid::create(void* archive_image, u32 file, u32 layer)
{
    void* grid = decomp::call<void*>(0x29F1858u, 0x2420u, archive_image, 4u);
    if (grid != nullptr)
    {
        grid = setupCreateBuffers_(grid, file, layer);
        parseArchive_(grid, archive_image, file, layer);
    }
    return grid;
}

// Address: 0x026958D0
s32 BgUnitGrid::getBlockKey(void* grid, u16 x, u16 y)
{
    const u32 index = ((static_cast<u32>(y) >> 8u) << 6u) + (static_cast<u32>(x) >> 8u);
    if (index >= 0x800u)
        return -1;

    const u32 slot_ea =
        static_cast<u32>(reinterpret_cast<uintptr_t>(grid)) + 0x404u + index * 4u;
    return static_cast<s32>(decomp::be32(slot_ea));
}

// Address: 0x02695900
u16* BgUnitGrid::getUnitPtr(void* grid, u16 x, u16 y, s32* block_idx)
{
    const s32 key = getBlockKey(grid, x, y);
    if (key == -1)
        return nullptr;

    if (reinterpret_cast<uintptr_t>(block_idx) != 0u)
        decomp::be32(reinterpret_cast<uintptr_t>(block_idx)) = static_cast<u32>(key);

    u32 table_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(grid));
    if (static_cast<u32>(key) < 0x101u)
        table_ea += static_cast<u32>(key) * 4u;

    const u32 block_base = static_cast<u32>(decomp::be32(table_ea));
    if (block_base == 0u)
        return nullptr;

    const u32 x_byte_off = (rotl32(x, 28) & 0xFu) * 2u;
    const u32 y_byte_off = rotl32(y, 1) & 0x1E0u;
    const u32 cell_ea = block_base + x_byte_off + y_byte_off;
    return reinterpret_cast<u16*>(static_cast<uintptr_t>(cell_ea));
}