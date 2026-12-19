#include <game/GuestMgrE7d04.h>

namespace {

constexpr u32 kSub_029C2360 = 0x029C2360u;
constexpr u32 kSub_029C238C = 0x029C238Cu;
constexpr u32 kSub_029C23C0 = 0x029C23C0u;
constexpr u32 kSub_029C2498 = 0x029C2498u;
constexpr u32 kSub_029B8AD0 = 0x029B8AD0u;
constexpr u32 kSub_029B8CF8 = 0x029B8CF8u;
constexpr u32 kSub_029B4660 = 0x029B4660u;
constexpr u32 kSndAudioMgrInstanceEa = 0x101E7C84u;
constexpr u32 kSndBgmMgrInstanceEa = 0x101E7CA8u;
constexpr u32 kAudioFollowArg = 0x0Au;
constexpr u32 kAudioFollowFlag = 1u;
constexpr u32 kApplyFlagObjectEa = 0x101E7D9Cu;
constexpr u32 kApplyFlagByteOff = 0x11u;
constexpr u32 kFlagSkipWhenApply = 0x10u;
constexpr u32 kFlagRefreshBgmMask = 0x600u;
constexpr u32 kAppliedBgmByteOff = 0x1Au;
constexpr u32 kPendingBgmByteOff = 0x1Bu;
constexpr u32 kPendingBgmRefreshBit = 0x08u;
constexpr u32 kSceneWordOff = 0x14u;
constexpr s32 kSceneWordGateA = 0x11;
constexpr s32 kSceneWordGateB = 0x18;
constexpr u32 kFlagGateMax = 0x1002u;
constexpr u32 kBgmStreamIdOff = 0x10u;
constexpr s32 kBgmStreamGateA = 0x16;
constexpr s32 kBgmStreamGateB = 0x10;
constexpr u32 kFlagPassBgmGate = 1u;
constexpr u32 kFlagHalfOff = 0x18u;
constexpr u32 kFlagHighOrOneOff = 0x1Cu;
constexpr u32 kFlagBit4ByteOff = 0x34u;
constexpr u16 kFlagLowMask = 0xEFu;
constexpr u16 kFlagActiveBit = 1u;
constexpr s32 kFlagPendingFour = 4;
constexpr u32 kSceneFlagByteOff = 0x2Cu;
constexpr u8 kSceneFlagBitsExceptLow = 0xFEu;

u32 selfEa(const SndSceneMgr* self)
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

}  // namespace

// Address: 0x029C2650
void sub_029C2650(SndSceneMgr* self, u32 flags)
{
    if (decomp::call<u32>(kSub_029C2360, self, flags) == 0u)
        return;
    if (decomp::call<u32>(kSub_029C238C, self, flags) == 0u)
        return;

    decomp::call<void>(kSub_029C23C0, self, flags, 0u);

    const u32 apply_obj = decomp::be32(kApplyFlagObjectEa);
    if (guestByte(apply_obj + kApplyFlagByteOff) != 0u && flags == kFlagSkipWhenApply)
        return;

    if ((flags & kFlagRefreshBgmMask) != 0u)
    {
        const u32 bgm = decomp::be32(kSndBgmMgrInstanceEa);
        decomp::call<void>(kSub_029B8AD0, reinterpret_cast<void*>(static_cast<uintptr_t>(bgm)));
        return;
    }

    decomp::call<void>(kSub_029C2498, self);
}

// Address: 0x029C2498
void sub_029C2498(SndSceneMgr* self)
{
    const u32 self_ea = selfEa(self);
    const s8 applied = static_cast<s8>(guestByte(self_ea + kAppliedBgmByteOff));
    const s8 pending = static_cast<s8>(guestByte(self_ea + kPendingBgmByteOff));

    if (applied != pending)
    {
        const u32 apply_obj = decomp::be32(kApplyFlagObjectEa);
        const u32 bgm = decomp::be32(kSndBgmMgrInstanceEa);
        u32 bgm_arg = 0u;
        if (guestByte(apply_obj + kApplyFlagByteOff) != 0u && applied != -1)
            bgm_arg = 1u;
        decomp::call<void>(
            kSub_029B8CF8,
            reinterpret_cast<void*>(static_cast<uintptr_t>(bgm)),
            bgm_arg);
        guestByte(self_ea + kAppliedBgmByteOff, guestByte(self_ea + kPendingBgmByteOff));
        return;
    }

    if ((guestByte(self_ea + kPendingBgmByteOff) & kPendingBgmRefreshBit) != 0u)
    {
        const u32 bgm = decomp::be32(kSndBgmMgrInstanceEa);
        decomp::call<void>(
            kSub_029B8CF8,
            reinterpret_cast<void*>(static_cast<uintptr_t>(bgm)),
            0u);
    }
}

// Address: 0x029C2360
u32 sub_029C2360(SndSceneMgr* self, u32 flags)
{
    const s32 scene = static_cast<s32>(decomp::be32(selfEa(self) + kSceneWordOff));
    if (scene != kSceneWordGateA && scene != kSceneWordGateB)
        return 0u;
    if (flags >= kFlagGateMax)
        return 0u;
    return 1u;
}

// Address: 0x029C238C
u32 sub_029C238C(SndSceneMgr* self, u32 flags)
{
    (void)self;
    const u32 bgm = decomp::be32(kSndBgmMgrInstanceEa);
    const s32 stream = static_cast<s32>(decomp::be32(bgm + kBgmStreamIdOff));
    if (stream != kBgmStreamGateA && stream != kBgmStreamGateB)
        return 1u;
    if (flags == kFlagPassBgmGate)
        return 1u;
    return 0u;
}

// Address: 0x029C23C0
void sub_029C23C0(SndSceneMgr* self, u32 flags, u32 set)
{
    const u32 self_ea = selfEa(self);
    const u16 current = decomp::be16(self_ea + kFlagHalfOff);
    const u16 old_masked = static_cast<u16>(current & kFlagLowMask);

    u16 next;
    if (set != 0u)
        next = static_cast<u16>(current | static_cast<u16>(flags));
    else
        next = static_cast<u16>(current & static_cast<u16>(~flags));

    if ((next & kFlagActiveBit) == 0u)
    {
        guestByte(self_ea + kAppliedBgmByteOff, static_cast<u8>(-1));
        guestByte(self_ea + kPendingBgmByteOff, 0u);
        guestByte(self_ea + kFlagHighOrOneOff, 0u);
        decomp::be16(self_ea + kFlagHalfOff) = 0u;
        return;
    }

    const u16 new_masked = static_cast<u16>(next & kFlagLowMask);
    decomp::be16(self_ea + kFlagHalfOff) = next;
    guestByte(self_ea + kFlagBit4ByteOff, static_cast<u8>((next >> 4) & 1u));

    if (old_masked != new_masked)
    {
        for (s32 bit = 7; bit >= 0; --bit)
        {
            if ((static_cast<s32>(new_masked) >> bit) == 1)
            {
                guestByte(self_ea + kPendingBgmByteOff, static_cast<u8>(1u << bit));
                break;
            }
        }

        if (static_cast<s32>(flags) == kFlagPendingFour && set != 0u &&
            guestByte(self_ea + kPendingBgmByteOff) == kPendingBgmRefreshBit)
        {
            guestByte(self_ea + kPendingBgmByteOff, static_cast<u8>(kFlagPendingFour));
        }
    }

    const u16 stored = decomp::be16(self_ea + kFlagHalfOff);
    guestByte(
        self_ea + kFlagHighOrOneOff,
        static_cast<u8>(((stored >> 8) & 0xFFu) | 1u));
}

// Address: 0x029C1E14
u32 sub_029C1E14(SndSceneMgr* self)
{
    const u8 flags = guestByte(selfEa(self) + kSceneFlagByteOff);
    if ((flags & kSceneFlagBitsExceptLow) != 0u)
        return 1u;
    return 0u;
}

// Address: 0x029C2EE4
void sub_029C2EE4(SndSceneMgr* self)
{
    (void)self;
    const u32 audio = decomp::be32(kSndAudioMgrInstanceEa);
    decomp::call<void>(
        kSub_029B4660,
        reinterpret_cast<void*>(static_cast<uintptr_t>(audio)),
        kAudioFollowArg,
        kAudioFollowFlag);
}
