#pragma once

class BgUnitTableMgr
{
public:
    // Course prepare: clear tables, load per-file grids/resources, build layer grids.
    // Address: 0x0268E888
    s32 initialize(u32 param);

    // Zero-init guest table slots at +0x3B0 (4 files × 3 layers) via heap helper `0x29F18DC`.
    // Address: 0x0268E16C
    void clearTables_(u32 param);

    // Per-course-file grid metadata from `CourseData::getFile` image base (+0 / +0x20 / +0x40 / +0x60).
    // Address: 0x0268E224
    void loadCourseGridMeta_();

    // Binds course-archive unit members into guest tables at +0x10 / +0x70 / +0xB0 (4 files).
    // Address: 0x0268E3C8
    void bindUnitArchives_();

    // Per-file resource table at +0x10 → per-layer `BgUnitGrid` roots at +0x40 (4 files × 3 layers).
    // Address: 0x0268E734
    void buildLayerGrids_(u32 param);

    // Per-file bound unit-archive pointer at guest offset 0x10 (4 files × 3 layers; same strides/clamps as `getGrid`).
    // Address: 0x0268E944
    void* getBoundUnitArchive_(u32 file, u8 layer) const;

    // Per-file table at guest offset 0x40: 4 files × 3 layer pointers (0xC stride).
    // Address: 0x0268E970
    void* getGrid(u32 file, u8 layer) const;

    // Layer archive index table at guest offset 0x70: halfword at `slot_index` within the `(layer, block_group)` resident slot (`0x10` / `0x4` strides, PPC clamps).
    // Address: 0x0268E8E0
    u16 loadLayerBlockGroupSlotHalf_(u32 layer, u32 block_group, u32 slot_index) const;

    // Layer unit-stream resident base at guest offset 0xB0: pointer for `(layer, block_group)` plus `byte_offset` (`0x10` / `0x4` strides, PPC clamps).
    // Address: 0x0268E914
    void* resolveUnitStreamPtr_(u32 layer, u32 block_group, u32 byte_offset) const;

    // Reads one unit halfword from the flat mirror heap at guest offset 0x3B0 (same slot indexing as `clearTables_`).
    // Address: 0x0268E99C
    u16 loadFlatUnit_(u32 file, u32 index, u8 layer) const;

    // Writes one unit halfword into the flat mirror heap at guest offset 0x3B0 (same slot indexing as `clearTables_`).
    // Address: 0x0268E9D0
    void storeFlatUnit_(u32 file, u32 index, u8 layer, u16 value);
};