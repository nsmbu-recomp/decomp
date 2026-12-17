#pragma once

#include <actor/ActorCreateMgr.h>

/// Area-enter deferred spawn flush (`0x0200613C`) — consumes 8-byte rows queued at `+0x422`
/// by @c spawnAreaEnterCourseTaskTailA_ / @c spawnAreaEnterCourseTaskTailB_ when player mode is @c 2.
class ActorCreateMgr
{
public:
    /// Drains the deferred enter table (count implied by prior tail passes; retail walks up to
    /// @c 0x12C slots), overlap-tests each row against the current course visibility box, and spawns
    /// through guests @c 0x02005F54 (MapObj / @c cProfileID_ActorCoin) and @c 0x02006040 (12-byte
    /// float slice / @c cProfileID_1AA). Called from @c createForAreaEnter_ / @c createForAreaEnterB_
    /// with the cached @c CourseDataFile anchor dword at manager @c +0x41C as the starting spawn-flag index.
    // Address: 0x0200613C
    void spawnAreaEnterDeferredQueuedRows_(u32 spawn_flag_index);
};