#pragma once

#include <sound/AudAudioMgr.h>
#include <sound/SndItemID.h>

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundHandle.h>

class AudAudioPlayer;
class SndBgmMgr;

// vtbl Address: 0x1017C814
class SndAudioMgr : public AudAudioMgr
{
    // sInstance    Address: 0x101E7C84
    SEAD_SINGLETON_DISPOSER(SndAudioMgr)

public:
    struct Arg;

public:
    // Address: 0x029B41AC
    virtual void initialize(const Arg& arg);
    // Address: 0x029B4FFC
    virtual void calc();
    // Address: Deleted
    virtual void vf1C();
    // Address: 0x029B6B10
    virtual bool startSoundImpl(nw::snd::SoundHandle* handle, const char* label);
    // ...

    // Address: 0x029B3BA8
    nw::snd::SoundArchive* getSoundArchive();

    // Address: 0x029B3D8C
    bool isSndPlaying(const char* label);

    // Address: 0x029B54C0
    bool startSystemSe(const char* label, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN);

    // Address: 0x029B5434
    bool startSound(nw::snd::SoundHandle* handle, const char* label, nw::snd::OutputLine line_flag = nw::snd::OUTPUT_LINE_MAIN);

    // Address: 0x029B5934
    void startDrcTouchSound(const sead::Vector2f& world_pos, u32 type);

    // Address: 0x029B1BD0
    AudAudioPlayer* getAudioPlayer();

    // Address: 0x029B7548
    bool loadData(SndItemID item_id);

    // Address: 0x029B554C
    void setSoundOutputLine(nw::snd::SoundHandle* handle);

    // When reset is nonzero, stores 0 in the follow timer words at
    // +0x84 and +0x88. When reset is 0, increments the word at +0x84
    // only if the follow byte at +0x82 is set. sub_029B4660 calls this
    // with 1 when its follow flag is clear.
    // Address: 0x029B44BC
    void sub_029B44BC(u32 reset);

    // Stops the sound handle at +0x44. Returns 0 when that handle is
    // null. Otherwise stops it through guest 0x02ACA048 with arg 0,
    // clears the byte at +0x80, and returns 1. SndAudioMgr::sub_029B4660
    // calls this.
    // Address: 0x029B44F0
    bool sub_029B44F0();

    // Stops the sound handle at +0x48. Clears the bytes at +0x82 and
    // +0x2B, then returns 0 when that handle is null. Otherwise stops
    // it through guest 0x02ACA048 with arg, clears the byte at +0x29,
    // and returns 1. SndAudioMgr::sub_029B4660 calls this with arg.
    // Address: 0x029B4550
    bool sub_029B4550(u32 arg);

    // Fades the sound handle at +0x48. Clears the bytes at +0x82 and
    // +0x2B, then returns 0 when that handle is null. Otherwise fades
    // it through guest 0x02ACA9C8 with arg 1 and the caller fade
    // value, then while the handle stays live may call guest
    // 0x02ACAF98 and 0x02AC9FF4 with arg 0, clears the byte at +0x29,
    // and returns 1. SndAudioMgr::sub_029B4660 calls this with arg
    // when its flag is set.
    // Address: 0x029B45C0
    bool sub_029B45C0(u32 arg);

    // Scene follow-up on this SndAudioMgr. When flag is 0, resets the
    // timer words at +0x84 and +0x88, resets the SndBgmMgr singleton at
    // 0x101E7CA8, clears the byte at +0x82, stops the handle at +0x44,
    // then stops the handle at +0x48 with arg. When flag is nonzero,
    // clears +0x82, stops +0x44, and stops +0x48 through the fade path
    // with arg. Scene follow-up 0x029C2EE4 calls this with 10 and 1.
    // Address: 0x029B4660
    void sub_029B4660(u32 arg, u32 flag);
private:
    u32 _28[(0x3D0 - 0x28) / sizeof(u32)];
};
static_assert(sizeof(SndAudioMgr) == 0x3D4, "SndAudioMgr size mismatch");

// Reset one SndBgmMgr. Stores the SE_DUMMY label at 0x1017D788 in the
// BGM and control label words at +0x38 and +0x3c, 1.0f in the floats at
// +0x40 and +0x44, and 1 in the track-mask byte at +0x48.
// SndAudioMgr::sub_029B4660 calls this on the singleton at 0x101E7CA8
// when its follow flag is clear.
// Address: 0x029B839C
void sub_029B839C(SndBgmMgr* bgm);

// Sorts the Bc bound floats so +0x2C is at most +0x30 and +0x34 is at
// most +0x38. Swaps the pair at +0x2C and +0x30 when +0x2C is greater,
// then swaps the pair at +0x34 and +0x38 when +0x34 is greater. Bc
// finish init 0x029AB164 always calls this after the bound updates.
// Address: 0x029AA18C
void sub_029AA18C(void* self);

// Expands the Bc X bounds to include a looped X. Loads AreaTask from
// 0x101D1598, wraps x through AreaTask::getLoopPosX, then lowers the
// min bound at +0x2C when the wrapped X is smaller and raises the max
// bound at +0x30 when the wrapped X is larger. When flag is 0, a min
// update also clears the byte at +0x12 and a max update clears the
// byte at +0x13. AreaTask at 0x101D1598 must already be live. Bc
// finish init 0x029AB164 calls this for each live player and for each
// ring-0 float.
// Address: 0x029AB0A8
void sub_029AB0A8(void* self, u32 flag, f32 x);

// Applies TrackingMgr config when the word at +0x30 is 0x18. Returns
// immediately when that word is any other value. When the word at
// +0x28 is at most 1, clears +0x30, writes 1 to the byte at +0x20,
// clears the byte at +0x1E and the word at +0x2C, and returns.
// Otherwise writes 1 to the byte at +0x1F. BgScrollMgr::initialize
// 0x029A641C calls this on mTrackingMgr when the config manager flag
// is set.
// Address: 0x029AF154
void sub_029AF154(void* self);
