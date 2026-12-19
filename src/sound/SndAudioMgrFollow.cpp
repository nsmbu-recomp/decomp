#include <sound/SndAudioMgr.h>
#include <sound/SndBgmMgr.h>

namespace {

constexpr u32 kSndBgmMgrInstanceEa = 0x101E7CA8u;
constexpr u32 kFollowByteOff = 0x82u;
constexpr u32 kFollowTimer84Off = 0x84u;
constexpr u32 kFollowTimer88Off = 0x88u;
constexpr u32 kHandle44Off = 0x44u;
constexpr u32 kHandle44StopByteOff = 0x80u;
constexpr u32 kHandle48Off = 0x48u;
constexpr u32 kHandle48Byte2BOff = 0x2Bu;
constexpr u32 kHandle48Byte29Off = 0x29u;
constexpr u32 kBgmLabelOff = 0x38u;
constexpr u32 kBgmControlLabelOff = 0x3Cu;
constexpr u32 kBgmVolume40Off = 0x40u;
constexpr u32 kBgmVolume44Off = 0x44u;
constexpr u32 kBgmTrackMaskOff = 0x48u;
constexpr u32 kBcBoundMinXOff = 0x2Cu;
constexpr u32 kBcBoundMaxXOff = 0x30u;
constexpr u32 kBcBoundMinYOff = 0x34u;
constexpr u32 kBcBoundMaxYOff = 0x38u;
constexpr u32 kBcFlag12Off = 0x12u;
constexpr u32 kBcFlag13Off = 0x13u;
constexpr u32 kTrackingWord30Off = 0x30u;
constexpr u32 kTrackingWord28Off = 0x28u;
constexpr u32 kTrackingWord2COff = 0x2Cu;
constexpr u32 kTrackingFlag20Off = 0x20u;
constexpr u32 kTrackingFlag1EOff = 0x1Eu;
constexpr u32 kTrackingFlag1FOff = 0x1Fu;
constexpr u32 kTrackingApplyWord = 0x18u;
constexpr u32 kAreaTaskInstanceEa = 0x101D1598u;
constexpr u32 kGetLoopPosX = 0x024B8034u;
constexpr u32 kLabelDummyEa = 0x1017D788u;
constexpr f32 kBgmResetVolume = 1.0f;
constexpr u8 kBgmResetTrackMask = 1u;

constexpr u32 kResetFollowTimers = 0x029B44BCu;
constexpr u32 kResetBgmMgr = 0x029B839Cu;
constexpr u32 kStopHandle44 = 0x029B44F0u;
constexpr u32 kStopHandle48 = 0x029B4550u;
constexpr u32 kSoundHandleStop = 0x02ACA048u;
constexpr u32 kSoundHandleFade = 0x02ACA9C8u;
constexpr u32 kSoundHandleSetD0 = 0x02ACAF98u;
constexpr u32 kSoundHandleSetCC = 0x02AC9FF4u;
constexpr u32 kFadeHandle48 = 0x029B45C0u;
constexpr u32 kFadeEnableArg = 1u;
constexpr u32 kResetTimersArg = 1u;

u32 selfEa(const SndAudioMgr* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void* guestPtr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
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

// Address: 0x029B44BC
void SndAudioMgr::sub_029B44BC(u32 reset)
{
    const u32 self_ea = selfEa(this);
    if (reset != 0u)
    {
        decomp::be32(self_ea + kFollowTimer84Off) = 0u;
        decomp::be32(self_ea + kFollowTimer88Off) = 0u;
        return;
    }

    if (guestByte(self_ea + kFollowByteOff) == 0u)
        return;

    decomp::be32(self_ea + kFollowTimer84Off) =
        decomp::be32(self_ea + kFollowTimer84Off) + 1u;
}

// Address: 0x029B44F0
bool SndAudioMgr::sub_029B44F0()
{
    const u32 self_ea = selfEa(this);
    const u32 handle = decomp::be32(self_ea + kHandle44Off);
    if (handle == 0u)
        return false;

    decomp::call<void>(kSoundHandleStop, guestPtr(handle), 0u);
    guestByte(self_ea + kHandle44StopByteOff, 0);
    return true;
}

// Address: 0x029B4550
bool SndAudioMgr::sub_029B4550(u32 arg)
{
    const u32 self_ea = selfEa(this);
    guestByte(self_ea + kFollowByteOff, 0);
    guestByte(self_ea + kHandle48Byte2BOff, 0);
    const u32 handle = decomp::be32(self_ea + kHandle48Off);
    if (handle == 0u)
        return false;

    decomp::call<void>(kSoundHandleStop, guestPtr(handle), arg);
    guestByte(self_ea + kHandle48Byte29Off, 0);
    return true;
}

// Address: 0x029B45C0
bool SndAudioMgr::sub_029B45C0(u32 arg)
{
    const u32 self_ea = selfEa(this);
    guestByte(self_ea + kFollowByteOff, 0);
    guestByte(self_ea + kHandle48Byte2BOff, 0);
    u32 handle = decomp::be32(self_ea + kHandle48Off);
    if (handle == 0u)
        return false;

    decomp::call<void>(kSoundHandleFade, guestPtr(handle), kFadeEnableArg, arg);
    handle = decomp::be32(self_ea + kHandle48Off);
    if (handle != 0u)
    {
        decomp::call<void>(kSoundHandleSetD0, guestPtr(handle), 0u);
        handle = decomp::be32(self_ea + kHandle48Off);
        if (handle != 0u)
            decomp::call<void>(kSoundHandleSetCC, guestPtr(handle), 0u);
    }

    guestByte(self_ea + kHandle48Byte29Off, 0);
    return true;
}

// Address: 0x029B4660
void SndAudioMgr::sub_029B4660(u32 arg, u32 flag)
{
    const u32 self_ea = selfEa(this);
    if (flag == 0u)
    {
        decomp::call<void>(kResetFollowTimers, this, kResetTimersArg);
        const u32 bgm = decomp::be32(kSndBgmMgrInstanceEa);
        decomp::call<void>(kResetBgmMgr, guestPtr(bgm));
        guestByte(self_ea + kFollowByteOff, 0);
        decomp::call<void>(kStopHandle44, this);
        decomp::call<void>(kStopHandle48, this, arg);
        return;
    }

    guestByte(self_ea + kFollowByteOff, 0);
    decomp::call<void>(kStopHandle44, this);
    decomp::call<void>(kFadeHandle48, this, arg);
}

// Address: 0x029B839C
void sub_029B839C(SndBgmMgr* bgm)
{
    const u32 bgm_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(bgm));
    guestByte(bgm_ea + kBgmTrackMaskOff, kBgmResetTrackMask);
    decomp::bef32(bgm_ea + kBgmVolume40Off) = kBgmResetVolume;
    decomp::be32(bgm_ea + kBgmLabelOff) = kLabelDummyEa;
    decomp::bef32(bgm_ea + kBgmVolume44Off) = kBgmResetVolume;
    decomp::be32(bgm_ea + kBgmControlLabelOff) = kLabelDummyEa;
}

// Address: 0x029AA18C
void sub_029AA18C(void* self)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    const f32 min_x = decomp::bef32(self_ea + kBcBoundMinXOff);
    const f32 max_x = decomp::bef32(self_ea + kBcBoundMaxXOff);
    if (min_x > max_x)
    {
        decomp::bef32(self_ea + kBcBoundMinXOff) = max_x;
        decomp::bef32(self_ea + kBcBoundMaxXOff) = min_x;
    }

    const f32 min_y = decomp::bef32(self_ea + kBcBoundMinYOff);
    const f32 max_y = decomp::bef32(self_ea + kBcBoundMaxYOff);
    if (min_y > max_y)
    {
        decomp::bef32(self_ea + kBcBoundMinYOff) = max_y;
        decomp::bef32(self_ea + kBcBoundMaxYOff) = min_y;
    }
}

// Address: 0x029AB0A8
void sub_029AB0A8(void* self, u32 flag, f32 x)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    const u32 area_task = decomp::be32(kAreaTaskInstanceEa);
    const f32 loop_x = decomp::call<f32>(kGetLoopPosX, guestPtr(area_task), x);

    const f32 min_x = decomp::bef32(self_ea + kBcBoundMinXOff);
    const f32 max_x = decomp::bef32(self_ea + kBcBoundMaxXOff);
    if (min_x > loop_x)
    {
        decomp::bef32(self_ea + kBcBoundMinXOff) = loop_x;
        if (flag == 0u)
            guestByte(self_ea + kBcFlag12Off, 0);
    }

    if (max_x < loop_x)
    {
        decomp::bef32(self_ea + kBcBoundMaxXOff) = loop_x;
        if (flag == 0u)
            guestByte(self_ea + kBcFlag13Off, 0);
    }
}

// Address: 0x029AF154
void sub_029AF154(void* self)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    if (decomp::be32(self_ea + kTrackingWord30Off) != kTrackingApplyWord)
        return;

    if (decomp::be32(self_ea + kTrackingWord28Off) <= 1u)
    {
        decomp::be32(self_ea + kTrackingWord30Off) = 0u;
        guestByte(self_ea + kTrackingFlag20Off, 1);
        guestByte(self_ea + kTrackingFlag1EOff, 0);
        decomp::be32(self_ea + kTrackingWord2COff) = 0u;
        return;
    }

    guestByte(self_ea + kTrackingFlag1FOff, 1);
}
