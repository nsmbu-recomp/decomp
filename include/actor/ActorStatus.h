#pragma once

#include <heap/seadDisposer.h>

class ActorStatus
{
    // createInstance()                             Address: 0x0200C154
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101C30D0
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0200C1D4
    // SingletonDisposer_::sStaticDisposer          Address: 0x101C30D4
    // SingletonDisposer_::vtbl                     Address: 0x100012F4
    SEAD_SINGLETON_DISPOSER(ActorStatus)

public:
    void incKuribo()
    {
        mKuriboNum++;
    }

    void decKuribo()
    {
        mKuriboNum--;
    }

    void validateKuriboNum()
    {
        if (mKuriboNum < 0)
            mKuriboNum = 0;
    }

    void incKakibo()
    {
        mKakiboNum++;
    }

    void decKakibo()
    {
        mKakiboNum--;
    }

    void validateKakiboNum()
    {
        if (mKakiboNum < 0)
            mKakiboNum = 0;
    }

    s32 getQuakeComboCount() const
    {
        return mQuakeComboCount;
    }

    // Resets area-enter ActorStatus state: spawn X, counters, slot tables,
    // 32 records at +0x11C, and the live list at +0x3C8. Calls 0x0200B7E8,
    // unlinks each list node through 0x029F1A70, then 0x0200BA58.
    // AreaTask::prepare calls this on the singleton at 0x101C30D0.
    // Address: 0x0200BC34
    void initialize();

    // Clears the words at +0xC8 and +0xCC. ActorStatus::initialize calls this
    // before it unlinks the live list at +0x3C8.
    // Address: 0x0200B7E8
    void sub_0200B7E8();

    // Zeros the 16-byte table at +0x9E0. ActorStatus::initialize calls this
    // after it unlinks the live list at +0x3C8.
    // Address: 0x0200BA58
    void sub_0200BA58();

    // Address: 0x0200B904
    void incQuakeComboCount(s32 = 0);

protected:
    u32 _10[(0xAC - 0x10) / sizeof(u32)];
    s32 mKuriboNum;
    s32 mKakiboNum;
    u32 _b4[(0xF0 - 0xB4) / sizeof(u32)];
    s32 mQuakeComboCount;
    u32 _f4[(0x9F4 - 0xF4) / sizeof(u32)];
};
static_assert(sizeof(ActorStatus) == 0x9F4);

// Unlinks a doubly-linked list node: splices the previous and next
// neighbors when those pointers are set, then clears both of this
// node's links. ActorStatus::initialize calls this on each live node
// of the list at +0x3C8.
// Address: 0x029F1A70
void sub_029F1A70(void* node);
