#pragma once

#include <basis/seadTypes.h>

class ActorCreateMgr;

/// Horizontal frame-suppress probe used by @c ActorCreateMgr::update_ (`0x02007A5C`)
/// when @c BgScrollMgr zoom (`+0x10`) equals previous zoom (`+0x14`).
/// Reads the live scroll singleton at `0x101E7C54`: previous screen-rect min X at `+0x38`
/// and current screen left at `+0x70`. Returns 0 when the absolute delta is below the
/// `0x10000B38` epsilon (`0.001`), 1 when current left is less than or equal to the
/// previous min X, otherwise 2. The manager pointer is unused. `update_` skips the
/// MapActor walk only when this probe and the Y probe (`0x0200724C`) both return 0.
// Address: 0x02007204
u32 sub_02007204(ActorCreateMgr* mgr);
