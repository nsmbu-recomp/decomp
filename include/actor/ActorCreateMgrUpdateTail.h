#pragma once

#include <basis/seadTypes.h>

/// Per-frame player-mode-2 tail of @c ActorCreateMgr::update_ (`0x02007A5C`).
/// Called when @c CourseTask player mode `+0x280` is @c 2 and byte `+0x284` is set.
class ActorCreateMgr
{
public:
    /// Builds the live scroll visibility box, then walks the deferred 8-byte queue at
    /// manager `+0x422` (`0x12C` slots) and the @c CourseDataFile float slice
    /// `0x960..0x984`. Rows that match @c CourseInfo file/area bytes `+0x12` / `+0x14`,
    /// whose spawn-flag LSB at `+0x30` is clear, and whose profile AABB overlaps the
    /// visibility box spawn through `0x02005F54` (@c cProfileID_ActorCoin) or
    /// `0x02006040` (@c cProfileID_1AA). @p spawn_flag_index is the cached spawn-state
    /// dword at manager `+0x41C` and advances once per visited slot.
    // Address: 0x02007350
    void sub_02007350(u32 spawn_flag_index);
};
