#pragma once

#include <basis/seadTypes.h>

struct MapActorWalkList;

/// Area-enter spawn path B (`0x02006F18`) — sibling of @c createForAreaEnter_ (`0x0200684C`).
/// Declaration lives here so @c ActorCreateMgr.h stays owned by path A / @c update_ work.
class ActorCreateMgr
{
public:
    /// Area-enter spawn path B from @c AreaTask (~`0x024B5D30` when the area-enter flag is clear).
    /// Lighter reset than path A; @c ActorStatus gate; box walks use modes @c 5 / @c 4.
    // Address: 0x02006F18
    void createForAreaEnterB_();

    // Address: 0x02004880
    void resetAreaEnterPartitionTable_();

    // Address: 0x0200550C
    void spawnDeferredWalkListMid_(MapActorWalkList* defer_list, u32 region_mode);

    // Address: 0x02005734
    void spawnDeferredWalkListHigh_(MapActorWalkList* defer_list_high, u32 spawn_mode);
};