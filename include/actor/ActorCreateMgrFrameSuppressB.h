#pragma once

#include <basis/seadTypes.h>

class ActorCreateMgr;

/// Vertical frame-suppress probe called from @c ActorCreateMgr::update_ (`0x02007A5C`)
/// when @c BgScrollMgr zoom and previous zoom are equal. Compares previous-screen max Y
/// with current screen top and returns @c 0 when that edge did not move, otherwise @c 2
/// or @c 1 for the direction of the change. @p mgr is unused.
// Address: 0x0200724C
u32 sub_0200724C(ActorCreateMgr* mgr);
