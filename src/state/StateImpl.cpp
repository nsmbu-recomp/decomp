#include <state/StateStateMethod.h>

#include <basis/seadTypes.h>
#include <state/FState.h>
#include <state/IState.h>
#include <state/StateMethod.h>

const StateID StateID::cNull(StateID::cNullNumber);

StateMethod::StateMethod(IStateFactory& factory, const StateID& state_id)
    : mFactory(factory)
    , mNewStateID(nullptr)
    , mState(nullptr)
    , mOldStateID(&StateID::cNull)
{
    if (!state_id.isNull())
        mNewStateID = &state_id;
}

// Address: 0x029C4A80
void StateMethod::executeStateMethod()
{
    // @ 0x029C4A94: pending @c mNewStateID → @c IStateFactory::buildWithInitialize (vtbl @c +0x14).
    if (mNewStateID != nullptr)
    {
        mState = mFactory.buildWithInitialize(*mNewStateID);
        mNewStateID = nullptr;
    }

    // @ 0x029C4AC0–0x029C4ADC: @c mState == nullptr → return (no @c executeState_*).
    if (mState == nullptr)
        return;

    // @ 0x029C4ACC–0x029C4AD8: @c IState::execute → @ 0x0200AF50 for @c ActorState @c FState.
    mState->execute();
}

void StateMethod::changeStateMethod(const StateID& state_id)
{
    mNewStateID = &state_id;
    changeStateLocalMethod_();
}

const StateID* StateMethod::getStateID() const
{
    if (mState == nullptr)
    {
        if (mNewStateID == nullptr)
            return &StateID::cNull;
        return mNewStateID;
    }
    return mState->getStateID();
}

void StateStateMethod::changeToSubStateMethod(const StateID& state_id)
{
    mMain.set(getStateID());
    mOldStateID = mState->getStateID();
    mFactory.dispose(mState);
    mState = mFactory.buildWithInitialize(state_id);
}

// Address: 0x0200AF50 (all @c FState<T> embedded in @c FStateFactory for actor types).
void stateFStateExecute_(IState* state)
{
    const u8* const fstate = reinterpret_cast<const u8*>(state);
    u8* const object = *reinterpret_cast<u8* const*>(fstate + 0x4);
    const u8* const state_id = *reinterpret_cast<const u8* const*>(fstate + 0x8);
    if (object == nullptr || state_id == nullptr)
        return;

    const s16 dispatch_tag = *reinterpret_cast<const s16*>(state_id + 0x12);
    if (dispatch_tag < 0)
    {
        // @ 0x0200AF6C–0x0200AF74: direct member slot (@c FStateID::mExecute) when tag < 0.
        const u32 entry = *reinterpret_cast<const u32*>(state_id + 0x14);
        if (entry == 0)
            return; // null @c executeState_Ready → @c 0x0202E5B8 never called
        using Thunk = void (*)(u8* self);
        Thunk fn = reinterpret_cast<Thunk>(entry);
        fn(object);
        return;
    }

    // @ 0x0200AF78–0x0200AF90: @c FStateVirtualID override table (@c BossDemo states).
    const s16 object_offset = *reinterpret_cast<const s16*>(state_id + 0x10);
    const s16 table_offset = *reinterpret_cast<const s16*>(state_id + 0x16);
    const u8* const table_base = object + object_offset;
    const u32* const slot_table = *reinterpret_cast<const u32* const*>(table_base + table_offset);
    const u32 slot = slot_table[dispatch_tag];
    const u32 entry = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(slot_table) + slot + 4);
    if (entry == 0)
        return;
    reinterpret_cast<void (*)(u8*)>(entry)(object);
}