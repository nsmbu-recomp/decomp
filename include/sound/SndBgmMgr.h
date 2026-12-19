#pragma once

#include <heap/seadDisposer.h>

class SndBgmMgr
{
    SEAD_SINGLETON_DISPOSER(SndBgmMgr)

public:
    SndBgmMgr();
    ~SndBgmMgr();

    bool isGameBgm(s32 id);
    const char* getGameBgmID(s32 id);
    const char* getGameControlBgmID(s32 id);

    bool shouldHurryUp();

    // Store the BGM track-volume apply. Writes volume to 0x101E7CC0, fade
    // to 0x101E7CB4 and 0x101E7CB8, and the track mask at 0x101E7CB0
    // shifted left by 1 to 0x101E7CBC. this is unused.
    // Address: 0x029B896C
    void sub_029B896C(u32 fade, f32 volume);

    // Follow-up after the BGM track-volume refresh. Reads the SndSceneMgr
    // byte at +0x1C. When bit 0x04 is set, applies volume 1 through
    // 0x029B896C (fade 0 when follow is 0 or the latch at 0x101E7CC8 is
    // already set; otherwise fade follow and set the latch). When the bit
    // is clear and the latch is set, applies volume 0 with fade follow and
    // clears the latch. If the SndAudioMgr stream handle at +0x48 is live,
    // copies that handle and sets its track volume from the mask at
    // 0x101E7CB0, using follow as the fade and the chosen volume.
    // Address: 0x029B899C
    void sub_029B899C(u32 follow);

    // Refresh BGM track volumes from the SndSceneMgr byte at +0x1C.
    // Returns immediately when mBgmID is STRM_BGM_STAFF_CREDIT. Otherwise
    // copies the SndAudioMgr handles at +0x3C, +0x40, +0x44, and +0x48,
    // sets the selected tracks to volume 1 and the rest to 0, then calls
    // 0x029B899C and stores the final track mask at this+0x48.
    // Address: 0x029B8AD0
    void sub_029B8AD0();

    // Apply the pending SndSceneMgr BGM scene on this manager. When CourseTask
    // player mode at +0x280 is 3, starts the mode-3 BGM path and returns.
    // Otherwise switches on the pending scene byte at SndSceneMgr+0x1B
    // (0, 1, 2, 4, or 8), updates stream labels, then runs the SndSceneMgr
    // follow-up at 0x029C1E14 / 0x029C2EE4 when that gate is set. apply is the
    // flag SndSceneMgr 0x029C2498 passes with the singleton.
    // Address: 0x029B8CF8
    void sub_029B8CF8(u32 apply);

    // ...

private:
    s32         mStreamID;
    const char* mBgmID;
    const char* mControlBgmID;
    u32         mSoundType; // nw::snd::SoundArchive::SoundType
    u32         _20;
    u32         _24;
    u8          _28;
    u8          _29;
    u8          _2A;
    u8          _2B;
    u32         _2C;
    u32         _30;
    u32         _34;
    const char* _38;
    const char* _3c;
    f32         _40;
    f32         _44;
    u8          _48;
    u8          _49;
    u8          _4A;
    u8          _4B;
    u32         _4C;
    u32         _50;
    u32         _54;
    const char* _58;
    u32         _5C;
    s32         _60;
    u32         _64;
    u32         _68;
    u32         _6C;
    f32         _70;

    static const u32 cGameBgmNum = 29;

    struct Bgm
    {
        const char* name;
        u32 _4;
    };
    static_assert(sizeof(Bgm) == 8);

    static const Bgm cGameBgm_Normal[cGameBgmNum + 1];
    static const Bgm cGameBgm_Fast[cGameBgmNum + 1];

    static const Bgm cGameControlBgm_Normal[cGameBgmNum + 1];
    static const Bgm cGameControlBgm_Fast[cGameBgmNum + 1];
};
static_assert(sizeof(SndBgmMgr) == 0x74);
