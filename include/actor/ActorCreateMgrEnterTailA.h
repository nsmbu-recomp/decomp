#pragma once

#include <actor/ActorCreateMgr.h>

/// Area-enter @c CourseTask player-mode-2 tail for path A (`0x02005B7C`).
/// Sibling path-B player-mode-2 tail is `0x02006B28`; shared mode-3 tail is `0x02005978`.
class ActorCreateMgr
{
public:
    /// Walks the first fixed 8-byte spawn-record slice on the current @c CourseDataFile (`[0, 0x960)`)
    /// when @c CourseTask player mode dword `+0x280` is @c 2 and byte `+0x284` is non-zero.
    /// Matches rows on @c CourseInfo bytes `+0x12` / `+0x14`; either writes @c Bg tiles immediately or
    /// queues bytes into the path-A enter tables at `+0x422` / `+0xD82` (consumed by guest `0x0200613C`).
    /// Only called from @c createForAreaEnter_ (`0x0200684C`), not path B.
    // Address: 0x02005B7C
    void spawnAreaEnterCourseTaskTailA_();
};