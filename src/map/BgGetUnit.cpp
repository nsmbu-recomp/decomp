#include <map/Bg.h>

// Address: 0x02685018
u32 Bg::sub_02685018(u16 x, u16 y, u8 layer, u32 remap)
{
    u16* const unit = decomp::call<u16*>(
        0x02685000u, x, y, static_cast<u32>(layer), nullptr);
    if (unit == nullptr)
        return 0xFFFFu;

    const u32 value = static_cast<u32>(decomp::be16(unit));
    if (remap == 0u)
        return value;
    return decomp::call<u32>(0x0268EEF0u, value);
}

// Address: 0x02685078
u32 Bg::sub_02685078(u16 x, u16 y, u8 layer)
{
    (void)this;

    u32 unit = decomp::call<u32>(
        0x02685018u, x, y, static_cast<u32>(layer), 1u);
    if (unit != 0xFFFFu)
        unit &= 0x3FFu;
    return unit;
}
