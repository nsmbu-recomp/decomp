#pragma once

#include <actor/ActorCreateMgrWalk.h>

/// Area-enter deferred-spawn helper for the mid partition walk list (`this` guest `+0x20`).
/// Sibling high-partition helper is `0x02005734` (`ActorCreateMgrRegionB.h`).
class ActorCreateMgr
{
public:
    /// Drains @c MapActorWalkList slots filled by @c walkMapActorsInBox_ mid-defer path (profile flag bit @c 0x10).
    /// When @p region_mode bit @c 2 is set (e.g. area-enter path-A @c 2), decodes overlap / current-area filtering
    /// before @c spawnFromMapActorData_; when bit @c 2 is clear (e.g. path-B @c 4), spawns every triple with no second pass.
    // Address: 0x0200550C
    void spawnDeferredWalkListMid_(MapActorWalkList* defer_list, u32 region_mode);
};