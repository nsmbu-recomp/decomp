#include <map/BgUnitGrid.h>

#include <cstddef>

extern "C" void vm_st32(uint32_t ea, uint32_t v);

namespace {

struct ApplyLayerSlot
{
    u32 head;
    u32 stride;
    u32 repeat;
};

constexpr u32 kLayerSlotHeadOff = 0u;
constexpr u32 kLayerSlotStrideOff = 4u;
constexpr u32 kLayerSlotRepeatOff = 8u;
constexpr u32 kApplyLayerSlotBytes = 0xCu;

u32 layerSlotFieldU32(const void* layer_slots, u32 slot_index, u32 field_off)
{
    const uintptr_t ea =
        reinterpret_cast<uintptr_t>(layer_slots) + slot_index * kApplyLayerSlotBytes +
        field_off;
    return decomp::be32(ea);
}

void setLayerSlotFieldU32(void* layer_slots, u32 slot_index, u32 field_off, u32 value)
{
    const uintptr_t ea =
        reinterpret_cast<uintptr_t>(layer_slots) + slot_index * kApplyLayerSlotBytes +
        field_off;
    decomp::be32(ea) = value;
}

constexpr u32 kApplyOffUnitStream = 0xC00u;
constexpr u32 kApplyLayerSlots = 3u;
constexpr u32 kApplyCtxLayerStride = 0x400u;

constexpr u8 kStreamEnd = 0xFFu;
constexpr u8 kStreamRepeatOpcode = 0xFEu;

constexpr u32 kApplyCursorCol = 0xC0Cu;
constexpr u32 kApplyCursorRow = 0xC0Eu;
constexpr u32 kApplyBaseCol = 0xC16u;
constexpr u32 kApplyBaseRow = 0xC18u;
constexpr u32 kApplyMaxCol = 0xC1Au;
constexpr u32 kApplyMaxRow = 0xC1Cu;

constexpr u8 kStreamResetLayer1 = 0x84u;
constexpr u8 kStreamResetLayer2 = 0x85u;

struct ApplyWalkStep
{
    u32 table_base;
    u32 col_span;
    u32 row_count;
    u32 alt_table_c;
    u32 alt_reload_c;
    u32 alt_table_a;
    u32 alt_reload_a;
};

inline decomp::Be16 applyCtxHalf(void* apply_ctx, u32 offset)
{
    return decomp::be16(reinterpret_cast<uintptr_t>(apply_ctx) + offset);
}

u32 walkStepU32(const void* walk_step, u32 offset)
{
    return decomp::be32(reinterpret_cast<uintptr_t>(walk_step) + offset);
}

} // namespace

// Address: 0x02697934
void BgUnitGrid::initApplyLayerSlots_(
    void* layer_slots_out, void* layer_slots, void* apply_ctx)
{
    (void)layer_slots_out;

    const u32 stream_ea =
        decomp::be32(reinterpret_cast<uintptr_t>(apply_ctx) + kApplyOffUnitStream);
    u8* unit_stream = reinterpret_cast<u8*>(static_cast<uintptr_t>(stream_ea));

    u32 slot_index = 0u;
    u32 stride_tag = slot_index;
    u32 stream_idx = 0u;

    u8 opcode = unit_stream[stream_idx];
    if (opcode != kStreamEnd)
    {
        for (;;)
        {
            if (opcode == kStreamRepeatOpcode)
            {
                setLayerSlotFieldU32(layer_slots, slot_index, kLayerSlotStrideOff, stride_tag);
                setLayerSlotFieldU32(
                    layer_slots,
                    slot_index,
                    kLayerSlotRepeatOff,
                    layerSlotFieldU32(layer_slots, slot_index, kLayerSlotRepeatOff) + 1u);
                stream_idx += 1u;
                stride_tag = 0u;
                opcode = unit_stream[stream_idx];
                if (opcode == kStreamEnd)
                    break;
                continue;
            }

            if ((opcode & 0x80u) != 0u)
            {
                stream_idx += 3u;
                stride_tag += 1u;
                opcode = unit_stream[stream_idx];
                if (opcode == kStreamEnd)
                    break;
                continue;
            }

            if (opcode == kStreamResetLayer1)
            {
                setLayerSlotFieldU32(layer_slots, 1u, kLayerSlotStrideOff, 0u);
                setLayerSlotFieldU32(layer_slots, 1u, kLayerSlotRepeatOff, 0u);
                stream_idx += 1u;
                slot_index = 1u;
                stride_tag = 0u;
                opcode = unit_stream[stream_idx];
                if (opcode == kStreamEnd)
                    break;
                continue;
            }

            u32 target_slot = 0u;
            if (opcode == kStreamResetLayer2)
                target_slot = 2u;
            setLayerSlotFieldU32(layer_slots, target_slot, kLayerSlotStrideOff, 0u);
            setLayerSlotFieldU32(layer_slots, target_slot, kLayerSlotRepeatOff, 0u);
            stream_idx += 1u;
            stride_tag = 0u;
            opcode = unit_stream[stream_idx];
            if (opcode == kStreamEnd)
                break;
        }
    }

    const uintptr_t ctx = reinterpret_cast<uintptr_t>(apply_ctx);
    u32 ctx_layer_bias = 0u;
    for (u32 layer = 0u; layer < kApplyLayerSlots; ++layer)
    {
        if (layerSlotFieldU32(layer_slots, layer, kLayerSlotRepeatOff) > 0u)
        {
            setLayerSlotFieldU32(
                layer_slots, layer, kLayerSlotHeadOff, static_cast<u32>(ctx + ctx_layer_bias));
        }
        ctx_layer_bias += kApplyCtxLayerStride;
    }
}

// Address: 0x02697A48
void BgUnitGrid::wireApplyLayerSlots_(void* layer_slots, void* apply_ctx)
{
    const u32 stream_ea =
        decomp::be32(reinterpret_cast<uintptr_t>(apply_ctx) + kApplyOffUnitStream);
    u8* unit_stream = reinterpret_cast<u8*>(static_cast<uintptr_t>(stream_ea));

    u32 slot_index = 0u;
    u32 stride_tag = 0u;
    u32 stream_idx = 0u;

    u8 opcode = unit_stream[stream_idx];
    if (opcode == kStreamEnd)
        return;

    for (;;)
    {
        if (opcode == kStreamRepeatOpcode)
        {
            stride_tag += 1u;
            stream_idx += 1u;
            if (stride_tag <
                layerSlotFieldU32(layer_slots, slot_index, kLayerSlotRepeatOff))
            {
                const u32 head_ea =
                    layerSlotFieldU32(layer_slots, slot_index, kLayerSlotHeadOff);
                vm_st32(head_ea + stride_tag * 4u, stream_idx);
            }
            opcode = unit_stream[stream_idx];
            if (opcode == kStreamEnd)
                return;
            continue;
        }

        if ((opcode & 0x80u) != 0u)
        {
            stream_idx += 3u;
            opcode = unit_stream[stream_idx];
            if (opcode == kStreamEnd)
                return;
            continue;
        }

        if (opcode == kStreamResetLayer1)
        {
            stream_idx += 1u;
            const u32 head_ea = layerSlotFieldU32(layer_slots, 1u, kLayerSlotHeadOff);
            vm_st32(head_ea, stream_idx);
            slot_index = 1u;
            stride_tag = 0u;
            opcode = unit_stream[stream_idx];
            if (opcode == kStreamEnd)
                return;
            continue;
        }

        u32 target_slot = 0u;
        if (opcode == kStreamResetLayer2)
            target_slot = 2u;
        stream_idx += 1u;
        const u32 head_ea =
            layerSlotFieldU32(layer_slots, target_slot, kLayerSlotHeadOff);
        vm_st32(head_ea, stream_idx);
        stride_tag = 0u;
        opcode = unit_stream[stream_idx];
        if (opcode == kStreamEnd)
            return;
    }
}

// Address: 0x0269631C
void BgUnitGrid::applyPackedTileWriter80_(
    void* grid,
    void* apply_ctx,
    s32 col,
    s32 row,
    void* walk_step,
    void* archive_image)
{
    const u32 row_band_count = walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));
    const u32 col_span = walkStepU32(walk_step, offsetof(ApplyWalkStep, col_span));
    const u16 max_col = applyCtxHalf(apply_ctx, kApplyMaxCol);

    u32 band_index = 0u;

    if (band_index < row_band_count)
    {
        s32 row_cursor = row;
        while (row_cursor >= 0)
        {
            applyCtxHalf(apply_ctx, kApplyCursorRow) =
                static_cast<u16>(applyCtxHalf(apply_ctx, kApplyBaseRow) +
                                 static_cast<u16>(row_cursor));

            const u32 table_base =
                walkStepU32(walk_step, offsetof(ApplyWalkStep, table_base));
            const u32 row_from_end = row_band_count - band_index;
            const uintptr_t band_ptr =
                static_cast<uintptr_t>(table_base) + (row_from_end << 2);
            u32 stream_pos = decomp::be32(band_ptr - 4u);

            u32 col_offset = 0u;
            while (col_offset < col_span)
            {
                if (col >= static_cast<s32>(max_col))
                    break;

                applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                    applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
                    static_cast<u16>(col_offset));

                stampUnitCell_(
                    grid,
                    apply_ctx,
                    archive_image,
                    col_offset,
                    0u);

                stream_pos += 3u;
                ++col_offset;
            }

            ++band_index;
            --row_cursor;
            if (band_index >= row_band_count)
                break;
        }
    }

    if (static_cast<u32>(col) + col_span < static_cast<u32>(max_col))
    {
        const u32 alt_table_a =
            walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_a));
        if (alt_table_a != 0u)
        {
            u32 reload_a = walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_a));
            s32 reload_cursor = static_cast<s32>(reload_a) - 1;

            band_index = 0u;
            if (band_index < row_band_count)
            {
                s32 row_cursor = row;
                while (row_cursor >= 0)
                {
                    applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                        applyCtxHalf(apply_ctx, kApplyBaseRow) +
                        static_cast<u16>(row_cursor));
                    applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                        applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
                        static_cast<u16>(col_span));

                    u32 stream_scratch = decomp::be32(
                        static_cast<uintptr_t>(alt_table_a) +
                        (static_cast<u32>(reload_cursor) << 2));

                    const s32 stream_width =
                        static_cast<s32>(col_span + static_cast<u32>(col) - max_col);

                    stampStreamCells_(
                        grid,
                        apply_ctx,
                        &stream_scratch,
                        stream_width,
                        archive_image);

                    if (reload_cursor == 0)
                    {
                        reload_cursor = static_cast<s32>(
                            walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_a)));
                    }

                    ++band_index;
                    --row_cursor;
                    --reload_cursor;
                    if (band_index >= row_band_count)
                        break;
                }
            }
        }
    }

    if (col <= 0)
        return;

    const u32 alt_table_c = walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_c));
    if (alt_table_c == 0u)
        return;

    u32 reload_c = walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c));
    s32 reload_cursor = static_cast<s32>(reload_c) - 1;

    band_index = 0u;
    s32 row_cursor = row;
    while (band_index < row_band_count && row_cursor >= 0)
    {
        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor));
        applyCtxHalf(apply_ctx, kApplyCursorCol) =
            applyCtxHalf(apply_ctx, kApplyBaseCol);

        u32 stream_scratch = decomp::be32(
            static_cast<uintptr_t>(alt_table_c) + (static_cast<u32>(reload_cursor) << 2));

        s32 stream_width = static_cast<s32>(max_col);
        if (col > static_cast<s32>(max_col))
            stream_width = col;

        stampStreamCells_(
            grid,
            apply_ctx,
            &stream_scratch,
            stream_width,
            archive_image);

        if (reload_cursor == 0)
        {
            reload_cursor = static_cast<s32>(
                walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c)));
        }

        ++band_index;
        --row_cursor;
        --reload_cursor;
    }
}

// Address: 0x0269657C
void BgUnitGrid::applyPackedTileWriter81_(
    void* grid,
    void* apply_ctx,
    s32 col,
    s32 row,
    void* walk_step,
    void* archive_image)
{
    const u32 row_band_count = walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));
    const u32 col_span = walkStepU32(walk_step, offsetof(ApplyWalkStep, col_span));

    u32 band_index = 0u;

    if (band_index < row_band_count)
    {
        s32 row_cursor = row;
        while (row_cursor >= 0)
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
                static_cast<u16>(col_span) - 1u);

            applyCtxHalf(apply_ctx, kApplyCursorRow) =
                static_cast<u16>(applyCtxHalf(apply_ctx, kApplyBaseRow) +
                                 static_cast<u16>(row_cursor));

            const u32 table_base =
                walkStepU32(walk_step, offsetof(ApplyWalkStep, table_base));
            const u32 row_from_end = row_band_count - band_index;
            const uintptr_t band_ptr =
                static_cast<uintptr_t>(table_base) + (row_from_end << 2);
            u32 stream_pos = decomp::be32(band_ptr - 4u);
            stream_pos += col_span * 3u;

            s32 col_offset = static_cast<s32>(col_span) - 1;
            while (col_offset >= 0)
            {
                const s32 col_work = col + col_offset;
                if (col_work < 0)
                    break;

                stampUnitCell_(
                    grid,
                    apply_ctx,
                    archive_image,
                    0u,
                    0u);

                {
                    decomp::Be16 cursor_col = applyCtxHalf(apply_ctx, kApplyCursorCol);
                    cursor_col = static_cast<u16>(cursor_col - 1u);
                }

                stream_pos -= 3u;
                --col_offset;
            }

            ++band_index;
            --row_cursor;
            if (band_index >= row_band_count)
                break;
        }
    }

    if (col <= 0)
        return;

    const u32 alt_table_a =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_a));
    if (alt_table_a == 0u)
        return;

    const u16 max_col = applyCtxHalf(apply_ctx, kApplyMaxCol);
    u32 reload_a = walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_a));
    s32 reload_cursor = static_cast<s32>(reload_a) - 1;

    band_index = 0u;
    if (band_index < row_band_count)
    {
        s32 row_cursor = row;
        while (row_cursor >= 0)
        {
            applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseRow) +
                static_cast<u16>(row_cursor));
            applyCtxHalf(apply_ctx, kApplyCursorCol) =
                applyCtxHalf(apply_ctx, kApplyBaseCol);

            u32 stream_scratch = decomp::be32(
                static_cast<uintptr_t>(alt_table_a) +
                (static_cast<u32>(reload_cursor) << 2));

            s32 stream_width = col;
            if (col > static_cast<s32>(max_col))
                stream_width = static_cast<s32>(max_col);
            stream_width = -stream_width;

            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_scratch,
                stream_width,
                archive_image);

            if (reload_cursor == 0)
            {
                reload_cursor = static_cast<s32>(
                    walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_a)));
            }

            ++band_index;
            --row_cursor;
            --reload_cursor;
            if (band_index >= row_band_count)
                break;
        }
    }

    if (static_cast<u32>(col) + col_span >= static_cast<u32>(max_col))
        return;

    const u32 alt_table_c = walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_c));
    if (alt_table_c == 0u)
        return;

    u32 reload_c = walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c));
    s32 reload_cursor_c = static_cast<s32>(reload_c) - 1;

    band_index = 0u;
    s32 row_cursor = row;
    while (band_index < row_band_count && row_cursor >= 0)
    {
        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor));

        u32 stream_scratch = decomp::be32(
            static_cast<uintptr_t>(alt_table_c) +
            (static_cast<u32>(reload_cursor_c) << 2));

        const s32 col_plus_span = col + static_cast<s32>(col_span);
        if (col_plus_span < 0)
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) =
                applyCtxHalf(apply_ctx, kApplyBaseCol);

            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_scratch,
                static_cast<s32>(max_col),
                archive_image);
        }
        else
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
                static_cast<u16>(col_span));

            const s32 stream_width =
                static_cast<s32>(max_col) - col - static_cast<s32>(col_span);

            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_scratch,
                stream_width,
                archive_image);
        }

        if (reload_cursor_c == 0)
        {
            reload_cursor_c = static_cast<s32>(
                walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c)));
        }

        ++band_index;
        --row_cursor;
        --reload_cursor_c;
    }
}

// Address: 0x02696810
void BgUnitGrid::applyPackedTileWriter82_(
    void* grid,
    void* apply_ctx,
    s32 col,
    s32 row,
    void* walk_step,
    void* archive_image)
{
    const u32 row_band_count = walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));
    const u32 col_span = walkStepU32(walk_step, offsetof(ApplyWalkStep, col_span));
    const u16 max_col = applyCtxHalf(apply_ctx, kApplyMaxCol);
    const u16 max_row = applyCtxHalf(apply_ctx, kApplyMaxRow);

    u32 band_index = 0u;

    if (band_index < row_band_count)
    {
        u32 stream_byte_idx = 0u;
        s32 row_cursor = row;
        while (row_cursor < static_cast<s32>(max_row))
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col));
            applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseRow) +
                static_cast<u16>(row_cursor));

            const u32 table_base =
                walkStepU32(walk_step, offsetof(ApplyWalkStep, table_base));
            u32 stream_pos = decomp::be32(
                static_cast<uintptr_t>(table_base) + stream_byte_idx);

            u32 col_offset = 0u;
            s32 col_work = col;
            while (col_offset < col_span)
            {
                if (col_work >= static_cast<s32>(max_col))
                    break;

                stampUnitCell_(
                    grid,
                    apply_ctx,
                    archive_image,
                    col_offset,
                    0u);

                {
                    decomp::Be16 cursor_col = applyCtxHalf(apply_ctx, kApplyCursorCol);
                    cursor_col = static_cast<u16>(cursor_col + 1u);
                }

                stream_pos += 3u;
                ++col_offset;
                ++col_work;
            }

            ++band_index;
            ++row_cursor;
            stream_byte_idx += 4u;
            (void)stream_pos;
            if (band_index >= row_band_count)
                break;
        }
    }

    if (static_cast<u32>(col) + col_span >= static_cast<u32>(max_col))
        return;

    const u32 alt_table_a =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_a));
    if (alt_table_a == 0u)
        return;

    const u32 alt_reload_a =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_a));
    u32 reload_cursor = 0u;

    band_index = 0u;
    if (band_index < row_band_count)
    {
        s32 row_cursor = row;
        while (row_cursor < static_cast<s32>(max_row))
        {
            applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseRow) +
                static_cast<u16>(row_cursor));
            applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
                static_cast<u16>(col_span));

            u32 stream_scratch = decomp::be32(
                static_cast<uintptr_t>(alt_table_a) +
                (reload_cursor << 2));

            const s32 stream_width =
                static_cast<s32>(col_span + static_cast<u32>(col) - max_col);

            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_scratch,
                stream_width,
                archive_image);

            ++reload_cursor;
            if (reload_cursor >= alt_reload_a)
                reload_cursor = 0u;

            ++band_index;
            ++row_cursor;
            if (band_index >= row_band_count)
                break;
        }
    }

    if (col <= 0)
        return;

    const u32 alt_table_c = walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_c));
    if (alt_table_c == 0u)
        return;

    const u32 alt_reload_c =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c));
    reload_cursor = 0u;

    band_index = 0u;
    s32 row_cursor = row;
    while (band_index < row_band_count && row_cursor < static_cast<s32>(max_row))
    {
        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor));
        applyCtxHalf(apply_ctx, kApplyCursorCol) =
            applyCtxHalf(apply_ctx, kApplyBaseCol);

        u32 stream_scratch = decomp::be32(
            static_cast<uintptr_t>(alt_table_c) + (reload_cursor << 2));

        s32 stream_width = static_cast<s32>(max_col);
        if (col > static_cast<s32>(max_col))
            stream_width = col;

        stampStreamCells_(
            grid,
            apply_ctx,
            &stream_scratch,
            stream_width,
            archive_image);

        ++reload_cursor;
        if (reload_cursor >= alt_reload_c)
            reload_cursor = 0u;

        ++band_index;
        ++row_cursor;
    }
}

// Address: 0x02696A7C
void BgUnitGrid::applyPackedTileWriter83_(
    void* grid,
    void* apply_ctx,
    s32 col,
    s32 row,
    void* walk_step,
    void* archive_image)
{
    const u32 row_band_count = walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));
    const u32 col_span = walkStepU32(walk_step, offsetof(ApplyWalkStep, col_span));
    const u16 max_col = applyCtxHalf(apply_ctx, kApplyMaxCol);
    const u16 max_row = applyCtxHalf(apply_ctx, kApplyMaxRow);

    u32 band_index = 0u;

    if (band_index < row_band_count)
    {
        u32 stream_byte_idx = 0u;
        s32 row_cursor = row;
        while (row_cursor < static_cast<s32>(max_row))
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
                static_cast<u16>(col_span) - 1u);
            applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseRow) +
                static_cast<u16>(row_cursor));

            const u32 table_base =
                walkStepU32(walk_step, offsetof(ApplyWalkStep, table_base));
            u32 stream_pos = decomp::be32(
                static_cast<uintptr_t>(table_base) + stream_byte_idx);
            stream_pos += col_span * 3u;

            s32 col_offset = static_cast<s32>(col_span) - 1;
            while (col_offset >= 0)
            {
                const s32 col_work = col + col_offset;
                if (col_work < 0)
                    break;

                stampUnitCell_(
                    grid,
                    apply_ctx,
                    archive_image,
                    0u,
                    0u);

                {
                    decomp::Be16 cursor_col = applyCtxHalf(apply_ctx, kApplyCursorCol);
                    cursor_col = static_cast<u16>(cursor_col - 1u);
                }

                stream_pos -= 3u;
                --col_offset;
            }

            ++band_index;
            ++row_cursor;
            stream_byte_idx += 4u;
            (void)stream_pos;
            if (band_index >= row_band_count)
                break;
        }
    }

    if (col <= 0)
        return;

    const u32 alt_table_a =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_a));
    if (alt_table_a == 0u)
        return;

    const u32 alt_reload_a =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_a));
    u32 reload_cursor = 0u;

    band_index = 0u;
    if (band_index < row_band_count)
    {
        s32 row_cursor = row;
        while (row_cursor < static_cast<s32>(max_row))
        {
            applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseRow) +
                static_cast<u16>(row_cursor));
            applyCtxHalf(apply_ctx, kApplyCursorCol) =
                applyCtxHalf(apply_ctx, kApplyBaseCol);

            u32 stream_scratch = decomp::be32(
                static_cast<uintptr_t>(alt_table_a) +
                (reload_cursor << 2));

            s32 stream_width = col;
            if (col > static_cast<s32>(max_col))
                stream_width = static_cast<s32>(max_col);
            stream_width = -stream_width;

            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_scratch,
                stream_width,
                archive_image);

            ++reload_cursor;
            if (reload_cursor >= alt_reload_a)
                reload_cursor = 0u;

            ++band_index;
            ++row_cursor;
            if (band_index >= row_band_count)
                break;
        }
    }

    if (static_cast<u32>(col) + col_span >= static_cast<u32>(max_col))
        return;

    const u32 alt_table_c = walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_c));
    if (alt_table_c == 0u)
        return;

    const u32 alt_reload_c =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c));
    u32 reload_cursor_c = 0u;

    band_index = 0u;
    s32 row_cursor = row;
    while (band_index < row_band_count && row_cursor < static_cast<s32>(max_row))
    {
        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor));

        u32 stream_scratch = decomp::be32(
            static_cast<uintptr_t>(alt_table_c) + (reload_cursor_c << 2));

        const s32 col_plus_span = col + static_cast<s32>(col_span);
        if (col_plus_span < 0)
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) =
                applyCtxHalf(apply_ctx, kApplyBaseCol);

            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_scratch,
                static_cast<s32>(max_col),
                archive_image);
        }
        else
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
                static_cast<u16>(col_span));

            const s32 stream_width =
                static_cast<s32>(max_col) - col - static_cast<s32>(col_span);

            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_scratch,
                stream_width,
                archive_image);
        }

        ++reload_cursor_c;
        if (reload_cursor_c >= alt_reload_c)
            reload_cursor_c = 0u;

        ++band_index;
        ++row_cursor;
    }
}

// Address: 0x02696D1C
void BgUnitGrid::applyPackedTileWriter90_(
    void* grid,
    void* apply_ctx,
    s32 col,
    s32 row,
    void* walk_step,
    void* archive_image)
{
    const u16 max_col = applyCtxHalf(apply_ctx, kApplyMaxCol);

    const u32 alt_reload_c =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c));
    if (static_cast<u32>(col) + alt_reload_c <= static_cast<u32>(max_col))
    {
        const u32 alt_table_c =
            walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_c));
        if (alt_table_c != 0u)
        {
            const u32 band_wrap =
                walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_a));
            s32 reload_counter = static_cast<s32>(band_wrap) - 1;
            if (reload_counter >= 0)
            {
                u32 band_index = 0u;
                s32 row_cursor = row - static_cast<s32>(band_wrap) + 1;

                while (reload_counter >= 0 && row_cursor >= 0)
                {
                    applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                        applyCtxHalf(apply_ctx, kApplyBaseCol) +
                        static_cast<u16>(col));
                    applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                        applyCtxHalf(apply_ctx, kApplyBaseRow) +
                        static_cast<u16>(row_cursor));

                    u32 stream_scratch = decomp::be32(
                        static_cast<uintptr_t>(alt_table_c) + (band_index << 2));

                    stampStreamCells_(
                        grid,
                        apply_ctx,
                        &stream_scratch,
                        static_cast<s32>(alt_reload_c),
                        archive_image);

                    ++band_index;
                    if (band_index >= band_wrap)
                        band_index = 0u;

                    --reload_counter;
                    ++row_cursor;
                }
            }
        }
    }

    const u32 col_span = walkStepU32(walk_step, offsetof(ApplyWalkStep, col_span));
    u32 band_index = 0u;

    if (static_cast<u32>(col) + col_span <= static_cast<u32>(max_col))
    {
        const u32 row_band_count =
            walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));

        band_index = 0u;
        while (band_index < row_band_count)
        {
            const s32 row_pos =
                row - static_cast<s32>(row_band_count) -
                static_cast<s32>(band_index);
            if (row_pos >= 0)
            {
                applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                    applyCtxHalf(apply_ctx, kApplyBaseRow) +
                    static_cast<u16>(row_pos));

                const u32 table_base =
                    walkStepU32(walk_step, offsetof(ApplyWalkStep, table_base));
                const u32 row_from_end = row_band_count - band_index;
                const uintptr_t band_ptr =
                    static_cast<uintptr_t>(table_base) + (row_from_end << 2);
                u32 stream_pos = decomp::be32(band_ptr - 4u);

                u32 col_offset = 0u;
                s32 col_work = col;
                while (col_offset < col_span)
                {
                    if (col_work >= static_cast<s32>(max_col))
                        break;

                    applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                        applyCtxHalf(apply_ctx, kApplyBaseCol) +
                        static_cast<u16>(col) + static_cast<u16>(col_offset));

                    stampUnitCell_(
                        grid,
                        apply_ctx,
                        archive_image,
                        col_offset,
                        0u);

                    stream_pos += 3u;
                    ++col_offset;
                    ++col_work;
                }
                (void)stream_pos;
            }

            ++band_index;
        }
    }

    if (static_cast<u32>(col) + col_span < static_cast<u32>(max_col))
        return;

    const u32 alt_stream_table = walkStepU32(walk_step, 0x18u);
    if (alt_stream_table == 0u)
        return;

    const u32 row_band_count =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));
    const u32 row_band_key =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_a));
    u32 reload_cursor = walkStepU32(walk_step, 0x20u);
    s32 reload_index = static_cast<s32>(reload_cursor) - 1;

    band_index = 0u;
    while (band_index < row_band_count)
    {
        const s32 row_pos =
            row - static_cast<s32>(row_band_key) - static_cast<s32>(band_index);
        if (row_pos < 0)
            break;

        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_pos));
        applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
            static_cast<u16>(col_span));

        u32 stream_scratch = decomp::be32(
            static_cast<uintptr_t>(alt_stream_table) +
            (static_cast<u32>(reload_index) << 2));

        stampStreamCells_(
            grid,
            apply_ctx,
            &stream_scratch,
            static_cast<s32>(col_span),
            archive_image);

        if (reload_index == 0)
            reload_index = static_cast<s32>(reload_cursor);

        ++band_index;
        --reload_index;
    }
}

// Address: 0x02696F64
void BgUnitGrid::applyPackedTileWriter91_(
    void* grid,
    void* apply_ctx,
    s32 col,
    s32 row,
    void* walk_step,
    void* archive_image)
{
    const u32 row_band_count = walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));
    const u32 col_span = walkStepU32(walk_step, offsetof(ApplyWalkStep, col_span));
    const u16 max_col = applyCtxHalf(apply_ctx, kApplyMaxCol);
    const u16 max_row = applyCtxHalf(apply_ctx, kApplyMaxRow);

    if (static_cast<u32>(col) + col_span <= static_cast<u32>(max_col))
    {
        u32 band_index = 0u;
        u32 stream_byte_idx = 0u;
        s32 row_cursor = row;
        while (row_cursor < static_cast<s32>(max_row))
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
                static_cast<u16>(col_span) - 1u);
            applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor));

            const u32 table_base =
                walkStepU32(walk_step, offsetof(ApplyWalkStep, table_base));
            u32 stream_pos = decomp::be32(
                static_cast<uintptr_t>(table_base) + stream_byte_idx);
            if (col_span > 0u)
                stream_pos += (col_span - 1u) * 3u;

            s32 col_offset = static_cast<s32>(col_span) - 1;
            while (col_offset >= 0)
            {
                const s32 col_work = col + col_offset;
                if (col_work < 0)
                    break;

                stampUnitCell_(
                    grid,
                    apply_ctx,
                    archive_image,
                    0u,
                    0u);

                {
                    decomp::Be16 cursor_col = applyCtxHalf(apply_ctx, kApplyCursorCol);
                    cursor_col = static_cast<u16>(cursor_col - 1u);
                }

                stream_pos -= 3u;
                --col_offset;
            }
            (void)stream_pos;

            ++band_index;
            ++row_cursor;
            stream_byte_idx += 4u;
            if (band_index >= row_band_count)
                break;
        }
    }

    const u32 alt_reload_c =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c));
    if (static_cast<u32>(col) + alt_reload_c > static_cast<u32>(max_col))
        return;

    const u32 alt_table_c =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_c));
    if (alt_table_c == 0u)
        return;

    const u32 band_wrap =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_a));
    u32 reload_cursor = 0u;
    u32 reload_pass = 0u;
    s32 row_cursor = row;

    while (reload_pass < band_wrap)
    {
        if (row_cursor + static_cast<s32>(row_band_count) >= static_cast<s32>(max_row))
            break;

        applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col));
        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor) +
            static_cast<u16>(row_band_count));

        u32 stream_scratch = decomp::be32(
            static_cast<uintptr_t>(alt_table_c) + (reload_cursor << 2));

        stampStreamCells_(
            grid,
            apply_ctx,
            &stream_scratch,
            static_cast<s32>(alt_reload_c),
            archive_image);

        ++reload_cursor;
        if (reload_cursor >= band_wrap)
            reload_cursor = 0u;

        ++reload_pass;
        ++row_cursor;
    }
}

// Address: 0x02697130
void BgUnitGrid::applyPackedTileWriter92_(
    void* grid,
    void* apply_ctx,
    s32 col,
    s32 row,
    void* walk_step,
    void* archive_image)
{
    const u32 col_span = walkStepU32(walk_step, offsetof(ApplyWalkStep, col_span));
    const u16 max_col = applyCtxHalf(apply_ctx, kApplyMaxCol);
    const u16 max_row = applyCtxHalf(apply_ctx, kApplyMaxRow);
    const u32 row_band_count = walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));

    if (static_cast<u32>(col) + col_span > static_cast<u32>(max_col))
        return;

    u32 band_index = 0u;
    u32 stream_byte_idx = 0u;
    s32 row_cursor = row;
    while (band_index < row_band_count && row_cursor < static_cast<s32>(max_row))
    {
        applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
            static_cast<u16>(col_span) - 1u);
        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor));

        const u32 table_base =
            walkStepU32(walk_step, offsetof(ApplyWalkStep, table_base));
        u32 stream_pos = decomp::be32(
            static_cast<uintptr_t>(table_base) + stream_byte_idx);
        if (col_span > 0u)
            stream_pos += (col_span - 1u) * 3u;

        s32 col_offset = static_cast<s32>(col_span) - 1;
        while (col_offset >= 0)
        {
            const s32 col_work = col + col_offset;
            if (col_work < 0)
                break;

            stampUnitCell_(
                grid,
                apply_ctx,
                archive_image,
                0u,
                0u);

            {
                decomp::Be16 cursor_col = applyCtxHalf(apply_ctx, kApplyCursorCol);
                cursor_col = static_cast<u16>(cursor_col - 1u);
            }

            stream_pos -= 3u;
            --col_offset;
        }
        (void)stream_pos;

        ++band_index;
        ++row_cursor;
        stream_byte_idx += 4u;
    }

    if (static_cast<u32>(col) + col_span > static_cast<u32>(max_col))
        return;

    const u32 alt_table_c =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_c));
    if (alt_table_c != 0u)
    {
        const u32 alt_pass_count =
            walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_a));
        const u32 alt_reload_c =
            walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c));
        u32 reload_cursor = 0u;
        u32 pass_index = 0u;
        row_cursor = row;

        while (pass_index < alt_pass_count && row_cursor < static_cast<s32>(max_row))
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col));
            applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor));

            u32 stream_scratch = decomp::be32(
                static_cast<uintptr_t>(alt_table_c) + (reload_cursor << 2));

            stampStreamCells_(
                grid,
                apply_ctx,
                &stream_scratch,
                static_cast<s32>(alt_reload_c),
                archive_image);

            ++reload_cursor;
            if (reload_cursor >= alt_pass_count)
                reload_cursor = 0u;

            ++pass_index;
            ++row_cursor;
        }
    }

    if (static_cast<u32>(col) + col_span > static_cast<u32>(max_col))
        return;

    const u32 alt_stream_table = walkStepU32(walk_step, 0x18u);
    if (alt_stream_table == 0u)
        return;

    const u32 reload_wrap = walkStepU32(walk_step, 0x20u);
    u32 reload_cursor = 0u;
    band_index = 0u;
    row_cursor = row;

    while (band_index < row_band_count)
    {
        if (row_cursor >= static_cast<s32>(max_row))
            return;

        applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
            static_cast<u16>(col_span));
        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor));

        u32 stream_scratch = decomp::be32(
            static_cast<uintptr_t>(alt_stream_table) + (reload_cursor << 2));

        const u32 alt_reload_c =
            walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c));

        stampStreamCells_(
            grid,
            apply_ctx,
            &stream_scratch,
            static_cast<s32>(alt_reload_c),
            archive_image);

        ++reload_cursor;
        if (reload_cursor >= reload_wrap)
            reload_cursor = 0u;

        ++band_index;
        ++row_cursor;
    }
}

// Address: 0x026973AC
void BgUnitGrid::applyPackedTileWriter93_(
    void* grid,
    void* apply_ctx,
    s32 col,
    s32 row,
    void* walk_step,
    void* archive_image)
{
    const u16 max_col = applyCtxHalf(apply_ctx, kApplyMaxCol);

    const u32 alt_reload_c =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_reload_c));
    if (static_cast<u32>(col) + alt_reload_c <= static_cast<u32>(max_col))
    {
        const u32 alt_table_c =
            walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_c));
        if (alt_table_c != 0u)
        {
            const u32 alt_pass_count =
                walkStepU32(walk_step, offsetof(ApplyWalkStep, alt_table_a));
            if (alt_pass_count > 0u)
            {
                const u32 row_band_count =
                    walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));
                s32 row_cursor =
                    row - static_cast<s32>(alt_pass_count) + 1;
                if (row_cursor >= static_cast<s32>(row_band_count))
                {
                    u32 stream_band = 0u;
                    for (u32 pass_left = alt_pass_count; pass_left > 0u; --pass_left)
                    {
                        applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                            applyCtxHalf(apply_ctx, kApplyBaseCol) +
                            static_cast<u16>(col));
                        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
                            applyCtxHalf(apply_ctx, kApplyBaseRow) +
                            static_cast<u16>(row_cursor) -
                            static_cast<u16>(row_band_count));

                        u32 stream_scratch = decomp::be32(
                            static_cast<uintptr_t>(alt_table_c) + (stream_band << 2));

                        stampStreamCells_(
                            grid,
                            apply_ctx,
                            &stream_scratch,
                            static_cast<s32>(alt_reload_c),
                            archive_image);

                        ++stream_band;
                        if (stream_band >= alt_pass_count)
                            stream_band = 0u;

                        ++row_cursor;
                    }
                }
            }
        }
    }

    const u32 col_span = walkStepU32(walk_step, offsetof(ApplyWalkStep, col_span));
    const u32 row_band_count =
        walkStepU32(walk_step, offsetof(ApplyWalkStep, row_count));

    if (static_cast<u32>(col) + col_span > static_cast<u32>(max_col))
        return;
    if (row < 0)
        return;

    u32 band_index = 0u;
    s32 row_cursor = row;
    while (band_index < row_band_count && row_cursor >= 0)
    {
        applyCtxHalf(apply_ctx, kApplyCursorRow) = static_cast<u16>(
            applyCtxHalf(apply_ctx, kApplyBaseRow) + static_cast<u16>(row_cursor));

        const u32 table_base =
            walkStepU32(walk_step, offsetof(ApplyWalkStep, table_base));
        const u32 row_from_end = row_band_count - band_index;
        const uintptr_t band_ptr =
            static_cast<uintptr_t>(table_base) + (row_from_end << 2);
        u32 stream_pos = decomp::be32(band_ptr - 4u);

        u32 col_offset = 0u;
        while (col_offset < col_span)
        {
            applyCtxHalf(apply_ctx, kApplyCursorCol) = static_cast<u16>(
                applyCtxHalf(apply_ctx, kApplyBaseCol) + static_cast<u16>(col) +
                static_cast<u16>(col_offset));

            stampUnitCell_(
                grid,
                apply_ctx,
                archive_image,
                col_offset,
                0u);

            stream_pos += 3u;
            ++col_offset;
        }
        (void)stream_pos;

        ++band_index;
        --row_cursor;
    }
}