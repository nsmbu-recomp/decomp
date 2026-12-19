#include <game/GuestMgrD2e00.h>

namespace {

constexpr u32 kFlagByteOff = 0xA2Du;
constexpr u32 kMainGameInstanceEa = 0x101E7D7Cu;
constexpr u32 kMainGameSinglePlayerDrcOff = 0x14u;

constexpr u32 kSub_02510C44 = 0x02510C44u;
constexpr u32 kVPADStopMotor = 0x02B05430u;
constexpr u32 kWPADControlMotor = 0x02B05F58u;
constexpr u32 kPadStopCount = 4u;

u32 mgr_ea(const void* mgr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
}

u8 guest_byte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void guest_byte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

u8 flag_mask(u32 bit)
{
    const u32 shift = bit & 0x3Fu;
    if (shift >= 32u)
        return 0u;
    return static_cast<u8>(1u << shift);
}

}  // namespace

// Address: 0x025113B8
void sub_025113B8(void* mgr, u32 bit, u32 enable)
{
    const u32 self_ea = mgr_ea(mgr);
    const u8 mask = flag_mask(bit);
    u8 flags = guest_byte(self_ea + kFlagByteOff);

    if (enable == 0u)
    {
        guest_byte(self_ea + kFlagByteOff, static_cast<u8>(flags & static_cast<u8>(~mask)));
        return;
    }

    guest_byte(self_ea + kFlagByteOff, static_cast<u8>(flags | mask));

    for (u32 index = 0u; index < kPadStopCount; ++index)
        decomp::call<void>(kSub_02510C44, mgr, index);

    const u32 main_game_ea = guest_word(kMainGameInstanceEa);
    if (guest_byte(main_game_ea + kMainGameSinglePlayerDrcOff) != 0u)
        decomp::call<void>(kVPADStopMotor, 0u);
}

// Address: 0x02510C44
void sub_02510C44(void* mgr, u32 index)
{
    (void)mgr;
    if (index == 0u)
    {
        const u32 main_game_ea = guest_word(kMainGameInstanceEa);
        if (guest_byte(main_game_ea + kMainGameSinglePlayerDrcOff) != 0u)
            return;
    }

    decomp::call<void>(kWPADControlMotor, index, 0u);
}
