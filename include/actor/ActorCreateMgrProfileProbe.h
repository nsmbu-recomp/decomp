#pragma once

#include <basis/seadTypes.h>

class ActorBase;

/// Returns true when the profile-id word at @p profile_id is one of
/// @c ProfileInfo::cProfileID_113 through @c _116 (guest constants at
/// @c 0x100041A0 through @c 0x100041AC). Area-enter spawn-prep
/// @c ActorCreateMgr::sub_02004924 (@c 0x02004924) calls this with a slot in
/// the MapActor profile-id table; @c 0x0200C9E0 calls it with a stack copy of
/// @c ActorBase::getProfileID. No other side effects.
// Address: 0x0200C98C
bool sub_0200C98C(const s32* profile_id);

/// Returns true when @p actor's profile id is one of
/// @c ProfileInfo::cProfileID_113 through @c _116. Calls
/// @c ActorBase::getProfileID (@c 0x02002C80), stores that id on the stack,
/// and passes the stack copy to @c sub_0200C98C. No other side effects.
// Address: 0x0200C9E0
bool sub_0200C9E0(const ActorBase* actor);
