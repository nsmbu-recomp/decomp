#pragma once

/// Per-frame MapActor spawn pass (`0x02007A5C`) — body in @c ActorCreateMgrUpdate.cpp.
/// Declaration remains on @c ActorCreateMgr.h so area-enter work stays in sibling headers.
class ActorCreateMgr
{
public:
    /// Walks @c CourseDataFile MapActor tables for the current area each frame and spawns visible actors.
    // Address: 0x02007A5C
    void update_();
};