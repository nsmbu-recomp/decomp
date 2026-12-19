#include <map/SwitchFlagMgr.h>

namespace {

constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kGuestMgrE7d04Ea = 0x101E7D04u;
constexpr u32 kFlagStruct2ResetFloatEa = 0x100E6234u;
constexpr u32 kSub_0269BD70 = 0x0269BD70u;
constexpr u32 kCheckPSwitch = 0x0269BF04u;
constexpr u32 kSub_0269BC5C = 0x0269BC5Cu;
constexpr u32 kSub_0269BC78 = 0x0269BC78u;
constexpr u32 kSub_0269BC50 = 0x0269BC50u;
constexpr u32 kSub_029C2650 = 0x029C2650u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;

u32 selfEa(const SwitchFlagMgr* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

u8 guestByte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void guestByte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void loadSwitchFlag(u32 self_ea, u32* hi, u32* lo)
{
    *hi = decomp::be32(self_ea + 0x10u);
    *lo = decomp::be32(self_ea + 0x14u);
}

void storeSwitchFlag(u32 self_ea, u32 hi, u32 lo)
{
    decomp::be32(self_ea + 0x14u) = lo;
    decomp::be32(self_ea + 0x10u) = hi;
}

void toggleSwitchBit(u32 self_ea, u32 bit)
{
    u32 hi = 0;
    u32 lo = 0;
    loadSwitchFlag(self_ea, &hi, &lo);
    if (bit < 32u)
    {
        const u32 mask = 1u << bit;
        if ((lo & mask) != 0u)
            lo &= ~mask;
        else
            lo |= mask;
    }
    else
    {
        const u32 mask = 1u << (bit - 32u);
        if ((hi & mask) != 0u)
            hi &= ~mask;
        else
            hi |= mask;
    }
    storeSwitchFlag(self_ea, hi, lo);
}

void clearSwitchBit(u32 self_ea, u32 bit)
{
    u32 hi = 0;
    u32 lo = 0;
    loadSwitchFlag(self_ea, &hi, &lo);
    if (bit < 32u)
        lo &= ~(1u << bit);
    else
        hi &= ~(1u << (bit - 32u));
    decomp::be32(self_ea + 0x10u) = hi;
    decomp::be32(self_ea + 0x14u) = lo;
}

void clearFlagStruct1(u32 self_ea, u32 index)
{
    const u32 slot = self_ea + 0x18u + index * 0xCu;
    decomp::be32(slot + 0u) = 0u;
    guestByte(slot + 8u, 0u);
    decomp::be32(slot + 4u) = 0u;
}

void resetFlagStruct2Rows(u32 self_ea)
{
    const f32 reset_value = decomp::bef32(kFlagStruct2ResetFloatEa);
    for (u32 i = 0; i < SwitchFlagMgr::cFlag_Num; ++i)
    {
        const u32 slot = self_ea + 0x318u + i * 0x18u;
        decomp::bef32(slot + 8u) = reset_value;
        guestByte(slot + 0x10u, 0u);
        decomp::be32(slot + 0u) = 0u;
        decomp::be32(slot + 4u) = 0u;
        decomp::bef32(slot + 0xCu) = reset_value;
        guestByte(slot + 0x11u, 0u);
    }
}

void clearAreaLocalFlags(u32 self_ea)
{
    for (u32 i = 0x21u; i < SwitchFlagMgr::cFlag_Num; ++i)
    {
        clearSwitchBit(self_ea, i);
        clearFlagStruct1(self_ea, i);
    }
}

}  // namespace

// Returns the mPSwitchFlag bits selected by type.
// Address: 0x0269BF04
u32 SwitchFlagMgr::checkPSwitch(PSwitchType type)
{
    return mPSwitchFlag & (1u << static_cast<u32>(type));
}

// Clears the P-switch flag word mPSwitchFlag.
// Address: 0x0269BC50
void SwitchFlagMgr::sub_0269BC50()
{
    mPSwitchFlag = 0;
}

// Writes the P-switch timer for type. Types 0-2 write that slot;
// a type of 3 or more writes the first timer slot.
// Address: 0x0269BC5C
void SwitchFlagMgr::sub_0269BC5C(PSwitchType type, s32 timer)
{
    const u32 self_ea = selfEa(this);
    u32 slot = self_ea + 0x92Cu;
    const u32 type_u = static_cast<u32>(type);
    if (type_u < static_cast<u32>(cPSwitchType_Num))
        slot += type_u * 4u;
    decomp::be32(slot) = static_cast<u32>(timer);
}

// Writes the P-switch _920 word for type. Types 0-2 write that slot;
// a type of 3 or more writes the first _920 slot.
// Address: 0x0269BC78
void SwitchFlagMgr::sub_0269BC78(PSwitchType type, u32 value)
{
    const u32 self_ea = selfEa(this);
    u32 slot = self_ea + 0x920u;
    const u32 type_u = static_cast<u32>(type);
    if (type_u < static_cast<u32>(cPSwitchType_Num))
        slot += type_u * 4u;
    decomp::be32(slot) = value;
}

// Course-start reset. Clears the +0x938 byte, zeros mSwitchFlag,
// clears every FlagStruct1 slot, writes 0xFF at +0x918, then clears
// P-switch flags and zeros each P-switch timer and _920 slot.
// Address: 0x0269BC94
void SwitchFlagMgr::sub_0269BC94()
{
    const u32 self_ea = selfEa(this);

    guestByte(self_ea + 0x938u, 0u);
    decomp::be32(self_ea + 0x14u) = 0u;
    decomp::be32(self_ea + 0x10u) = 0u;

    for (u32 i = 0; i < cFlag_Num; ++i)
        clearFlagStruct1(self_ea, i);

    guestByte(self_ea + 0x918u, 0xFFu);
    decomp::call<void>(kSub_0269BC50, self_ea);

    for (u32 type = 0; type < cPSwitchType_Num; ++type)
    {
        decomp::call<void>(kSub_0269BC5C, self_ea, type, 0u);
        decomp::call<void>(kSub_0269BC78, self_ea, type, 0u);
    }
}

// Fresh-enter helper. Applies FlagStruct1 slots whose duration is
// non-zero: clears the slot, sets or clears the matching mSwitchFlag
// bit from the slot flag's low bit, then notifies if any slot changed.
// Address: 0x0269BD70
void SwitchFlagMgr::sub_0269BD70()
{
    const u32 self_ea = selfEa(this);
    bool changed = false;

    for (u32 i = 0; i < cFlag_Num; ++i)
    {
        const u32 slot = self_ea + 0x18u + i * 0xCu;
        if (decomp::be32(slot + 0u) == 0u)
            continue;

        decomp::be32(slot + 0u) = 0u;
        decomp::be32(slot + 4u) = 0u;

        const u8 flag = guestByte(slot + 8u);
        u32 hi = 0;
        u32 lo = 0;
        loadSwitchFlag(self_ea, &hi, &lo);
        if ((flag & 1u) != 0u)
        {
            if (i < 32u)
                lo |= 1u << i;
            else
                hi |= 1u << (i - 32u);
        }
        else
        {
            if (i < 32u)
                lo &= ~(1u << i);
            else
                hi &= ~(1u << (i - 32u));
        }
        storeSwitchFlag(self_ea, hi, lo);
        guestByte(slot + 8u, 0u);
        changed = true;
    }

    if (changed)
    {
        const u32 mgr = decomp::be32(kGuestMgrE7d04Ea);
        decomp::call<void>(kSub_029C2650, mgr, 8u);
    }
}

// Area-enter init. Fresh enter resets FlagStruct2 rows and loads the
// course-file default switch bits; re-enter applies pending flag toggles
// and clears P-switch state, then ORs the file-default high word.
// Address: 0x0269BF18
void SwitchFlagMgr::sub_0269BF18(bool enter_fresh, s32 file_no)
{
    const u32 self_ea = selfEa(this);

    if (enter_fresh)
    {
        decomp::call<void>(kSub_0269BD70, self_ea);
        resetFlagStruct2Rows(self_ea);
    }
    else
    {
        bool changed = false;
        for (u32 i = 0; i < cFlag_Num; ++i)
        {
            const u32 slot = self_ea + 0x18u + i * 0xCu;
            const u8 flag = guestByte(slot + 8u);
            if ((flag & 0x10u) != 0u)
            {
                toggleSwitchBit(self_ea, i);
                clearFlagStruct1(self_ea, i);
                changed = true;
            }
            else if ((flag & 0x08u) != 0u)
            {
                clearFlagStruct1(self_ea, i);
                changed = true;
            }
        }

        for (u32 type = 0; type < cPSwitchType_Num; ++type)
        {
            if (decomp::call<u32>(kCheckPSwitch, self_ea, type) != 0u)
                changed = true;
            decomp::call<void>(kSub_0269BC5C, self_ea, type, 0u);
            decomp::call<void>(kSub_0269BC78, self_ea, type, 0u);
        }

        decomp::call<void>(kSub_0269BC50, self_ea);
        if (changed)
        {
            const u32 mgr = decomp::be32(kGuestMgrE7d04Ea);
            decomp::call<void>(kSub_029C2650, mgr, 8u);
        }
    }

    clearAreaLocalFlags(self_ea);
    guestByte(self_ea + 0x938u, 0u);

    const u32 course_data = decomp::be32(kCourseDataInstanceEa);
    const u32 file_ea = decomp::call<u32>(
        kCourseDataGetFile, course_data, static_cast<u32>(file_no));
    const u32 options_ea = decomp::be32(file_ea + 8u);
    const u32 file_default = decomp::be32(options_ea + 4u);
    if (enter_fresh)
    {
        decomp::be32(self_ea + 0x10u) = file_default;
        decomp::be32(self_ea + 0x14u) = decomp::be32(options_ea + 0u);
    }
    else
    {
        decomp::be32(self_ea + 0x10u) = decomp::be32(self_ea + 0x10u) | file_default;
    }
}

// Returns the P-switch flag word mPSwitchFlag.
// Address: 0x0269D70C
u32 SwitchFlagMgr::sub_0269D70C() const
{
    return mPSwitchFlag;
}
