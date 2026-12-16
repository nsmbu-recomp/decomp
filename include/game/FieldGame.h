#pragma once

#include <game/FieldGameMode.h>
#include <game/FieldPlayerData.h>
#include <game/InfoStats.h>
#include <player/PlayerEnum.h>

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>

class FieldGameData
{
public:
    // Address: 0x024C1B04
    FieldGameData();

    FieldPlayerData& getPlayerData(s32 index)
    {
        return mPlayerData[index];
    }

    const FieldPlayerData& getPlayerData(s32 index) const
    {
        return mPlayerData[index];
    }

    s32 getPlayerCoinNum(s32 index) const
    {
        return mPlayerData[index].coin_cnt;
    }

    void setPlayerCoinNum(s32 index, s32 num)
    {
        mPlayerData[index].coin_cnt = num;
    }

    s32 getCoinNum() const
    {
        return mCoinNum;
    }

    u32 getCurrentScore() const
    {
        return mCurrentScore;
    }

    bool getStarCoinCollection(u32 index) const
    {
        return mCollectedStarCoins[index];
    }

    const FieldGameMode& getGameMode() const
    {
        return mGameMode;
    }

    // Address: 0x024C203C
    void setCoinNum(s32 num);

    // Address: 0x024C2044
    void clearAllPlayerCoinNums();

    // Address: 0x024BAD4C
    void clearCheckPoint();

    // Address: 0x024BADCC
    s32 getCheckPointIndexIfMatches(s32 world_no, s32 course_no) const;

    // Address: 0x024BADF4
    void setCheckPoint(s32 index, u8 entry_c, u8 entry_e, u32 word_at_8, u8 world, u8 course,
                       u8 file, u32 goto_no, const u8* banner);

    // Address: 0x024C1DF0
    s32 sub_024C1DF0(u32 character);

    // Address: 0x024C1E8C
    void sub_024C1E8C(s32 dest_index, s32 src_index);

    // Address: 0x024C1F50
    void sub_024C1F50(void* record_character_words);

    // Address: 0x024C1FC4
    void sub_024C1FC4(u8 record_10, u8 record_11, u8 record_12, u8 record_13);

    // Address: 0x024C2230
    void sub_024C2230(u32 mode_unused);

    InfoStats& getStatsData()
    {
        return mStatsData;
    }

    const InfoStats& getStatsData() const
    {
        return mStatsData;
    }

private:
    u32                 mCheckPoint[0x14 / sizeof(u32)];    // TODO: CheckPoint
    sead::SafeArray<
        FieldPlayerData,
        cPlayerNum
    >                   mPlayerData;
    s32                 mCoinNum;
    u32                 mCurrentScore;
    u8                  _13c;
    sead::SafeArray<
        u8,
        3
    >                   mCollectedStarCoins;
    u8                  mExistingStarCoinsFlag;
    u32                 _144[(0x15C - 0x144) / sizeof(u32)];
    FieldGameMode       mGameMode;
    u32                 _160[(0x1A8 - 0x160) / sizeof(u32)];
    InfoStats           mStatsData;
    bool                _1e0;
};
static_assert(sizeof(FieldGameData) == 0x1E4);

class FieldGame
{
    // createInstance()                             Address: 0x024C2660
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D1604
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024C26F4
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1608
    // SingletonDisposer_::vtbl                     Address: 0x100B7610
    SEAD_SINGLETON_DISPOSER(FieldGame)

public:
    FieldGameData& getGameData()
    {
        return mGameData;
    }

private:
    FieldGameData   mGameData;
};
static_assert(sizeof(FieldGame) == 0x1F4);

// Address: 0x024BAC50
u32 sub_024BAC50(void* storage);
