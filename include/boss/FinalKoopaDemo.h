#pragma once

#include <boss/BossDemo.h>

/// @c 0x10016AB4 — added to @c BgScrollMgr field @c +0xD0 when seeding @c mDemoScrollX.
constexpr f32 FinalKoopaDemo_cDemoScrollXBias = 176.0f;
/// @c 0x10016A98 — subtracted from @c mDemoScrollX before the Ready player test.
constexpr f32 FinalKoopaDemo_cDemoScrollXLead = 48.0f;

/// Finale Peach's Castle Bowser intro / arena demo controller (profile 691, map sprite 497).
/// NoDraw; cooperates with map event zones (e.g. pack 8-43 area 3 event 9) to drive player walk-in cutscenes.
/// RTTI vptr @c +0x4c → vtable @c 0x10016AF0 (@c BossDemo is @c 0x10005FC0).
class FinalKoopaDemo : public BossDemo
{
    SEAD_RTTI_OVERRIDE(FinalKoopaDemo, BossDemo)

public:
    // Address: 0x02091B20
    FinalKoopaDemo(const ActorCreateParam& param);
    ~FinalKoopaDemo() override { }

    /// Ambience @c "SE_AMB_LAST_BATTLE" via ptr @c *(void**)0x101C63D4 vtbl @c +0x4C, then @c BossDemo::execute (no skip).
    // Address: 0x02091C80
    bool execute() override;

protected:
    /// Tail branch to @c BossDemo::executeState_Ready (@c 0x0202E754 → @c tryStartBattleStDemoFromReady_ @c 0x0202E5B8).
    /// No FinalKoopa-specific early-outs; all Ready gates live in the base helper (scroll / Jr / boss checks).
    // Address: 0x02091CE4
    void executeState_Ready() override;
    // Address: 0x02091CE8
    void finalizeState_Ready() override;
    // Address: 0x02091D60
    void initializeState_BattleStDemo() override;
    // Address: 0x020924D8
    void executeState_BattleStDemo() override;
    // Address: 0x02092EDC
    void finalizeState_BattleStDemo() override;
    // Address: 0x020933A0
    void executeState_BattleEdDemo() override;

    // Address: 0x020920A8
    bool checkAllPlayersAtDemoWalkTargets_() const;
    /// Vtbl @c +0x1f4 / Ready gate before BattleStDemo (Address: 0x02093EBC).
    /// Walks four entries of @c PlayerPosTable::instance()->mPosPtr (@c *(PlayerPosTable**)0x101E1E14 → @c +0x20).
    /// Each entry is @c &PlayerObject::mPos, **not** a @c PlayerObject* (contrast @c PlayerMgr::mPlayerObject @c 0x101E6994+0x20,
    /// where X is @c lfs @c 0x6c(actor)). Returns @c true when any slot's @c lfs @c 0(mPosPtr[i]) is **≥**
    /// @c mDemoScrollX - FinalKoopaDemo_cDemoScrollXLead (Y/Z ignored). No null check on @c mPosPtr[i] (unlike
    /// @c checkAllPlayersAtDemoWalkTargets_, which null-skips @c PlayerMgr actors); retail relies on unused slots
    /// keeping @c PlayerPosTable_cEmptyPosSentinel until a player registers, and on the table being inited before Ready.
    bool checkPlayerCrossedDemoScrollLine_() const override;
    /// vtbl +0x20c — resolves live finale Jr for Ready (Address: 0x02093F20; same body as FinalKoopaJr::findForDemo_).
    Actor* bossSearch() override;
    /// Finds profile-374 FinalKoopa; not used on the Ready → BattleStDemo vtable path (Address: 0x02092FA0).
    Actor* findFinalKoopaBossForDemo_();

    // Address: 0x020944B4 — vtbl +0x204; always true for this boss demo.
    bool checkBattleStDemo() override;
    /// Vtbl @c +0x214 (Address: 0x02093FB8).
    /// @code mDemoScrollX = *(f32*)((u8*)BgScrollMgr::instance() + 0xD0) + FinalKoopaDemo_cDemoScrollXBias; @endcode
    /// Pack @c 8-43 area @c 3: scroll field @c +0xD0 tracks the active course scroll limit; with the usual
    /// finale value (@c d0 ≈ 2128) this yields @c mDemoScrollX ≈ 2304 (map @c FinalKoopaDemo sprite X) and
    /// effective Ready threshold @c X ≥ 2256 (@c 2304 - 48). Not a single hard-coded rodata line constant.
    void initialize() override;

protected:
    /// Cached walk-in trigger (Address offset @c +0x1830); see @c initialize().
    f32             mDemoScrollX;
    u32             mDemoPhase;       // +0x182c — BattleEdDemo script phase (0–0xD)

public:
    // TActorFactory<FinalKoopaDemo> thunk; allocates sizeof(FinalKoopaDemo) == 0x1848.
    // Address: 0x02094758
};

static_assert(sizeof(FinalKoopaDemo) == 0x1848);