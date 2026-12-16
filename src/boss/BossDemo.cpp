#include <boss/BossDemo.h>

#include <actor/Actor.h>

// Address: 0x0202E578
bool BossDemo::execute()
{
    // Retail passes @c this+0x17B0 (= @c &mStateMgr.mMethod) to @c StateMethod::executeStateMethod @ 0x029C4A80.
    executeState();
    return true; // li r3, 1 @ 0202E598
}

// Address: 0x0202E754
void BossDemo::executeState_Ready()
{
    tryStartBattleStDemoFromReady_();
}

// Address: 0x0202E5B8
void BossDemo::tryStartBattleStDemoFromReady_()
{
    Actor* boss = bossSearch(); // vtbl +0x20c @ 0202E5CC–0202E5DC

    if (boss == nullptr)
    {
        if (!mBossID.isValid())
            return; // 0202E5E8–0202E5F0 → 0202E6BC
    }
    else
    {
        mBossID = boss->getActorUniqueID(); // *(u32*)((u8*)boss + 4) @ 0202E5F8–0202E600
        if (!mBossID.isValid())
            return; // 0202E5FC–0202E604 → 0202E6BC
    }

    if (!checkPlayerCrossedDemoScrollLine_())
        return; // vtbl +0x1f4 @ 0202E608–0202E620 → 0202E6BC

    // Lazy @c ActorPtrCache one-time init @ 0202E624–0202E650 (no early-out).

    if (boss == nullptr)
        return; // 0202E650–0202E654 → 0202E6BC

    // Boss @c ActorBase vtbl +0xc @ 0202E658–0202E670 — non-zero required.
    if (!reinterpret_cast<bool (*)(Actor*)>(
            (*reinterpret_cast<uintptr_t const*>(*reinterpret_cast<uintptr_t const*>(boss) + 0xc)))(boss))
        return;

    if (boss == nullptr)
        return; // 0202E674–0202E678 → 0202E6BC

    // Boss vtbl +0x55c @ 0202E67C–0202E68C (finale Jr demo prep).
    reinterpret_cast<void (*)(Actor*)>((*reinterpret_cast<uintptr_t const*>(*reinterpret_cast<uintptr_t const*>(boss) + 0x55c)))(boss);

    if (!checkBattleStDemo())
        return; // vtbl +0x204 @ 0202E690–0202E6A8 → 0202E6BC

    mStateMgr.changeState(StateID_BattleStDemo); // @c 0x101F0AC4 @ 0202E6AC–0202E6B8
}