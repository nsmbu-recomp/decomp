#pragma once

#include <actor/ActorCreateMgr.h>

/// Area-enter @c CourseTask player-mode-2 tail for spawn path B (`0x02006B28`).
/// Path A uses sibling `spawnAreaEnterCourseTaskTailA_` (`0x02005B7C`, @c ActorCreateMgrEnterTailA.*).
/// Shared player-mode-3 tail is `spawnAreaEnterCourseTaskTail_` (`0x02005978`).
class ActorCreateMgr
{
public:
    /// Walks the first embedded 8-byte spawn table on the current @c CourseDataFile (`[0, 0x960)`),
    /// matching @c CourseInfo file index byte `+0x12` and area id byte `+0x14`. Gates each row on
    /// the per-slot processed flags at manager `+0xD82` (path B enter does not seed path-A tables).
    /// When @c CourseTask player mode `+0x280` is @c 2 and byte `+0x284` is non-zero,
    /// @c createForAreaEnterB_ (`0x02006F18`) calls this instead of @c spawnAreaEnterCourseTaskTailA_.
    // Address: 0x02006B28
    void spawnAreaEnterCourseTaskTailB_();
};