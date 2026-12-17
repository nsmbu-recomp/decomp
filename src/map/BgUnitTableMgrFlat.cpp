#include <map/BgUnitTableMgr.h>

extern "C" uint16_t vm_ld16(uint32_t ea);

// Address: 0x0268E8E0
u16 BgUnitTableMgr::loadLayerBlockGroupSlotHalf_(
    u32 layer, u32 block_group, u32 slot_index) const
{
    u32 slot_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this)) + 0x70u;
    if (layer < 4u)
        slot_ea += layer * 16u;
    if (block_group < 4u)
        slot_ea += block_group * 4u;

    const u32 table_ea = decomp::be32(slot_ea);
    return decomp::be16(table_ea + slot_index * 2u);
}

// Address: 0x0268E914
void* BgUnitTableMgr::resolveUnitStreamPtr_(
    u32 layer, u32 block_group, u32 byte_offset) const
{
    u32 slot_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this)) + 0xB0u;
    if (layer < 4u)
        slot_ea += layer * 16u;
    if (block_group < 4u)
        slot_ea += block_group * 4u;

    const u32 stream_base = decomp::be32(slot_ea);
    return reinterpret_cast<void*>(stream_base + byte_offset);
}

// Address: 0x0268E99C
u16 BgUnitTableMgr::loadFlatUnit_(u32 file, u32 index, u8 layer) const
{
    u32 slot_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this)) + 0x3B0u;
    if (file < 4u)
        slot_ea += file * 12u;
    if (layer < 3u)
        slot_ea += static_cast<u32>(layer) * 4u;

    const u32 mirror_ea = decomp::be32(slot_ea);
    return vm_ld16(mirror_ea + index * 2u);
}