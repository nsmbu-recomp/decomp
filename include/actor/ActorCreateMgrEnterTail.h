#pragma once

#include <actor/ActorCreateMgr.h>

/// Area-enter @c CourseTask player-mode-3 tail (`0x02005978`) — shared by path A and path B enter routines.
/// Sibling player-mode-2 tails are `0x02005B7C` (path A) and `0x02006B28` (path B).
class ActorCreateMgr
{
public:
    /// Walks fixed spawn-record tables on the current @c CourseDataFile and spawns matching rows for
    /// @c CourseInfo file index byte `+0x12` and area id byte `+0x14`. Called when @c CourseTask player
    /// mode dword `+0x280` is @c 3 after MapActor box walks finish.
    /// Path A passes @c enter_mode @c 2; path B passes @c 4 (retail body does not read this argument).
    // Address: 0x02005978
    void spawnAreaEnterCourseTaskTail_(u32 enter_mode);
};