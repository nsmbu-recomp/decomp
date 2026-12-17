#pragma once

#include <actor/ActorCreateMgrWalk.h>

/// Area-enter deferred-spawn helper for the high-priority walk list (`this` dword `+0x24`).
/// Sibling of region A at @c 0x0200550C (mid list at `+0x20`).
class ActorCreateMgr
{
public:
    /// Drains @p defer_list_high populated by @c walkMapActorsInBox_ profile-flag bit @c 0x810 path.
    /// When @p spawn_mode bit @c 2 is set (e.g. area-enter path-A @c 2), decodes each entry/@c ActorCreateInfo
    /// spawn-range AABB and spawns only rows whose overlap area matches @c CourseInfo area id via
    /// @c CourseDataFile::findAreaIdForOverlappingBox_. When bit @c 2 is clear (e.g. path-B @c 4), spawns every
    /// queued triple with no second area pass.
    // Address: 0x02005734
    void spawnDeferredWalkListHigh_(MapActorWalkList* defer_list_high, u32 spawn_mode);
};