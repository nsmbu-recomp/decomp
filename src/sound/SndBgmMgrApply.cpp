#include <sound/SndBgmMgr.h>

namespace {

constexpr u32 kCourseTaskInstanceEa = 0x101D15F0u;
constexpr u32 kCourseTimerInstanceEa = 0x101D15F4u;
constexpr u32 kSndAudioMgrInstanceEa = 0x101E7C84u;
constexpr u32 kSndSceneMgrInstanceEa = 0x101E7D04u;
constexpr u32 kMainGameInstanceEa = 0x101E7D7Cu;
constexpr u32 kApplyFlagObjectEa = 0x101E7D9Cu;

constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr s32 kCourseTaskPlayerModeSpecial = 3;
constexpr u32 kApplyFlagByteOff = 0x11u;
constexpr u32 kPendingBgmByteOff = 0x1Bu;
constexpr u32 kMainGameSaveByteOff = 0x21DFAu;
constexpr u32 kSndAudioMgrHandleOff = 0x40u;
constexpr u32 kStreamIdOff = 0x10u;
constexpr u32 kLabelWordOff = 0x28u;
constexpr u32 kSoundPeriodOff = 0x2Cu;
constexpr u32 kBgmLabelOff = 0x38u;
constexpr u32 kControlLabelOff = 0x3Cu;
constexpr u32 kStreamLabelOff = 0x58u;
constexpr u32 kTrackMaskOff = 0x48u;
constexpr u32 kSceneTrackByteOff = 0x1Cu;
constexpr u32 kAudioHandle3COff = 0x3Cu;
constexpr u32 kAudioHandle40Off = 0x40u;
constexpr u32 kAudioHandle44Off = 0x44u;
constexpr u32 kAudioHandle48Off = 0x48u;
constexpr u32 kRefreshFrameSize = 0x48u;
constexpr u32 kHandleSlot08 = 0x08u;
constexpr u32 kHandleSlot0C = 0x0Cu;
constexpr u32 kHandleSlot10 = 0x10u;
constexpr u32 kHandleSlot14 = 0x14u;
constexpr u32 kPlayValueGate = 0x60u;
constexpr u32 kTrackFadeFrames = 5u;
constexpr u32 kTrackFollowArg = 0x14u;
constexpr u32 kTrackBitClear = 0x8u;
constexpr u32 kFollowFrameSize = 0x20u;
constexpr u32 kFollowHandleSlot = 0x08u;
constexpr u32 kSceneTrackBit = 0x04u;
constexpr u32 kTrackFollowMaskEa = 0x101E7CB0u;
constexpr u32 kTrackFollowFadeEa = 0x101E7CB4u;
constexpr u32 kTrackFollowFadeCopyEa = 0x101E7CB8u;
constexpr u32 kTrackFollowShiftedMaskEa = 0x101E7CBCu;
constexpr u32 kTrackFollowVolumeEa = 0x101E7CC0u;
constexpr u32 kTrackFollowLatchEa = 0x101E7CC8u;

constexpr u32 kLabelStaffCreditEa = 0x1017D7A4u;
constexpr u32 kLabelMinigameEa = 0x1017D7BCu;
constexpr u32 kLabelHurryUpEa = 0x1017D7D0u;
constexpr u32 kLabelSwitchEa = 0x1017D7E0u;
constexpr u32 kLabelStarEa = 0x1017D7F0u;
constexpr u32 kLabelDummySeEa = 0x1017D800u;
constexpr u32 kLabelDummyStrmEa = 0x1017D80Cu;
constexpr u32 kLabelStarFastEa = 0x1017D81Cu;

constexpr u32 kStartMode3Bgm = 0x029B85C8u;
constexpr u32 kStopBgm = 0x029B80F4u;
constexpr u32 kSetAudioMode = 0x029B757Cu;
constexpr u32 kSetBgmPlayer = 0x029B857Cu;
constexpr u32 kIsSndPlaying = 0x029B3D8Cu;
constexpr u32 kStopHurryUpSe = 0x029B6468u;
constexpr u32 kStopStreamPlayer = 0x029B51B4u;
constexpr u32 kReleaseHandle = 0x02ADDFACu;
constexpr u32 kRefreshBgm = 0x029B8AD0u;
constexpr u32 kApplyTrackFollow = 0x029B899Cu;
constexpr u32 kApplyTrackVolume = 0x029B896Cu;
constexpr u32 kCopySeqHandle = 0x02AD1880u;
constexpr u32 kDestroySeqHandle = 0x02AD199Cu;
constexpr u32 kCopyStreamHandle = 0x02AE0E48u;
constexpr u32 kDestroyStreamHandle = 0x02AE0F64u;
constexpr u32 kSoundPlayValue = 0x02AD0F7Cu;
constexpr u32 kSetSeqTrackVolume = 0x02AD0F98u;
constexpr u32 kSetStreamTrackVolume = 0x02AE0940u;
constexpr u32 kStartDummyStream = 0x029B6D28u;
constexpr u32 kStartStream = 0x029B6DD8u;
constexpr u32 kShouldUseStarFast = 0x029B83D8u;
constexpr u32 kGetSoundArchive = 0x029B3BA8u;
constexpr u32 kGetItemId = 0x02AD6988u;
constexpr u32 kGetSoundType = 0x02AD6998u;
constexpr u32 kPeriodFromSoundType = 0x029BBB28u;
constexpr u32 kApplyStreamPeriod = 0x029B3F80u;
constexpr u32 kCourseTimerSeconds = 0x024C1384u;
constexpr u32 kSceneFollowGate = 0x029C1E14u;
constexpr u32 kSceneFollowApply = 0x029C2EE4u;

constexpr u32 kMode3StreamId = 0x1Bu;
constexpr u32 kMode3Param = 0x01000215u;
constexpr u32 kMode3AudioMode = 0x21u;
constexpr s32 kStreamHurryA = 0x0D;
constexpr s32 kStreamHurryB = 0x1A;
constexpr s32 kStreamSkipA = 0x0F;
constexpr s32 kStreamSkipB = 0x11;
constexpr s32 kTimerSkipSeconds = 0x64;
constexpr u32 kSoundTypeMask = 0x3FFu;

u32 selfEa(const SndBgmMgr* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void* guestPtr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u32 guestWord(u32 ea)
{
    return decomp::be32(ea);
}

void guestWord(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

u8 guestByte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void guestByte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

bool guestStrEq(u32 left, u32 right)
{
    for (;;)
    {
        const u8 a = guestByte(left);
        const u8 b = guestByte(right);
        if (a != b)
            return false;
        if (a == 0u)
            return true;
        left += 1u;
        right += 1u;
    }
}

void copyHandle(u32 dest_ea, u32 src_ea, u32 ctor)
{
    decomp::call<void>(ctor, guestPtr(dest_ea), guestPtr(src_ea));
}

void setSeqTrackVolume(u32 sound_ea, u32 tracks, f32 volume)
{
    decomp::call<void>(kSetSeqTrackVolume, guestPtr(sound_ea), tracks, volume);
}

void setStreamTrackVolume(u32 sound_ea, u32 tracks, u32 fade, f32 volume)
{
    decomp::call<void>(kSetStreamTrackVolume, guestPtr(sound_ea), tracks, fade, volume);
}

void* guestObject(u32 instance_ea)
{
    return guestPtr(guestWord(instance_ea));
}

void sceneFollowUp()
{
    void* scene = guestObject(kSndSceneMgrInstanceEa);
    if (decomp::call<u32>(kSceneFollowGate, scene) == 0u)
        return;
    decomp::call<void>(kSceneFollowApply, scene);
}

void storeStreamPeriod(u32 self_ea, void* audio, u32 label_ea)
{
    void* archive = reinterpret_cast<void*>(
        static_cast<uintptr_t>(decomp::call<u32>(kGetSoundArchive, audio)));
    const u32 item_id = decomp::call<u32>(kGetItemId, archive, guestPtr(label_ea));
    archive = reinterpret_cast<void*>(
        static_cast<uintptr_t>(decomp::call<u32>(kGetSoundArchive, audio)));
    const u32 sound_type = decomp::call<u32>(kGetSoundType, archive, item_id) & kSoundTypeMask;
    guestWord(self_ea + kSoundPeriodOff, decomp::call<u32>(kPeriodFromSoundType, sound_type));
}

void applyStarStream(u32 self_ea, SndBgmMgr* self, void* audio, u32 label_ea, bool start_stream)
{
    if (start_stream)
        decomp::call<void>(kStartStream, audio, guestPtr(label_ea));

    guestWord(self_ea + kBgmLabelOff, label_ea);
    guestWord(self_ea + kLabelWordOff, 0u);
    guestWord(self_ea + kStreamLabelOff, label_ea);
    storeStreamPeriod(self_ea, audio, label_ea);
    guestWord(self_ea + kControlLabelOff, kLabelDummySeEa);
    decomp::call<void>(kRefreshBgm, self);
    decomp::call<void>(kApplyStreamPeriod, audio);
}

}  // namespace

// Address: 0x029B8AD0
void SndBgmMgr::sub_029B8AD0()
{
    const u32 self_ea = selfEa(this);
    if (guestStrEq(guestWord(self_ea + 0x14u), kLabelStaffCreditEa))
        return;

    const u32 frame_sp = decomp::guest_gpr(1) - kRefreshFrameSize;
    u32 audio_ea = guestWord(kSndAudioMgrInstanceEa);
    copyHandle(frame_sp + kHandleSlot0C, audio_ea + kAudioHandle48Off, kCopyStreamHandle);
    audio_ea = guestWord(kSndAudioMgrInstanceEa);
    copyHandle(frame_sp + kHandleSlot10, audio_ea + kAudioHandle40Off, kCopySeqHandle);
    audio_ea = guestWord(kSndAudioMgrInstanceEa);
    copyHandle(frame_sp + kHandleSlot08, audio_ea + kAudioHandle3COff, kCopySeqHandle);
    audio_ea = guestWord(kSndAudioMgrInstanceEa);
    copyHandle(frame_sp + kHandleSlot14, audio_ea + kAudioHandle44Off, kCopySeqHandle);

    u32 fade = kTrackFadeFrames;
    u32 follow = kTrackFollowArg;
    const u32 sound_3c = guestWord(frame_sp + kHandleSlot08);
    if (sound_3c == 0u ||
        decomp::call<u32>(kSoundPlayValue, guestPtr(sound_3c)) < kPlayValueGate)
    {
        fade = 0u;
        follow = 0u;
    }

    u32 track_mask = guestByte(guestWord(kSndSceneMgrInstanceEa) + kSceneTrackByteOff);
    u32 sound_40 = guestWord(frame_sp + kHandleSlot10);
    if (sound_40 != 0u)
    {
        track_mask <<= 1;
        setSeqTrackVolume(sound_40, track_mask, 1.0f);
        sound_40 = guestWord(frame_sp + kHandleSlot10);
        if (sound_40 != 0u)
            setSeqTrackVolume(sound_40, ~track_mask, 0.0f);
    }

    u32 sound_48 = guestWord(frame_sp + kHandleSlot0C);
    if (sound_48 != 0u)
    {
        setStreamTrackVolume(sound_48, track_mask, fade, 1.0f);
        sound_48 = guestWord(frame_sp + kHandleSlot0C);
        if (sound_48 != 0u)
            setStreamTrackVolume(sound_48, ~track_mask, fade, 0.0f);
    }

    u32 sound_seq = guestWord(frame_sp + kHandleSlot08);
    if (sound_seq != 0u)
    {
        if (!guestStrEq(guestWord(self_ea + 0x14u), kLabelMinigameEa))
            track_mask <<= 1;
        track_mask &= ~kTrackBitClear;
        setSeqTrackVolume(sound_seq, track_mask, 1.0f);
        sound_seq = guestWord(frame_sp + kHandleSlot08);
        if (sound_seq != 0u)
            setSeqTrackVolume(sound_seq, ~track_mask, 0.0f);
    }

    decomp::call<void>(kApplyTrackFollow, this, follow);
    guestByte(self_ea + kTrackMaskOff, static_cast<u8>(track_mask));
    decomp::call<void>(kDestroySeqHandle, guestPtr(frame_sp + kHandleSlot14));
    decomp::call<void>(kDestroySeqHandle, guestPtr(frame_sp + kHandleSlot08));
    decomp::call<void>(kDestroySeqHandle, guestPtr(frame_sp + kHandleSlot10));
    decomp::call<void>(kDestroyStreamHandle, guestPtr(frame_sp + kHandleSlot0C));
}

// Address: 0x029B8CF8
void SndBgmMgr::sub_029B8CF8(u32 apply)
{
    const u32 self_ea = selfEa(this);
    const u32 course_task = guestWord(kCourseTaskInstanceEa);
    if (static_cast<s32>(guestWord(course_task + kCourseTaskPlayerModeOff)) == kCourseTaskPlayerModeSpecial)
    {
        decomp::call<void>(kStartMode3Bgm, this, kMode3StreamId, kMode3Param);
        decomp::call<void>(kStopBgm, this, 0u);
        decomp::call<void>(kSetAudioMode, guestObject(kSndAudioMgrInstanceEa), kMode3AudioMode);
        return;
    }

    void* scene = guestObject(kSndSceneMgrInstanceEa);
    const u8 pending = guestByte(
        static_cast<u32>(reinterpret_cast<uintptr_t>(scene)) + kPendingBgmByteOff);
    void* audio = guestObject(kSndAudioMgrInstanceEa);

    if (pending == 0u)
    {
        decomp::call<void>(kSetBgmPlayer, this, 1u);
        const s32 stream_id = static_cast<s32>(guestWord(self_ea + kStreamIdOff));
        if (stream_id != kStreamHurryA && stream_id != kStreamHurryB)
        {
            if (decomp::call<u32>(kIsSndPlaying, audio, guestPtr(kLabelHurryUpEa)) != 0u)
                decomp::call<void>(kStopHurryUpSe, audio, 1u);
        }
        guestWord(self_ea + kBgmLabelOff, kLabelDummySeEa);
        guestWord(self_ea + kStreamLabelOff, 0u);
        guestWord(self_ea + kControlLabelOff, kLabelDummySeEa);
    }
    else if (pending == 1u)
    {
        const u32 apply_obj = guestWord(kApplyFlagObjectEa);
        bool skip_case = false;
        if (guestByte(apply_obj + kApplyFlagByteOff) != 0u && apply == 0u)
        {
            const s32 stream_id = static_cast<s32>(guestWord(self_ea + kStreamIdOff));
            if (stream_id != kStreamSkipA && stream_id != kStreamSkipB)
            {
                const u32 main_game = guestWord(kMainGameInstanceEa);
                if (guestByte(main_game + kMainGameSaveByteOff) == 0u)
                {
                    const u32 timer = guestWord(kCourseTimerInstanceEa);
                    if (static_cast<s32>(decomp::call<u32>(kCourseTimerSeconds, guestPtr(timer))) ==
                        kTimerSkipSeconds)
                    {
                        skip_case = true;
                    }
                }
            }
        }

        if (!skip_case)
        {
            decomp::call<void>(kStopStreamPlayer, audio, 0xFu);
            decomp::call<void>(
                kReleaseHandle,
                guestPtr(static_cast<u32>(reinterpret_cast<uintptr_t>(audio)) + kSndAudioMgrHandleOff));
            decomp::call<void>(kStopBgm, this, 0u);
            decomp::call<void>(kRefreshBgm, this);
        }
    }
    else if (pending == 2u)
    {
        decomp::call<void>(kSetBgmPlayer, this, 0u);
        decomp::call<void>(kStartDummyStream, audio, guestPtr(kLabelDummyStrmEa));
        guestWord(self_ea + kBgmLabelOff, kLabelDummySeEa);
        guestWord(self_ea + kStreamLabelOff, kLabelDummyStrmEa);
        guestWord(self_ea + kControlLabelOff, kLabelDummySeEa);
    }
    else if (pending == 4u)
    {
        decomp::call<void>(kSetBgmPlayer, this, 1u);
        if (decomp::call<u32>(kShouldUseStarFast, this) != 0u)
        {
            const u32 apply_obj = guestWord(kApplyFlagObjectEa);
            bool start_stream = true;
            if (guestByte(apply_obj + kApplyFlagByteOff) != 0u)
            {
                const u32 timer = guestWord(kCourseTimerInstanceEa);
                if (static_cast<s32>(decomp::call<u32>(kCourseTimerSeconds, guestPtr(timer))) ==
                    kTimerSkipSeconds)
                {
                    const u32 main_game = guestWord(kMainGameInstanceEa);
                    if (guestByte(main_game + kMainGameSaveByteOff) == 0u)
                        start_stream = false;
                }
            }
            applyStarStream(self_ea, this, audio, kLabelStarFastEa, start_stream);
        }
        else
        {
            applyStarStream(self_ea, this, audio, kLabelStarEa, true);
        }
    }
    else if (pending == 8u)
    {
        decomp::call<void>(kSetBgmPlayer, this, 0xFu);
        decomp::call<void>(kStartStream, audio, guestPtr(kLabelSwitchEa));
        guestWord(self_ea + kLabelWordOff, 0u);
        guestWord(self_ea + kBgmLabelOff, kLabelSwitchEa);
        guestWord(self_ea + kControlLabelOff, kLabelDummySeEa);
        guestWord(self_ea + kStreamLabelOff, kLabelSwitchEa);
        storeStreamPeriod(self_ea, audio, kLabelSwitchEa);
        decomp::call<void>(kApplyStreamPeriod, audio);
    }

    sceneFollowUp();
}

// Address: 0x029B899C
void SndBgmMgr::sub_029B899C(u32 follow)
{
    const u32 scene = guestWord(kSndSceneMgrInstanceEa);
    const u8 scene_tracks = guestByte(scene + kSceneTrackByteOff);
    f32 volume = 0.0f;
    if ((scene_tracks & kSceneTrackBit) != 0u)
    {
        volume = 1.0f;
        if (follow != 0u && guestByte(kTrackFollowLatchEa) == 0u)
        {
            decomp::call<void>(kApplyTrackVolume, this, follow, volume);
            guestByte(kTrackFollowLatchEa, 1u);
        }
        else
        {
            decomp::call<void>(kApplyTrackVolume, this, 0u, volume);
        }
    }
    else if (guestByte(kTrackFollowLatchEa) != 0u)
    {
        decomp::call<void>(kApplyTrackVolume, this, follow, volume);
        guestByte(kTrackFollowLatchEa, 0u);
    }

    const u32 audio_ea = guestWord(kSndAudioMgrInstanceEa);
    if (guestWord(audio_ea + kAudioHandle48Off) == 0u)
        return;

    const u32 frame_sp = decomp::guest_gpr(1) - kFollowFrameSize;
    copyHandle(frame_sp + kFollowHandleSlot, audio_ea + kAudioHandle48Off, kCopyStreamHandle);
    const u32 sound = guestWord(frame_sp + kFollowHandleSlot);
    if (sound != 0u)
        setStreamTrackVolume(sound, guestWord(kTrackFollowMaskEa), follow, volume);
    decomp::call<void>(kDestroyStreamHandle, guestPtr(frame_sp + kFollowHandleSlot));
}

// Address: 0x029B896C
void SndBgmMgr::sub_029B896C(u32 fade, f32 volume)
{
    const u32 track_mask = guestWord(kTrackFollowMaskEa);
    decomp::bef32(kTrackFollowVolumeEa) = volume;
    guestWord(kTrackFollowFadeEa, fade);
    guestWord(kTrackFollowFadeCopyEa, fade);
    guestWord(kTrackFollowShiftedMaskEa, track_mask << 1);
}
