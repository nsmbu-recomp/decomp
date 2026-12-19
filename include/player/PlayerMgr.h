#pragma once

#include <player/PlayerHIO_Air.h>
#include <player/PlayerHIO_Anm.h>
#include <player/PlayerHIO_ChibiYoshi.h>
#include <player/PlayerHIO_FlyMusa.h>
#include <player/PlayerHIO_General.h>
#include <player/PlayerHIO_Gravity.h>
#include <player/PlayerHIO_Speed.h>
#include <player/PlayerHIO_Turn.h>

#include <container/seadRingBuffer.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>

class FieldGameData;
class PlayerBase;
class PlayerObject;
class Yoshi;
struct NextGoto;

class PlayerMgr
{
    // sInstance    Address: 0x101E6994
    SEAD_SINGLETON_DISPOSER(PlayerMgr)

public:
    enum RDashPhysicsType
    {
        cRDashPhysics_Luigi = 0,
        cRDashPhysics_Mario
    };
    static_assert(sizeof(RDashPhysicsType) == 4, "PlayerMgr::RDashPhysicsType size mismatch");

public:
    PlayerObject* getPlayerObject(s32 player_no)
    {
        return mPlayerObject[player_no];
    }

    PlayerObject* getPlayerObject2(s32 player_no)
    {
        return mPlayerObject2[player_no];
    }

    bool isPlayerActive(s32 player_no)
    {
        return mActPlayerInfo.isOnBit(player_no);
    }

    s32 getNum()
    {
        return mActPlayerInfo.countOnBit();
    }

    void addNum(s32 player_no)
    {
        mActPlayerInfo.setBit(player_no);
    }

    void decNum(s32 player_no)
    {
        mActPlayerInfo.resetBit(player_no);
    }

    void setDemoWaitFlgDisable()
    {
        mDemoWaitFlgDisable.makeAllOne();
    }

    void resetDemoWaitFlgDisable()
    {
        mDemoWaitFlgDisable.makeAllZero();
    }

    bool isDemoWaitFlgDisable(s32 player_no)
    {
        return mDemoWaitFlgDisable.isOnBit(player_no);
    }

    void setPauseDisable(s32 player_no)
    {
        mPauseDisable.setBit(player_no);
    }

    void setPauseEnable(s32 player_no)
    {
        mPauseDisable.resetBit(player_no);
    }

    bool isPauseDisable(s32 player_no)
    {
        return mPauseDisable.isOnBit(player_no);
    }

    bool isDisablePlayerInstrument() const
    {
        return mDisablePlayerInstrument;
    }

    bool isCreateBalloon(s32 player_no)
    {
        return mCreateBalloonFlag.isOnBit(player_no);
    }

    void setAllBalloon()
    {
        mAllBalloon = true;
    }

    bool isAllBalloon() const
    {
        return mAllBalloon;
    }

    void setCannonJump(s32 player_no)
    {
        mCannonJumpFlag.setBit(player_no);
    }

    void resetCannonJump(s32 player_no)
    {
        mCannonJumpFlag.resetBit(player_no);
    }

    s32 getCannonJumpTimer() const
    {
        return mCannonJumpTimer;
    }

    void onNextGotoBlock(s32 player_no)
    {
        mPlayerNextGotoBlockInfo.setBit(player_no);
    }

    s32 getNumNextGotoBlock()
    {
        return mPlayerNextGotoBlockInfo.countOnBit();
    }

    bool isNormalCourse();

    /// Returns the control player for @p player_no. When @p player_no is below 4, reads the player pointer at @c this+0x20 plus that index; otherwise reads slot 0. Returns null when that slot is empty. When the slot is live, may replace the pointer with the actor returned by 0x02959D5C if that call is non-null.
    // Address: 0x02917D58
    PlayerBase* getCtrlPlayer(s32 player_no);

    /// Updates @c mPlayerObject / @c mPlayerObject2 (@c +0x20 / @c +0x30) and @c PlayerPosTable::registerPlayer_ (Address: 0x02917FD8).
    void setPlayer(s32 player_no, PlayerObject* player_obj);
    /// Clears the mirrored arrays and @c PlayerPosTable::unregisterPlayer_ (Address: 0x02918028).
    void resetPlayer(s32 player_no);

    bool isAcceptQuake(s32 player_no);

    s32 getNumInGame();

    s32 getEntryNum();

    FieldGameData* getGameData();

    bool isEnableStopOutDokanOther(s32 player_no);

    bool isCourseInStar(s32 player_no);

    void setSubjectClear();

    void setHipAttackQuake(s32 type, s32 player_no, bool ext);

    s32 getCoinNumMin();

    // Address: 0x02918144
    s32 getYoshiNum();

    /// Prepares player state for an area enter: maybe clears the next-goto mask, resets demo and related managers, places players from the course file, and zeros balloon, cannon, and special-type fields.
    // Address: 0x02917C94
    void sub_02917C94(s32 file_no, s32 next_goto);

    /// Resets each live control player and clears the course-out player index.
    // Address: 0x02917DCC
    void sub_02917DCC();

    /// On a staff-credit course, finds the NextGoto whose type matches @p player_no's character and writes that entrance into @p pos and @p dir. Leaves both unchanged when the course is not staff-credit, the slot is empty, the file has no NextGoto entries, or no entrance matches. CourseInfo at 0x101D18EC, CourseData at 0x101DB048, and the apply-flag object behind 0x101E7D9C must already be live.
    // Address: 0x0291721C
    void sub_0291721C(sead::Vector3f* pos, u32* dir, s32 file_no, s32 player_no);

    /// Returns 1 when CourseInfo reports the special-course predicate and course file @p file_no has four distinct @c mp_spawn_flag bits on both Ambush and Ambush_ChibiYoshi NextGoto entries; otherwise 0. CourseInfo at 0x101D18EC and CourseData at 0x101DB048 must already be live. @c this is unused.
    // Address: 0x02917350
    s32 sub_02917350(s32 file_no);

    /// Finds the first NextGoto of @p type whose @c mp_spawn_flag includes @p player_no, writes that entrance into @p pos and facing into @p dir, then shifts @p pos.x by the inner-gap spacing for this player's rank among create-flagged slots that share those spawn bits. Returns 1 on a match and 0 when course file @p file_no has no such entrance. CourseData at 0x101DB048 must already be live.
    // Address: 0x02917484
    s32 sub_02917484(sead::Vector3f* pos, u32* dir, s32 file_no, s32 player_no, u32 type);

    /// Finds the first NextGoto of type Normal_26 on course file @p file_no, writes that entrance into @p pos and facing into @p dir. Leaves both unchanged when the file has no such entrance. CourseData at 0x101DB048 must already be live. @c this is unused.
    // Address: 0x0291762C
    void sub_0291762C(sead::Vector3f* pos, u32* dir, s32 file_no);

    /// Places each live player from the course-file NextGoto for @p file_no and @p next_goto: writes the entrance into @c mPlayerSetPos, then creates players for staff-credit, title, a simple enter type, or a Normal/CheckPoint/Fall/Ambush/27 balloon-and-spread layout.
    // Address: 0x029176D4
    void sub_029176D4(s32 file_no, s32 next_goto);

private:
    PlayerHIO_General       mPlayerHIO_General;
    PlayerHIO_Speed         mPlayerHIO_Speed;
    PlayerHIO_Air           mPlayerHIO_Air;
    PlayerHIO_Turn          mPlayerHIO_Turn;
    PlayerHIO_Gravity       mPlayerHIO_Gravity;
    u8                      mPlayerHIO_Jump;        // TODO
    u8                      mPlayerHIO_Swim;        // TODO
    PlayerHIO_Anm           mPlayerHIO_Anm;
    u8                      mPlayerHIO_Propel;      // TODO
    u8                      mPlayerHIO_Penguin;     // TODO
    PlayerHIO_FlyMusa       mPlayerHIO_FlyMusa;
    PlayerHIO_ChibiYoshi    mPlayerHIO_ChibiYoshi;
    u8                      mPlayerHIO_Yoshi;       // TODO
    u8                      mPlayerHIO_Totten;      // TODO
    sead::SafeArray<
        PlayerObject*,
        cPlayerNum
    >                       mPlayerObject;
    sead::SafeArray<
        PlayerObject*,
        cPlayerNum
    >                       mPlayerObject2;     // Idk why
    sead::BitFlag8          mCreateFlag;
    sead::BitFlag16         mActPlayerInfo;
    sead::FixedRingBuffer<
        Yoshi*,
        cPlayerNum
    >                       mYoshi;
    sead::FixedRingBuffer<
        Yoshi*,
        cPlayerNum
    >                       mYoshi2;
    u32                     _84;
    u8                      _88;
    sead::BitFlag32         mDemoWaitFlgDisable;
    sead::BitFlag32         mPauseDisable;
    bool                    mDisablePlayerInstrument;
    sead::BitFlag32         mCreateBalloonFlag;
    bool                    mAllBalloon;
    sead::BitFlag8          mCannonJumpFlag;
    s32                     mCannonJumpTimer;
    sead::BitFlag16         mBgmState;
    u32                     _a8;
    s32                     mPreFanfareTimer;
    bool                    mOdaiClear;
    u8                      _b1;
    s32                     mHpDpSpecialType;
    s32                     mCoinMaxNum;
    sead::Vector3f          mPlayerSetPos;
    sead::BitFlag16         mPlayerNextGotoBlockInfo;
    sead::BitFlag16         _ca;
    RDashPhysicsType        mRDashPhysics;
};
static_assert(sizeof(PlayerMgr) == 0xD0);

/// When @p player has the ride-Yoshi status bit in the word at @c +0x49C, looks up the ActorUniqueID at @c +0x21D4 through ActorMgr's ActorPtrCache, lazy-inits Yoshi RTTI, and returns that actor if it derives from Yoshi; otherwise null. ActorMgr at 0x101C30C8 must already be live. @c PlayerMgr::getCtrlPlayer calls this with the live player pointer.
// Address: 0x02959D5C
Yoshi* sub_02959D5C(PlayerBase* player);

/// Converts a course-file NextGoto into a player spawn position: adds the per-type offset to the entrance x/y, flips y, and writes z as 0.
// Address: 0x02917190
void sub_02917190(sead::Vector3f* pos, const NextGoto* next_goto);

/// Returns true when @p course_no is 0x1F through 0x21 or 0x36 through 0x38; otherwise false.
// Address: 0x024D38BC
bool sub_024D38BC(u32 course_no);

/// Applies a demo state on the PlayerDemoMgr object at @p demo_mgr: runs StateMethod::changeStateMethod on the StateMethod at +0x20 with @p state_id, stores @p sub_index at +0x34, and zeros the word at +0x38. PlayerDemoMgr reset at 0x0290C9EC calls this with the manager, a name pointer, and 0.
// Address: 0x0290C688
void sub_0290C688(void* demo_mgr, void* state_id, u32 sub_index);

/// Rebuilds the PlayerDemoMgr demo-number ring at +0x178: drains the course-out list at +0x158 into that ring, randomly inserts each remaining active player from PlayerMgr, copies the ring into the backup at +0x198, clears the course-out list, and writes the front demo number to +0x1B8. Each insert calls InputMgr random getU32 at 0x02A13780, and the 16-byte ring storage is copied with memcpy at 0x02B082A8. PlayerDemoMgr reset at 0x0290C9EC calls this on the manager after it zeros later fields. PlayerMgr at 0x101E6994 and InputMgr at 0x101D2DF8 must already be live.
// Address: 0x0290C6D0
void sub_0290C6D0(void* demo_mgr);

/// Stores 1 in the byte at +0x19 of the EventGoalActorStop object at @p event. PlayerDemoMgr reset at 0x0290C9EC calls this on the pointer at demo_mgr+0x1D4 even when that pointer is null; this function does not check for null.
// Address: 0x024AA838
void sub_024AA838(void* event);

/// Zeros the words at +0x18 and +0x14 of the guest manager object at @p mgr and returns. PlayerMgr::sub_02917C94 calls this on the instance pointer at 0x101E2264.
// Address: 0x029110B8
void sub_029110B8(void* mgr);

/// Resets the PlayerDemoMgr object at @p demo_mgr: applies the idle demo state from the name at 0x1022A80C, drains the circular lists at +0x40 and +0x88 by unlinking each node and returning the owner at node-4 to that list's free head, zeros later demo fields, writes 0.0 into the goal-position floats, then runs 0x0290C6D0 on the manager and 0x024AA838 on the object pointer at +0x1D4. That last call is made even when the pointer is null.
// Address: 0x0290C9EC
void sub_0290C9EC(void* demo_mgr);
