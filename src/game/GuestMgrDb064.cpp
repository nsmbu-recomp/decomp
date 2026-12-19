#include <game/GuestMgrDb064.h>

namespace {

constexpr u32 kWaitTimerOff = 0x28u;
constexpr u32 kNextGotoSetOff = 0x30u;
constexpr u32 kRequestChangeSceneOff = 0x31u;
constexpr u32 kFaderTypeOff = 0x34u;
constexpr u16 kWaitTimerReset = 0xB4u;

u32 selfEa(const Next* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void guestByte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x0269B16C
void sub_0269B16C(Next* self)
{
    const u32 self_ea = selfEa(self);

    decomp::be32(self_ea + kFaderTypeOff) = 0u;
    decomp::be16(self_ea + kWaitTimerOff) = kWaitTimerReset;
    guestByte(self_ea + kRequestChangeSceneOff, 0u);
    guestByte(self_ea + kNextGotoSetOff, 0u);
}
