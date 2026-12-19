#pragma once

#include <game/FieldGame.h>

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskMgr.h>

class GamesceneBase;
class StaffCreditScene;
class TimeUp;
class CourseClear;
class ChallengeClear;
class ChallengeFailure;
class ShadowStartMessage;
class ShadowFail;
class ShadowClear;
class ModelPlayStandByScene;
class ChallengeStandByScene;
class MovieFrame;
class DRCmodeWindow;
class SetUpBtn;
class RecordList;
class BaloonGuide;
class ResultFree;
class TitleLayout;
class SkipLayout;
class SpeedUp;
class CoinEditTutorial;
class AttentionScreen;

/// Cafe sead::SafeString (GHS): cstr EA at +0, vtable EA at +4 (not Itanium).
/// Same 8-byte layout for ResMgr::loadCourseResPack arg1; retail vtable 0x100B703C.
struct GuestArchiveName {
    u32 text_ea;
    u32 vtable_ea;
};

/// Formats `unit/%s.szs` or `rdash://unit/%s.szs` from the member name and registers it with ResMgr.
/// A leading `Pa0` keeps the unit path. Any other name checks the apply-flag byte at the object behind `0x101E7D9C`.
// Address: 0x024BD4F8
void registerCourseArchiveFile(GuestArchiveName* name);

// A Wii U pointer is four bytes. A host pointer is wider, so the slot stays a u32.
template <typename T>
struct GuestPtr
{
    u32 addr;
};

// vtbl Address: 0x100B734C
class CourseTask : public sead::CalculateTask
{
    // setInstance_()                               Address: 0x024BCA80
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D15F0
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024BC924
    SEAD_TASK_SINGLETON_DISPOSER(CourseTask)

public:
    static FieldGameData& getActiveGameData()
    { 
        return
            (instance() != nullptr)
                ? *instance()->getGameData()
                : FieldGame::instance()->getGameData();
    }

public:
    // Address: 0x024BCAA0
    CourseTask(const sead::TaskConstructArg& arg);
    // Address: 0x024BC950
    virtual ~CourseTask();

    // Address: 0x024C01DC
    void setSubjectClear();
    // Address: 0x024C01F4
    void setSubjectFail();

    /**
     * @brief Activates the bonus time animation and adds the amount to the clock when it's done.
     * @param player_id Which player's location to display the animation from.
     * @par Address: 0x024C0D20
     */
    void doBonusTime(s8 player_id);

    GamesceneBase* getGamescene()
    {
        return mGamescene;
    }

    // Address: 0x024C0D6C
    bool getGamesceneUnkBool() const;

    FieldGameData* getGameData()
    {
        return &mGameData;
    }

    const FieldGameData* getGameData() const
    {
        return &mGameData;
    }

    FieldPlayerData* getPlayerData(s32 index)
    {
        return &mGameData.getPlayerData(index);
    }

    const FieldPlayerData* getPlayerData(s32 index) const
    {
        return &mGameData.getPlayerData(index);
    }

    FieldGameMode::Mode getGameMode() const
    {
        return mGameData.getGameMode().getMode();
    }

    bool isMiniGame() const
    {
        return mGameData.getGameMode().isMiniGame();
    }

    void incEnemyDown(s32 player_no)
    {
        getPlayerData(player_no)->enemy_down_cnt++;
    }

    u32 getExeFrame() const
    {
        return mExeFrame;
    }

    /**
     * @brief Course-task virtual prepare: syncs CourseInfo and FieldGameData, UI/checkpoint
     *        state, resource packs, and subsystem singletons before course calculate runs.
     * @par Address: 0x024BD86C
     */
    void prepare();

private:
    bool                                mCourseRestart;
    GamesceneBase*                      mGamescene;
    GuestPtr<StaffCreditScene>          mStaffCreditScene;
    GuestPtr<TimeUp>                    mTimeUp;
    GuestPtr<CourseClear>               mCourseClear;
    GuestPtr<ChallengeClear>            mChallengeClear;
    GuestPtr<ChallengeFailure>          mChallengeFailure;
    GuestPtr<ShadowStartMessage>        mShadowStartMessage;
    GuestPtr<ShadowFail>                mShadowFail;
    GuestPtr<ShadowClear>               mShadowClear;
    GuestPtr<ModelPlayStandByScene>     mModelPlayStandByScene;
    GuestPtr<ChallengeStandByScene>     mChallengeStandByScene;
    GuestPtr<MovieFrame>                mMovieFrame;
    GuestPtr<DRCmodeWindow>             mDRCmodeWindow;
    GuestPtr<SetUpBtn>                  mSetUpBtn;
    GuestPtr<RecordList>                mRecordList;
    GuestPtr<BaloonGuide>               mBaloonGuide;
    GuestPtr<ResultFree>                mResultFree;
    GuestPtr<TitleLayout>               mTitleLayout;
    GuestPtr<SkipLayout>                mSkipLayout;
    GuestPtr<SpeedUp>                   mSpeedUp;
    GuestPtr<CoinEditTutorial>          mCoinEditTutorial;
    GuestPtr<AttentionScreen>           mAttentionScreen;
    FieldGameData   mGameData;
    u32             _308[(0x44C - 0x308) / sizeof(u32)];
    u32             mExeFrame;
    u32             _450[(0x5A4 - 0x450) / sizeof(u32)];
};
static_assert(sizeof(CourseTask) == 0x5A4);

/// Returns the 0x984-byte course-file slot for `index` on the holder at `0x101D15E0`.
/// Slots start at `holder+0x10`. An unsigned index of 10 or greater uses slot 0.
/// Area-enter tails call this after the clamped file index from `sub_0200595C`.
// Address: 0x024BC2DC
void* sub_024BC2DC(void* holder, u32 index);
