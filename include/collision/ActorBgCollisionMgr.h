#pragma once

#include <system/LineNodeMgr.h>

#include <heap/seadDisposer.h>

class BgCollision;

class ActorBgCollisionMgr
{
    // createInstance()                             Address: 0x02192460
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101C9360
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x021931F0
    // SingletonDisposer_::sStaticDisposer          Address: 0x101C9364
    // SingletonDisposer_::vtbl                     Address: 0x100415AC
    SEAD_SINGLETON_DISPOSER(ActorBgCollisionMgr)

public:
    const LineNodeMgr<BgCollision>& getActiveList() const
    {
        return mActiveList;
    }

    // Returns whether bg_collision's active-list node is linked on mActiveList.
    // Address: 0x021924E0
    bool isInActiveList(const BgCollision& bg_collision) const;

    // Links bg_collision onto mActiveList when its active-list node is not
    // already linked, then inserts it into mSolidList when any of the low four
    // hit-type bits are set, otherwise into mCoinList when the unit type
    // is WakuCoin, Coin, or ClearCoin, otherwise into mNonSolidList.
    // Address: 0x0219269C
    void entry(const BgCollision& bg_collision);
    // Unlinks bg_collision from mActiveList when its active-list node is
    // linked, then removes it from mSolidList when any of the low four
    // hit-type bits are set, otherwise from mCoinList when the unit type
    // is WakuCoin, Coin, or ClearCoin, otherwise from mNonSolidList.
    // Address: 0x0219282C
    void release(const BgCollision& bg_collision);

    const LineNodeMgr<BgCollision>& getSolidList() const
    {
        return mSolidList;
    }

    // Returns whether bg_collision's solid-list node is linked on mSolidList.
    // Address: 0x0219251C
    bool isInSolidList(const BgCollision& bg_collision) const;

    // Inserts bg_collision onto mSolidList when its solid node is not linked.
    // Address: 0x02192558
    void sub_02192558(const BgCollision& bg_collision);

    // Unlinks bg_collision from mSolidList when its solid node is linked.
    // Address: 0x02192760
    void sub_02192760(const BgCollision& bg_collision);

    // Unlinks bg_collision from mCoinList when its coin-list node is linked.
    // Address: 0x021927A4
    void sub_021927A4(const BgCollision& bg_collision);

    // Unlinks bg_collision from mNonSolidList when its non-solid node is linked.
    // Address: 0x021927E8
    void sub_021927E8(const BgCollision& bg_collision);

    const LineNodeMgr<BgCollision>& getNonSolidList() const
    {
        return mNonSolidList;
    }

    // Returns whether bg_collision's non-solid-list node is linked on
    // mNonSolidList.
    // Address: 0x0219261C
    bool isInNonSolidList(const BgCollision& bg_collision) const;

    // Inserts bg_collision onto mNonSolidList when its non-solid node is not
    // linked.
    // Address: 0x02192658
    void sub_02192658(const BgCollision& bg_collision);

    const LineNodeMgr<BgCollision>& getCoinList() const
    {
        return mCoinList;
    }

    // Returns whether bg_collision's coin-list node is linked on mCoinList.
    // Address: 0x0219259C
    bool isInCoinList(const BgCollision& bg_collision) const;

    // Inserts bg_collision onto mCoinList when its coin-list node is not linked.
    // Address: 0x021925D8
    void sub_021925D8(const BgCollision& bg_collision);

    const LineNodeMgr<BgCollision>& getPoleList() const
    {
        return mPoleList;
    }

    // Address: 0x02192A9C
    void entryPole(const BgCollision& bg_collision);
    // Address: 0x02192AE0
    void releasePole(const BgCollision& bg_collision);

    // Returns whether bg_collision's touch-DRC no-damage node is linked on
    // mTouchDrcCheckNoDamageList.
    // Address: 0x02192B24
    bool isInTouchDrcCheckNoDamageList(const BgCollision& bg_collision) const;

    // Unlinks bg_collision from mTouchDrcCheckNoDamageList when that node is
    // linked, then removes it from mSolidList when any of the low four flag
    // bits are set, otherwise from mNonSolidList.
    // Address: 0x02192BF4
    void releaseTouchDrcCheckNoDamage(const BgCollision& bg_collision);

private:
    LineNodeMgr<BgCollision>    mActiveList;
    LineNodeMgr<BgCollision>    mSolidList;
    LineNodeMgr<BgCollision>    mNonSolidList;
    LineNodeMgr<BgCollision>    mCoinList;
    LineNodeMgr<BgCollision>    mPoleList;
    LineNodeMgr<BgCollision>    mTouchDrcCheckNoDamageList;
    LineNodeMgr<BgCollision>    mTouchDrcHoldList;
};
static_assert(sizeof(ActorBgCollisionMgr) == 0x64);
