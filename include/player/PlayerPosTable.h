#pragma once

#include <player/PlayerEnum.h>

#include <container/seadSafeArray.h>
#include <math/seadVector.h>

class PlayerObject;

/// Default world position used when a slot has no live @c PlayerObject (@c 0x028F2250 / @c 0x028F21DC).
constexpr uintptr_t PlayerPosTable_cEmptyPosSentinel = 0x105FA760u;

/// Lazy-allocated cache of per-local-player world positions for field code (not @c PlayerMgr or @c FieldGame).
/// Game code reads @c *(PlayerPosTable**)0x101E1E14, then indexes @c +0x20 — **not** @c PlayerMgr::sInstance (@c 0x101E6994).
class PlayerPosTable
{
    // instance() pointer storage              Address: 0x101E1E14
    // disposer / allocation list head         Address: 0x101E1E18

public:
    /// Lazily allocates @c sizeof(PlayerPosTable) == 0x40 and stores the pointer at @c 0x101E1E14 (Address: 0x028F20C4).
    static PlayerPosTable* instance();

    /// Seeds vtbl and fills unused slots with @c PlayerPosTable_cEmptyPosSentinel (Address: 0x028F2078).
    void initSlots_();

    /// @p player_no in @c [0,4); @p player_obj null skips the @c +0x10 store only on the unregister path.
    /// Stores @c player_obj at @c +0x10, @c &player_obj->mPos at @c +0x20, and @c &((u8*)player_obj)[0x78] at @c +0x30
    /// (Address: 0x028F2188; tail-called from @c PlayerMgr::setPlayer @c 0x02918024).
    void registerPlayer_(s32 player_no, PlayerObject* player_obj);

    /// Clears @c +0x10, nulls @c +0x20, restores @c +0x30 to @c PlayerPosTable_cEmptyPosSentinel, updates @c mActiveMask (Address: 0x028F21DC).
    void unregisterPlayer_(s32 player_no);

    /// Null @c +0x20 entry → @c false; else follows Yoshi ride and returns mount @c PlayerObject* (Address: 0x0291807C).
    PlayerObject* getPlayerObjectForPos_(s32 player_no) const;

    /// Copies world position from the live actor (or sentinel when @c +0x10 is null) (Address: 0x028F2234).
    void getWorldPos_(s32 player_no, sead::Vector3f* out_pos) const;

    // Address: 0x028F22AC — clears @c 0x101E1E14 when this table is the list head at @c 0x101E1E18.
    ~PlayerPosTable();

private:
    u32                             _00[0x0C / sizeof(u32)];
    sead::SafeArray<PlayerObject*, cPlayerNum>    mPlayerObject;   // +0x10
    sead::SafeArray<sead::Vector3f*, cPlayerNum>  mPosPtr;         // +0x20 → @c Actor::mPos (@c 0x6C); @c lfs 0(ptr) == X
    sead::SafeArray<f32*, cPlayerNum>           mSpeedComponentPtr; // +0x30 → actor +0x78
    u16                             mActiveMask;                   // +0x42 — bit @c player_no set in @c registerPlayer_
};

static_assert(sizeof(PlayerPosTable) == 0x40);