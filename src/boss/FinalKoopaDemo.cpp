#include <boss/FinalKoopaDemo.h>

#include <boss/BossDemo.h>

// Address: 0x02091CE4
void FinalKoopaDemo::executeState_Ready()
{
    BossDemo::executeState_Ready();
}

// Address: 0x02091C80
bool FinalKoopaDemo::execute()
{
    // Optional ambience call on the last-battle manager, then always run BossDemo::execute.
    // void* mgr = *(void**)0x101C63D4;
    // mgr->vtable[+0x4C]("SE_AMB_LAST_BATTLE" @ 0x10016A3C, arg 1);

    return BossDemo::execute();
}

// Address: 0x02093EBC
bool FinalKoopaDemo::checkPlayerCrossedDemoScrollLine_() const
{
    /* Sketch:
     * threshold = mDemoScrollX - FinalKoopaDemo_cDemoScrollXLead (48).
     * table = PlayerPosTable::instance() at 0x101E1E14.
     * for each of four mPosPtr slots (table+0x20):
     *   pos = mPosPtr[i]  // &Actor::mPos; no null skip (unlike checkAllPlayersAtDemoWalkTargets_)
     *   if pos->x >= threshold:
     *     return true
     * return false
     */
}

// Address: 0x02093F20
Actor* FinalKoopaDemo::bossSearch()
{
    /* Sketch:
     * Same body as FinalKoopaJr::findForDemo_ (this unused).
     * One-time lazy ActorFindFunc init for finale Jr (guard 0x101F9CBC / cookie 0x101F9CC0 → 0x10006938).
     * actor = ActorMgr::instance()->find(cProfileID_FinalKoopaJr / 725, cache iterator at ActorMgr+0x6A24)
     *          via ActorMgr::find @ 0x02009B6C.
     * if actor != null and actor vtbl+0xC returns false:
     *   actor = null  // reject inactive / not-ready Jr
     * return actor
     * Ready therefore binds mBossID to live Jr, not FinalKoopa (findFinalKoopaBossForDemo_ / 374).
     */
}

// Address: 0x02093FB8
void FinalKoopaDemo::initialize()
{
    /* Sketch:
     * scroll = BgScrollMgr::instance() at 0x101E7C54.
     * mDemoScrollX = *(f32*)(scroll + 0xD0) + FinalKoopaDemo_cDemoScrollXBias (176).
     * Does not call BossDemo::initialize.
     * Pack 8-43 area 3: typical +0xD0 ≈ 2128 → mDemoScrollX ≈ 2304;
     *   Ready threshold via checkPlayerCrossedDemoScrollLine_ is X ≥ mDemoScrollX - 48 (≈ 2256).
     */
}

// Address: 0x020944B4
bool FinalKoopaDemo::checkBattleStDemo()
{
    /* Sketch:
     * return true
     * Vtbl +0x204: no story / boss predicate (unlike BossDemo::checkBattleStDemo @ 0x0202F79C);
     * Ready → BattleStDemo always passes this gate for the finale Peach's Castle demo.
     */
}
