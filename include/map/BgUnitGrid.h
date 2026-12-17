#pragma once

// Per-layer grid root: resolve a tile (x, y) to a guest u16 cell pointer.

struct BgUnitGrid
{
    // Address: 0x02695844
    static void* create(void* archive_image, u32 file, u32 layer);

    // Address: 0x026958D0
    static s32 getBlockKey(void* grid, u16 x, u16 y);

    // Address: 0x02695900
    static u16* getUnitPtr(void* grid, u16 x, u16 y, s32* block_idx = nullptr);

    // Phase 2b helpers verified via tools/verify (mkunit invokes these bodies directly).
    // Optional `operator new` root (`0x2420`) and PPC `addic`-gated side news; tags file/layer on the grid root.
    // Address: 0x026952A4
    static void* setupCreateBuffers_(void* grid, u32 file, u32 layer);

    // Clears four parse-tail dword slots at grid +0x2408 to `0xFFFFFFFF` before archive walk.
    // Address: 0x02695334
    static void clearParseDwordSlots_(void* grid);

    // Fills `0x800` block keys at grid +0x404 with `-1`, zeros `0x101` block-root pointers at grid base, clears block count at +0x2404.
    // Address: 0x02695374
    static void clearParseBlockTables_(void* grid);

    // One coarse block: record block-key → alloc index, heap `0x200` unit cells via `0x29F18DC`, default-fill with unit `0xA` encoding.
    // Address: 0x026953C4
    static void allocBlockUnitBuffer_(void* grid, u32 block_index, void* archive_image);

    // For each coarse `0x800` block region, pre-allocates unit buffers when AreaData bounds overlap.
    // Address: 0x02695468
    static void prepAreaBlockBuffers_(void* grid, void* archive_image);

    // Reset block-key / block-pointer tables and pre-size blocks from course AreaData before archive walk.
    // Address: 0x02695650
    static void initParseArchive_(void* grid, void* archive_image);

    // Walk bound archive index stream in `archive_image`; fill grid block keys (+0x404) and unit slots.
    // Address: 0x02695678
    static void walkArchiveImage_(void* grid, void* bound_archive, void* archive_image);

    // Archive image → block/slot tables consumed by getBlockKey / getUnitPtr.
    // Address: 0x026957D0
    static void parseArchive_(void* grid, void* archive_image, u32 file, u32 layer);

    // Packed unit-stream prefix → three apply-layer slots (head / stride / repeat), then ctx heads.
    // Address: 0x02697934
    static void initApplyLayerSlots_(
        void* layer_slots_out, void* layer_slots, void* apply_ctx);

    // Second apply-stream pass: layer slot heads → stream indices per repeat row and layer reset.
    // Address: 0x02697A48
    static void wireApplyLayerSlots_(void* layer_slots, void* apply_ctx);

    // Apply cursor col/row → coarse block index, optional alloc, apply +0xC0A alloc index and +0xC1E sub-cell offset (`0xFFFF` when out of range).
    // Address: 0x02695998
    static void ensureApplyBlockBuffer_(
        void* grid, void* apply_ctx, void* archive_image);

    // Resolve pending unit u16 into apply +0xC10 from remap key +0xC22 table or unit-stream index (little-endian pair).
    // Address: 0x02695A80
    static void loadPendingUnitHalfword_(
        void* grid, void* apply_ctx, u32 stream_index);

    // One apply cell: load pending unit from stream index, ensure block buffer, write grid u16 when in bounds.
    // Address: 0x02695B5C
    static void stampUnitCell_(
        void* grid,
        void* apply_ctx,
        void* archive_image,
        u32 stream_index,
        u32 layered_commit);

    // Layered pre-commit col-axis neighbor probe: left/right unit at apply cursor row, then PRNG stream-mix into pending `+0xC10` until distinct from both neighbors.
    // Address: 0x02697EF4
    static void probeLayeredNeighborCol_(void* grid, void* apply_ctx);

    // Layered pre-commit row-axis neighbor probe: up/down unit at apply cursor col, then PRNG stream-mix into pending `+0xC10` until distinct from both neighbors.
    // Address: 0x02697FF0
    static void probeLayeredNeighborRow_(void* grid, void* apply_ctx);

    // Layered pre-commit both-axis neighbor probe: up to four cardinal `getUnitPtr` neighbors at apply cursor col/row, then PRNG stream-mix into pending `+0xC10` until distinct from all sampled neighbors.
    // Address: 0x026980EC
    static void probeLayeredNeighborBoth_(void* grid, void* apply_ctx);

    // Layered apply pre-commit: walk mode `+0xC06` and stream index `+0xC08` choose neighbor unit probes or PRNG stream-mix bump into pending `+0xC10` before remap.
    // Address: 0x026982D0
    static void precommitLayeredApply_(void* grid, void* apply_ctx);

    // Commit apply pending u16 at +0xC10 into the resolved block buffer (+0xC0A/+0xC1E); layered_commit runs pre-commit and remap rewrite paths.
    // Address: 0x02698454
    static void commitApplyUnitHalfword_(
        void* grid, void* apply_ctx, u32 layered_commit);

    // After remap probe: when flat mirror and nibble scratch share bits at apply cursor tile, map remap index through guest table `0x100E54AC` and store encoded pending u16 at +0xC10.
    // Address: 0x02695AC4
    static void rewriteLayeredPendingUnit_(
        void* grid, void* apply_ctx, u32 remap_index);

    // Positive full-row fill: stamp across `fill_width` from stream `[stream_start, stream_end)` with row-tag opcode `4`.
    // Address: 0x02695BDC
    static void stampStreamRowForward_(
        void* grid,
        void* apply_ctx,
        s32 fill_width,
        void* archive_image,
        u32 stream_start,
        u32 stream_end);

    // Negative `fill_width` full-row fill: stamp across `-fill_width` from stream `(stream_start, stream_end]` walking backward with row-tag opcode `4`.
    // Address: 0x02695E00
    static void stampStreamRowReverse_(
        void* grid,
        void* apply_ctx,
        s32 fill_width,
        void* archive_image,
        u32 stream_end,
        u32 stream_start);

    // Segmented row fill when triplet and tag bounds differ: plain stamps to `triplet_bound`, layered wrap through `[triplet_bound, tag_bound)`, trailing plain from `tag_bound`; restores apply col `+0xC0C` (caller bumps row).
    // Address: 0x02696018
    static void stampStreamSegmented_(
        void* grid,
        void* apply_ctx,
        s32 fill_width,
        void* archive_image,
        u32 triplet_bound,
        u32 tag_bound,
        u32 stream_end,
        u32 stream_start);

    // One apply row: scan unit-stream from `*stream_cursor` through triplet/tag bounds, stamp cells.
    // Address: 0x0269616C
    static void stampStreamCells_(
        void* grid,
        void* apply_ctx,
        u32* stream_cursor_ptr,
        s32 fill_width,
        void* archive_image);

    // Walk mode `2`/`3` row stamp: advance stream index to the next `0xFE`, repeat cell stamp across columns.
    // Address: 0x02696268
    static void stampStreamCellsMode23_(
        void* grid,
        void* apply_ctx,
        u32* stream_cursor_ptr,
        s32 fill_width,
        void* archive_image);

    // Light unit-stream opcode (`0x40` flag): skip preamble, seed cursors, row-band stream tile fills.
    // Address: 0x02697548
    static void finishApplyStreamLight_(
        void* grid, void* apply_ctx, void* archive_image, u32 stream_pos);

    // Heavy unit-stream finish (`0xFF` path): seed cursors from base col/row, fill every row band.
    // Address: 0x026977AC
    static void finishApplyStreamHeavy_(
        void* grid, void* apply_ctx, void* archive_image, u32 stream_pos);

    // Light/stream opcode dispatch (`lead & 0x80` set); tailcalls finish helpers.
    // Address: 0x026978EC
    static void applyArchiveRecordStreamEntry_(
        void* grid, void* apply_ctx, void* archive_image);

    // Packed opcode dispatch (`lead & 0x80` clear); layer-slot setup + tile writers.
    // Address: 0x02697B2C
    static void applyArchiveRecordPackedEntry_(
        void* grid, void* apply_ctx, void* archive_image);

    // Unit-stream opcodes for one archive index record → grid block keys and unit cells.
    // Address: 0x02697EDC
    static void applyArchiveRecord_(void* grid, void* apply_ctx, void* archive_image);

    // Packed apply opcode `0x80` tile writer: row bands, forward span fill, left-edge pass.
    // Address: 0x0269631C
    static void applyPackedTileWriter80_(
        void* grid, void* apply_ctx, s32 col, s32 row, void* walk_step, void* archive_image);

    // Packed apply opcode `0x81` tile writer: row bands (right-to-left stamp), trailing span fill, right-edge pass.
    // Address: 0x0269657C
    static void applyPackedTileWriter81_(
        void* grid, void* apply_ctx, s32 col, s32 row, void* walk_step, void* archive_image);

    // Packed apply opcode `0x82` tile writer: row bands upward, forward span fill, left-edge pass.
    // Address: 0x02696810
    static void applyPackedTileWriter82_(
        void* grid, void* apply_ctx, s32 col, s32 row, void* walk_step, void* archive_image);

    // Packed apply opcode `0x83` tile writer: row bands upward (right-to-left stamp), trailing span fill, right-edge pass.
    // Address: 0x02696A7C
    static void applyPackedTileWriter83_(
        void* grid, void* apply_ctx, s32 col, s32 row, void* walk_step, void* archive_image);

    // Packed apply opcode `0x90` tile writer: left-edge stream pass, row-band stamp with `row - row_count` indexing, right-edge stream when `col + col_span >= max_col`.
    // Address: 0x02696D1C
    static void applyPackedTileWriter90_(
        void* grid, void* apply_ctx, s32 col, s32 row, void* walk_step, void* archive_image);

    // Packed apply opcode `0x91` tile writer: row-band right-to-left span stamp with forward band indices, left-edge stream via `walk_step+0xC` when `col + alt_reload_c <= max_col`.
    // Address: 0x02696F64
    static void applyPackedTileWriter91_(
        void* grid, void* apply_ctx, s32 col, s32 row, void* walk_step, void* archive_image);

    // Packed apply opcode `0x92` tile writer: row-band right-to-left span stamp when span fits max col, left-edge `0x0269616C` via `walk_step+0xC`, right-edge stream via `walk_step+0x18`.
    // Address: 0x02697130
    static void applyPackedTileWriter92_(
        void* grid, void* apply_ctx, s32 col, s32 row, void* walk_step, void* archive_image);

    // Packed apply opcode `0x93` tile writer: optional `0x0269616C` via `walk_step+0xC` when `col + alt_reload_c` fits max col and row is deep enough, then forward span `0x02695B5C` stamps with row stepping down per band.
    // Address: 0x026973AC
    static void applyPackedTileWriter93_(
        void* grid, void* apply_ctx, s32 col, s32 row, void* walk_step, void* archive_image);
};