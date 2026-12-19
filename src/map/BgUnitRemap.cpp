#include <map/BgUnitRemap.h>

namespace {

constexpr u32 kSwitchFlagMgrInstanceEa = 0x101DB06Cu;
constexpr u32 kSwitchFlagMgrPSwitchWordFn = 0x0269D70Cu;
constexpr u32 kSwitchFlagMgrCheckPSwitchFn = 0x0269BF04u;

}  // namespace

// Address: 0x0268EEF0
u32 sub_0268EEF0(u32 unit)
{
    const u32 switch_mgr = decomp::be32(kSwitchFlagMgrInstanceEa);
    if (decomp::call<u32>(kSwitchFlagMgrPSwitchWordFn, switch_mgr) == 0u)
        return unit;
    if (decomp::call<u32>(kSwitchFlagMgrCheckPSwitchFn, switch_mgr, 0u) == 0u)
        return unit;

    if (unit == 0x1Eu)
        return 0x30u;
    if (unit == 0x30u)
        return 0x1Eu;
    if (unit == 0x2Eu)
        return 0x2Fu;
    return unit;
}
