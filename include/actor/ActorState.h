#pragma once

#include <actor/ActorCollision.h>
#include <state/FStateMgr.h>
#include <state/FStateStateMgr.h>

// vtbl Address: 0x10000EC8
class ActorState : public ActorCollision
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9CDC
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9CE0
    SEAD_RTTI_OVERRIDE(ActorState, ActorCollision)

public:
    // Address: 0x0200A9C0
    ActorState(const ActorCreateParam& param);
    ~ActorState() override { }

    void executeState()
    {
        mStateMgr.executeState();
    }

    void changeState(const StateID& state_id)
    {
        mStateMgr.changeState(state_id);
    }

    bool isState(const StateID& state_id) const
    {
        return *mStateMgr.getStateID() == state_id;
    }

    bool isOldState(const StateID& state_id) const
    {
        return *mStateMgr.getOldStateID() == state_id;
    }

    const StateID* getState() const
    {
        return mStateMgr.getStateID();
    }

protected:
    /// @c sizeof(ActorCollision) == 0x17A0. @c BossDemo / @c FinalKoopaDemo use the same layout.
    /// @par @c mStateMgr (@c FStateMgr, starts @c actor+0x17A0)
    /// - @c +0x17A0 @c mFactory (@c FStateFactory: vptr + embedded @c FState)
    /// - @c +0x17A4 @c IState vptr (@c 0x10000E18)
    /// - @c +0x17A8 @c FState::mObject ( @c T* == actor — **not** @c StateID )
    /// - @c +0x17AC @c FState::mStateID → active @c StateID object (e.g. @c 0x101F0AA0 Ready)
    /// @par @c mStateMgr.mMethod (@c StateMethod @c actor+0x17B0 — retail @c BossDemo::execute passes @c this+0x17B0)
    /// - @c +0x17B0 @c mFactory (stored pointer == @c actor+0x17A0; **not** a @c StateID)
    /// - @c +0x17B4 @c mNewStateID (pending @c changeStateMethod target)
    /// - @c +0x17B8 @c mState → @c IState* (embedded @c FState @c actor+0x17A4 when built)
    /// - @c +0x17BC @c mOldStateID
    FStateMgr<ActorState>   mStateMgr;
  //u32                     _17c4[4 / sizeof(u32)]; // Alignment???
};
static_assert(sizeof(ActorState) == 0x17C8);

// vtbl Address: 0x10001048
class ActorMultiState : public ActorCollision
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9CE4
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9CE8
    SEAD_RTTI_OVERRIDE(ActorMultiState, ActorCollision)

public:
    // Address: 0x0200AA8C
    ActorMultiState(const ActorCreateParam& param);
    ~ActorMultiState() override { }

    void executeState()
    {
        mStateMgr.executeState();
    }

    virtual void changeState(const StateID& state_id)
    {
        mStateMgr.changeState(state_id);
    }

    bool isState(const StateID& state_id) const
    {
        return *mStateMgr.getStateID() == state_id;
    }

    bool isOldState(const StateID& state_id) const
    {
        return *mStateMgr.getOldStateID() == state_id;
    }

    bool isMainState(const StateID& state_id) const
    {
        return *mStateMgr.getMainStateID() == state_id;
    }

protected:
    FStateStateMgr<ActorMultiState> mStateMgr;
};
static_assert(sizeof(ActorMultiState) == 0x17C8);
