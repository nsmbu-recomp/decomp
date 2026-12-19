#include <actor/ActorCreateMgrQueueScroll.h>

#include <map/Bg.h>

namespace {

constexpr u32 kBgInstanceEa = 0x101DAB94u;
constexpr u32 kBgSetUnitCurrentCdFile = 0x026854A8u;
constexpr u8 kScrollSetupLayer = 0u;
constexpr u16 kScrollSetupUnit = 0x64u;

u16 worldFloatToTileCoord(f32 world)
{
    return static_cast<u16>(static_cast<s32>(world));
}

}  // namespace

// Address: 0x020048C8
bool ActorCreateMgr::sub_020048C8(u32 param_0)
{
    return (param_0 >> 24) != 0u;
}

// Address: 0x020048D8
void ActorCreateMgr::sub_020048D8(f32 x, f32 y)
{
    Bg* const bg = reinterpret_cast<Bg*>(
        static_cast<uintptr_t>(decomp::be32(kBgInstanceEa)));
    decomp::call<void>(
        kBgSetUnitCurrentCdFile,
        bg,
        worldFloatToTileCoord(x),
        worldFloatToTileCoord(y),
        kScrollSetupLayer,
        kScrollSetupUnit);
}
