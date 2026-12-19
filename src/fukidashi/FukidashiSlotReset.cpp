#include <fukidashi/FukidashiSlotReset.h>

namespace {

constexpr u32 kPanePtrBaseOff = 0xEC4u;
constexpr u32 kPaneCount = 24u;
constexpr u32 kPaneFlagOff = 0x44u;
constexpr u8 kPaneVisibleBit = 1u;

constexpr u32 kPlayerWordBaseOff = 0xF74u;
constexpr u32 kPlayerWordCount = 4u;
constexpr u32 kPlayerWordReset = 3u;

constexpr u32 kStateMethodOff = 0x10u;
constexpr u32 kStateIdEa = 0x10213F2Cu;
constexpr u32 kChangeStateMethod = 0x029C4AF0u;

constexpr u32 kActionOff = 0x1774u;
constexpr u32 kPlayerNoOff = 0x1780u;
constexpr u32 kWord178COff = 0x178Cu;
constexpr u32 kFlag1798Off = 0x1798u;
constexpr u32 kFlag1799Off = 0x1799u;
constexpr u32 kVisibleOff = 0x179Au;

constexpr u32 kIdleAction = 0x23u;

u32 ptr_ea(const void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
}

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

void guest_word(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

u8 guest_byte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void guest_byte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x025C8628
void sub_025C8628(void* slot)
{
    const u32 slot_ea = ptr_ea(slot);

    guest_word(slot_ea + kActionOff, kIdleAction);
    guest_word(slot_ea + kWord178COff, 0xFFFFFFFFu);
    guest_byte(slot_ea + kVisibleOff, 0u);
    guest_byte(slot_ea + kFlag1799Off, 0u);
    guest_byte(slot_ea + kFlag1798Off, 0u);

    for (u32 index = 0u; index < kPaneCount; ++index)
    {
        const u32 pane_ea = guest_word(slot_ea + kPanePtrBaseOff + index * 4u);
        guest_byte(pane_ea + kPaneFlagOff, static_cast<u8>(guest_byte(pane_ea + kPaneFlagOff) & ~kPaneVisibleBit));
    }

    const u32 player_no = guest_word(slot_ea + kPlayerNoOff);
    u32 word_ea = slot_ea + kPlayerWordBaseOff;
    if (player_no < kPlayerWordCount)
        word_ea += player_no * 4u;
    guest_word(word_ea, kPlayerWordReset);

    decomp::call<void>(
        kChangeStateMethod, guest_ptr(slot_ea + kStateMethodOff), guest_ptr(kStateIdEa));
}
