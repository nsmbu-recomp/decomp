#pragma once

#include <state/FStateID.h>
#include <state/IState.h>

/// Embedded in @c FStateFactory at @c actor+0x17A4; @c StateMethod::mState points here.
/// Retail layout ( @c IState vtbl @c 0x10000E18 ):
/// - @c +0 @c IState vptr
/// - @c +4 @c mObject ( @c T* — **not** the @c StateID; reads as @c self for @c FinalKoopaDemo )
/// - @c +8 @c mStateID → @c BossDemo::StateID_Ready @c 0x101F0AA0 when active
template <typename T>
class FState : public IState
{
public:
    FState(T& obj)
        : mObject(obj)
        , mStateID(nullptr)
    {
    }

    T& getObject() const { return mObject; }

    // Address: 0x0200AF48 — @c lwz r3, 8(r3); blr
    const StateID* getStateID() const override { return mStateID; }
    void setStateID(const FStateID<T>* state_id) { mStateID = state_id; }

    void initialize()
    {
        mStateID->initializeState(mObject);
    }

    /// Retail @c IState vtbl @c +0x1C (Address: 0x0200AF50 — @c stateFStateExecute_).
    void execute() override
    {
        stateFStateExecute_(this);
    }

    void finalize()
    {
        mStateID->finalizeState(mObject);
    }

protected:
    T&                  mObject;
    const FStateID<T>*  mStateID;
};

/// @c FState::execute for embedded actor states (Address: 0x0200AF50).
void stateFStateExecute_(IState* state);